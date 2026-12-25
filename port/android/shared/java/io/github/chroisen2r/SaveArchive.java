/*
 * Save export, validation and restore for the Android save manager.
 *
 * SaveManagerActivity drives export, validate and restore from the document
 * picker; the app calls recover() at startup so a restore interrupted by a
 * crash is rolled back before the game opens a save. Mods never reach this
 * code, and only the names accepted below are copied.
 *
 * Safety: whitelisted names only, bounded entries and sizes, every entry must
 * match the central directory and the manifest SHA-256, and writes go through a
 * synced temporary file, an atomic move and a directory sync. The rollback
 * marker in the parent directory survives until a restore completes. Files that
 * are not saves (diagnostics, backups, unknown future files) are neither
 * exported nor deleted.
 *
 * No Android APIs are used here, which is what makes that possible.
 */
package io.github.chroisen2r;

import java.io.ByteArrayInputStream;
import java.io.ByteArrayOutputStream;
import java.io.File;
import java.io.FileOutputStream;
import java.io.IOException;
import java.io.InputStream;
import java.io.OutputStream;
import java.nio.ByteBuffer;
import java.nio.channels.FileChannel;
import java.nio.charset.CharacterCodingException;
import java.nio.charset.CodingErrorAction;
import java.nio.charset.StandardCharsets;
import java.nio.file.Files;
import java.nio.file.LinkOption;
import java.nio.file.StandardCopyOption;
import java.nio.file.StandardOpenOption;
import java.security.MessageDigest;
import java.security.NoSuchAlgorithmException;
import java.time.Instant;
import java.time.ZoneOffset;
import java.time.format.DateTimeFormatter;
import java.util.ArrayList;
import java.util.Collections;
import java.util.LinkedHashMap;
import java.util.List;
import java.util.Map;
import java.util.TreeMap;
import java.util.UUID;
import java.util.zip.ZipEntry;
import java.util.zip.ZipInputStream;
import java.util.zip.ZipOutputStream;

/** Port-owned save snapshots. No Android dependencies, so the same validator runs on a JVM. */
public final class SaveArchive {
    static final int FILE_LIMIT = 1024 * 1024;
    static final int TOTAL_LIMIT = 8 * 1024 * 1024;
    static final int MANIFEST_LIMIT = 64 * 1024;
    static final int ENTRY_LIMIT = 64;
    private static final String ROLLBACK = ".save-import-rollback";

    private SaveArchive() {}

    /** Validated save files returned to the document-picker callers. */
    public static final class Snapshot {
        private final Map<String, byte[]> files;
        public final String version;
        public final String timestamp;

        /** Keeps the verified archive contents private to this validator. */
        private Snapshot(Map<String, byte[]> files, String version, String timestamp) {
            this.files = Collections.unmodifiableMap(files);
            this.version = version;
            this.timestamp = timestamp;
        }

        /** Lists character slots for SaveManagerActivity's archive preview. */
        public List<Integer> slots() {
            List<Integer> slots = new ArrayList<>();
            for (int i = 0; i < 6; i++) if (files.containsKey("save" + i + ".dat")) slots.add(i + 1);
            return slots;
        }

        /** Reports the number of verified files for the save-manager UI. */
        public int fileCount() { return files.size(); }
    }

    /** Admits only game save and preference names used by export and restore. */
    static boolean knownName(String name) {
        return name.matches("save[0-5]\\.(dat|pending)|chro[0-5]\\.dat|options\\.dat|exinven[0-5]?\\.dat"
            + "|mods\\.dat|camera-zoom\\.dat|big-minimap\\.dat|controller\\.cfg|keyboard\\.cfg|options-width\\.dat"
            + "|\\.pending-reward-journal|\\.pending-reward-[0-9]+-[0-9]+\\.tmp"
            + "|\\.new-save-[A-Za-z0-9]{6}|\\.options-[A-Za-z0-9]{6}|chro[0-5]\\.dat-[A-Za-z0-9]{6}");
    }

    /** Leaves diagnostic, backup, and transient host files outside archives. */
    private static boolean excluded(String name) {
        return name.equals("diagnostics") || name.contains(".backup-") || name.startsWith("import-backup-")
            || name.matches("\\.save-manager-[A-Za-z0-9-]+\\.tmp");
    }

    /** Supplies SaveManagerActivity's UTC document-export filename. */
    public static String defaultName() {
        return "chroisen2-saves-" + DateTimeFormatter.ofPattern("yyyyMMdd-HHmm")
            .withZone(ZoneOffset.UTC).format(Instant.now()) + ".zip";
    }

    /** Exports the closed game save directory for SaveManagerActivity. */
    public static void export(File saves, OutputStream output, String version) throws IOException {
        writeArchive(readDirectory(saves), output, version);
    }

    /** Writes an in-memory save set for capture and JVM test callers. */
    static void writeArchive(Map<String, byte[]> files, OutputStream output, String version) throws IOException {
        writeArchive(files, output, version, Instant.now().toString());
    }

    // Normalizing a closed-game export preserves its source metadata.
    /** Writes a save ZIP with a supplied timestamp for normalized host captures. */
    static void writeArchive(Map<String, byte[]> files, OutputStream output, String version, String timestamp) throws IOException {
        StringBuilder manifest = new StringBuilder("{\"format\":1,\"appVersion\":")
            .append(quote(version)).append(",\"timestamp\":").append(quote(timestamp)).append(",\"files\":[");
        boolean first = true;
        for (Map.Entry<String, byte[]> file : files.entrySet()) {
            if (!first) manifest.append(',');
            first = false;
            manifest.append("{\"name\":").append(quote(file.getKey())).append(",\"size\":")
                .append(file.getValue().length).append(",\"sha256\":").append(quote(hash(file.getValue()))).append('}');
        }
        byte[] metadata = manifest.append("]}\n").toString().getBytes(StandardCharsets.UTF_8);
        require(metadata.length <= MANIFEST_LIMIT, "Manifest is too large");
        try (ZipOutputStream zip = new ZipOutputStream(output)) {
            put(zip, "manifest.json", metadata);
            for (Map.Entry<String, byte[]> file : files.entrySet()) put(zip, file.getKey(), file.getValue());
        }
    }

    /** Adds one manifest or accepted save file to the archive stream. */
    private static void put(ZipOutputStream zip, String name, byte[] bytes) throws IOException {
        zip.putNextEntry(new ZipEntry(name));
        zip.write(bytes);
        zip.closeEntry();
    }

    /** Validates a picked archive before SaveManagerActivity offers restore. */
    public static Snapshot validate(InputStream source) throws IOException {
        Map<String, byte[]> entries = new TreeMap<>();
        int total = 0;
        // Bound compressed input as well as inflated entries, including trailing bytes.
        byte[] archive = readLimited(source, TOTAL_LIMIT);
        require(archive.length >= 22, "Not a save ZIP");
        Map<String, ZipMetadata> directory = zipDirectory(archive);
        try (ZipInputStream zip = new ZipInputStream(new ByteArrayInputStream(archive))) {
            ZipEntry entry;
            while ((entry = zip.getNextEntry()) != null) {
                String name = entry.getName();
                require(!entry.isDirectory() && (name.equals("manifest.json") || knownName(name)),
                    "Unknown or unsafe file name: " + name);
                require(!entries.containsKey(name), "Duplicate ZIP entry: " + name);
                require(entries.size() < ENTRY_LIMIT, "Too many files");
                ZipMetadata expected = directory.remove(name);
                require(expected != null, "ZIP directory disagrees with entry: " + name);
                byte[] bytes = readLimited(zip, name.equals("manifest.json") ? MANIFEST_LIMIT : FILE_LIMIT);
                require(entry.getSize() == expected.size && entry.getCompressedSize() == expected.compressedSize
                    && entry.getCrc() == expected.crc, "ZIP directory metadata mismatch: " + name);
                total += bytes.length;
                require(total <= TOTAL_LIMIT, "Save ZIP is too large");
                entries.put(name, bytes);
                zip.closeEntry();
            }
        }
        require(directory.isEmpty(), "ZIP entry count mismatch");
        byte[] metadata = entries.remove("manifest.json");
        require(metadata != null, "Missing manifest.json");
        Object decoded = new Json(utf8(metadata)).parse();
        Map<?, ?> manifest = object(decoded);
        require(manifest.size() == 4 && Long.valueOf(1).equals(manifest.get("format")), "Unsupported save manifest");
        String version = string(manifest.get("appVersion"));
        String timestamp = string(manifest.get("timestamp"));
        require(!version.isEmpty() && version.length() <= 256, "Invalid app version");
        try { Instant.parse(timestamp); } catch (RuntimeException error) { throw new IOException("Invalid timestamp", error); }
        Object listed = manifest.get("files");
        require(listed instanceof List<?>, "Missing file list");
        Map<String, byte[]> verified = new TreeMap<>();
        for (Object value : (List<?>) listed) {
            Map<?, ?> file = object(value);
            String name = string(file.get("name"));
            require(file.size() == 3 && knownName(name) && !verified.containsKey(name), "Invalid manifest file: " + name);
            byte[] bytes = entries.get(name);
            require(bytes != null && Long.valueOf(bytes.length).equals(file.get("size")), "File size mismatch: " + name);
            require(hash(bytes).equals(string(file.get("sha256"))), "SHA-256 mismatch: " + name);
            verified.put(name, bytes);
        }
        require(verified.size() == entries.size(), "ZIP contains unlisted files");
        return new Snapshot(verified, version, timestamp);
    }

    /** Reads a ZIP little-endian 16-bit field while validating its directory. */
    private static int little16(byte[] bytes, int at) { return (bytes[at] & 255) | (bytes[at + 1] & 255) << 8; }
    /** Reads a ZIP little-endian 32-bit field while validating its directory. */
    private static long little32(byte[] bytes, int at) {
        return (long) little16(bytes, at) | (long) little16(bytes, at + 2) << 16;
    }

    /** Central-directory values checked against each streamed ZIP entry. */
    private static final class ZipMetadata {
        final long size, compressedSize, crc;
        /** Records metadata parsed from the archive's central directory. */
        ZipMetadata(long size, long compressedSize, long crc) {
            this.size = size; this.compressedSize = compressedSize; this.crc = crc;
        }
    }

    /** Parses the central directory so streamed entries cannot disagree with it. */
    private static Map<String, ZipMetadata> zipDirectory(byte[] bytes) throws IOException {
        for (int end = bytes.length - 22; end >= Math.max(0, bytes.length - 22 - 65535); end--) {
            if (little32(bytes, end) != 0x06054b50L || end + 22 + little16(bytes, end + 20) != bytes.length) continue;
            int count = little16(bytes, end + 10);
            long size = little32(bytes, end + 12), offset = little32(bytes, end + 16);
            require(little16(bytes, end + 4) == 0 && little16(bytes, end + 6) == 0
                && little16(bytes, end + 8) == count && count > 0 && count <= ENTRY_LIMIT
                && offset + size == end, "Unsupported or damaged ZIP directory");
            int cursor = (int) offset;
            Map<String, ZipMetadata> entries = new TreeMap<>();
            for (int i = 0; i < count; i++) {
                require(cursor >= 0 && cursor + 46 <= end && little32(bytes, cursor) == 0x02014b50L,
                    "Damaged ZIP directory");
                int nameLength = little16(bytes, cursor + 28);
                int next = cursor + 46 + nameLength + little16(bytes, cursor + 30) + little16(bytes, cursor + 32);
                require(next <= end, "Damaged ZIP directory");
                String name = utf8(java.util.Arrays.copyOfRange(bytes, cursor + 46, cursor + 46 + nameLength));
                require((name.equals("manifest.json") || knownName(name)) && !entries.containsKey(name),
                    "Unknown, unsafe or duplicate ZIP directory name: " + name);
                long local = little32(bytes, cursor + 42);
                require(local + 30 <= offset && little32(bytes, (int) local) == 0x04034b50L,
                    "Invalid ZIP local entry offset");
                int localAt = (int) local, localNameLength = little16(bytes, localAt + 26);
                require(local + 30 + localNameLength + little16(bytes, localAt + 28) <= offset
                    && little16(bytes, localAt + 6) == little16(bytes, cursor + 8)
                    && little16(bytes, localAt + 8) == little16(bytes, cursor + 10)
                    && name.equals(utf8(java.util.Arrays.copyOfRange(bytes, localAt + 30, localAt + 30 + localNameLength))),
                    "ZIP local and central entries disagree");
                require((little32(bytes, cursor + 38) >>> 16 & 0170000) != 0120000, "ZIP links are not save files");
                entries.put(name, new ZipMetadata(little32(bytes, cursor + 24), little32(bytes, cursor + 20),
                    little32(bytes, cursor + 16)));
                cursor = next;
            }
            require(cursor == end, "Damaged ZIP directory");
            return entries;
        }
        throw new IOException("Truncated or damaged ZIP");
    }

    /** Reads eligible closed-game files for export and rollback operations. */
    private static Map<String, byte[]> readDirectory(File saves) throws IOException {
        Files.createDirectories(saves.toPath());
        require(!Files.isSymbolicLink(saves.toPath()), "Unsafe save directory");
        File[] children = saves.listFiles();
        require(children != null, "Cannot read saves");
        Map<String, byte[]> files = new TreeMap<>();
        int total = 0;
        for (File child : children) {
            // Host files that are not part of a save (diagnostics markers, mod folders, files from a newer
            // build) are left alone: they are neither exported nor deleted by an import.
            if (excluded(child.getName()) || !knownName(child.getName())
                || !Files.isRegularFile(child.toPath(), LinkOption.NOFOLLOW_LINKS)) continue;
            require(files.size() < ENTRY_LIMIT - 1, "Too many save files");
            byte[] bytes;
            try (InputStream input = Files.newInputStream(child.toPath(), LinkOption.NOFOLLOW_LINKS)) {
                bytes = readLimited(input, FILE_LIMIT);
            }
            total += bytes.length;
            require(total <= TOTAL_LIMIT - MANIFEST_LIMIT, "Saves are too large");
            files.put(child.getName(), bytes);
        }
        return files;
    }

    /** Restore an exact snapshot; absent sidecars must not survive beside imported characters. */
    public static File restore(File saves, Snapshot snapshot) throws IOException {
        recover(saves);
        Map<String, byte[]> current = readDirectory(saves);
        String stamp = DateTimeFormatter.ofPattern("yyyyMMdd-HHmmss-SSS").withZone(ZoneOffset.UTC).format(Instant.now());
        File backup = new File(saves, "import-backup-" + stamp + "-" + UUID.randomUUID());
        Files.createDirectory(backup.toPath());
        for (Map.Entry<String, byte[]> file : current.entrySet()) atomicWrite(backup, file.getKey(), file.getValue());
        syncDirectory(backup);
        syncDirectory(saves);
        // The durable marker lets startup roll back an interrupted multi-file import before native reads.
        atomicWrite(saves.getParentFile(), ROLLBACK, backup.getName().getBytes(StandardCharsets.UTF_8));
        try {
            replace(saves, snapshot.files);
            Files.delete(new File(saves.getParentFile(), ROLLBACK).toPath());
            syncDirectory(saves.getParentFile());
        } catch (IOException error) {
            try { recover(saves); } catch (IOException rollback) { error.addSuppressed(rollback); }
            throw error;
        }
        return backup;
    }

    /** Rolls back an interrupted import. Called at startup, before the game opens a save. */
    public static void recover(File saves) throws IOException {
        File marker = new File(saves.getParentFile(), ROLLBACK);
        if (!Files.exists(marker.toPath(), LinkOption.NOFOLLOW_LINKS)) return;
        require(Files.isRegularFile(marker.toPath(), LinkOption.NOFOLLOW_LINKS), "Unsafe import recovery marker");
        String name;
        try (InputStream input = Files.newInputStream(marker.toPath(), LinkOption.NOFOLLOW_LINKS)) {
            name = utf8(readLimited(input, 256));
        }
        require(name.matches("import-backup-[0-9-]+-[a-f0-9-]{36}"), "Invalid import recovery marker");
        File backup = new File(saves, name);
        require(Files.isDirectory(backup.toPath(), LinkOption.NOFOLLOW_LINKS), "Missing import recovery backup");
        replace(saves, readDirectory(backup));
        Files.delete(marker.toPath());
        syncDirectory(saves.getParentFile());
    }

    /** Replaces accepted files as the final step of restore or recovery. */
    private static void replace(File saves, Map<String, byte[]> files) throws IOException {
        Map<String, byte[]> previous = readDirectory(saves);
        for (Map.Entry<String, byte[]> file : files.entrySet()) atomicWrite(saves, file.getKey(), file.getValue());
        for (String name : previous.keySet()) if (!files.containsKey(name)) Files.delete(new File(saves, name).toPath());
        syncDirectory(saves);
    }

    /** Syncs and atomically publishes one save or rollback file. */
    private static void atomicWrite(File directory, String name, byte[] bytes) throws IOException {
        File temporary = File.createTempFile(".save-manager-", ".tmp", directory);
        try {
            try (FileOutputStream output = new FileOutputStream(temporary)) {
                output.write(bytes);
                output.getFD().sync();
            }
            Files.move(temporary.toPath(), new File(directory, name).toPath(),
                StandardCopyOption.ATOMIC_MOVE, StandardCopyOption.REPLACE_EXISTING);
            syncDirectory(directory);
        } finally { Files.deleteIfExists(temporary.toPath()); }
    }

    /** Persists a directory update before the restore path proceeds. */
    private static void syncDirectory(File directory) throws IOException {
        try (FileChannel channel = FileChannel.open(directory.toPath(), StandardOpenOption.READ)) { channel.force(true); }
    }

    /** Bounds archive and save reads used by export validation. */
    private static byte[] readLimited(InputStream input, int limit) throws IOException {
        ByteArrayOutputStream output = new ByteArrayOutputStream();
        byte[] buffer = new byte[8192];
        int count;
        while ((count = input.read(buffer, 0, Math.min(buffer.length, limit - output.size() + 1))) != -1) {
            require(output.size() + count <= limit, "Save file or ZIP exceeds size limit");
            output.write(buffer, 0, count);
        }
        return output.toByteArray();
    }

    /** Decodes strict UTF-8 metadata for the archive manifest reader. */
    private static String utf8(byte[] bytes) throws IOException {
        try {
            return StandardCharsets.UTF_8.newDecoder().onMalformedInput(CodingErrorAction.REPORT)
                .onUnmappableCharacter(CodingErrorAction.REPORT).decode(ByteBuffer.wrap(bytes)).toString();
        } catch (CharacterCodingException error) { throw new IOException("Invalid UTF-8 manifest", error); }
    }

    /** SHA-256 as lowercase hex, for the manifest. */
    static String hash(byte[] bytes) {
        try {
            StringBuilder result = new StringBuilder();
            for (byte value : MessageDigest.getInstance("SHA-256").digest(bytes)) result.append(String.format("%02x", value & 255));
            return result.toString();
        } catch (NoSuchAlgorithmException error) { throw new AssertionError(error); }
    }

    /** Escapes a manifest string emitted by the local archive writer. */
    private static String quote(String value) {
        StringBuilder result = new StringBuilder("\"");
        for (char c : value.toCharArray()) {
            if (c == '"' || c == '\\') result.append('\\').append(c);
            else if (c < 32) result.append(String.format("\\u%04x", (int) c));
            else result.append(c);
        }
        return result.append('"').toString();
    }

    /** Converts a failed archive boundary check into its observable error. */
    private static void require(boolean condition, String message) throws IOException {
        if (!condition) throw new IOException(message);
    }

    /** Requires an object while interpreting the save manifest. */
    private static Map<?, ?> object(Object value) throws IOException {
        require(value instanceof Map<?, ?>, "Expected JSON object");
        return (Map<?, ?>) value;
    }

    /** Requires a string while interpreting the save manifest. */
    private static String string(Object value) throws IOException {
        require(value instanceof String, "Expected JSON string");
        return (String) value;
    }

    /** Small strict JSON reader: bounded depth, no duplicate keys, integral manifest numbers only. */
    private static final class Json {
        private final String text;
        private int at;
        /** Starts a strict manifest reader over already-decoded UTF-8. */
        Json(String text) { this.text = text; }
        /** Parses one complete manifest value for archive validation. */
        Object parse() throws IOException {
            Object value = value(0);
            whitespace();
            require(at == text.length(), "Trailing manifest content");
            return value;
        }
        /** Skips JSON whitespace between manifest tokens. */
        private void whitespace() {
            while (at < text.length() && " \n\r\t".indexOf(text.charAt(at)) >= 0) at++;
        }
        /** Consumes an expected punctuation token when present. */
        private boolean take(char c) {
            whitespace();
            if (at < text.length() && text.charAt(at) == c) { at++; return true; }
            return false;
        }
        /** Parses a bounded manifest value without accepting duplicate keys. */
        private Object value(int depth) throws IOException {
            require(depth < 8, "Manifest is nested too deeply");
            whitespace();
            require(at < text.length(), "Truncated manifest");
            if (text.charAt(at) == '"') return quoted();
            if (take('{')) {
                Map<String, Object> values = new LinkedHashMap<>();
                if (take('}')) return values;
                do {
                    String key = quoted();
                    require(!values.containsKey(key) && take(':'), "Invalid or duplicate manifest key");
                    values.put(key, value(depth + 1));
                    if (take('}')) return values;
                } while (take(','));
                throw new IOException("Invalid JSON object");
            }
            if (take('[')) {
                List<Object> values = new ArrayList<>();
                if (take(']')) return values;
                do {
                    require(values.size() < ENTRY_LIMIT, "Manifest list is too long");
                    values.add(value(depth + 1));
                    if (take(']')) return values;
                } while (take(','));
                throw new IOException("Invalid JSON array");
            }
            int start = at;
            while (at < text.length() && text.charAt(at) >= '0' && text.charAt(at) <= '9') at++;
            require(at > start && (at == start + 1 || text.charAt(start) != '0'), "Invalid JSON number");
            try { return Long.valueOf(text.substring(start, at)); }
            catch (NumberFormatException error) { throw new IOException("Invalid JSON number", error); }
        }
        /** Parses one strict JSON string for the manifest reader. */
        private String quoted() throws IOException {
            require(take('"'), "Expected JSON string");
            StringBuilder result = new StringBuilder();
            while (at < text.length()) {
                char c = text.charAt(at++);
                if (c == '"') return result.toString();
                require(c >= 32, "Control character in JSON string");
                if (c == '\\') {
                    require(at < text.length(), "Truncated JSON escape");
                    c = text.charAt(at++);
                    if (c == 'u') {
                        require(at + 4 <= text.length(), "Truncated Unicode escape");
                        String digits = text.substring(at, at + 4);
                        require(digits.matches("[0-9a-fA-F]{4}"), "Invalid Unicode escape");
                        c = (char) Integer.parseInt(digits, 16);
                        at += 4;
                    } else {
                        int escaped = "\"\\/bfnrt".indexOf(c);
                        require(escaped >= 0, "Invalid JSON escape");
                        c = "\"\\/\b\f\n\r\t".charAt(escaped);
                    }
                }
                result.append(c);
            }
            throw new IOException("Unterminated JSON string");
        }
    }
}
