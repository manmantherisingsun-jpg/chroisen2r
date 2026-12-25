package io.github.chroisen2r.exact;

import io.github.chroisen2r.SaveArchive;
import java.io.File;
import java.io.IOException;
import java.io.OutputStream;
import java.nio.file.Files;
import java.nio.file.StandardCopyOption;

/** Called by the save manager worker after SDL has closed. Keep the Android v1 wire names.
 * A pending restore invalidates the derived option.dat even if the process dies during import. */
final class ProfileArchive {
    private static File pending(File saves) {
        return new File(saves.getParentFile(), ".refresh-option");
    }

    static void recover(File saves) throws IOException {
        SaveArchive.recover(saves);
        if (pending(saves).exists()) {
            Files.deleteIfExists(new File(saves, "option.dat").toPath());
            Files.delete(pending(saves).toPath());
        }
    }

    private static void syncOptions(File saves) throws IOException {
        recover(saves);
        File option = new File(saves, "option.dat");
        if (!option.isFile()) return;
        if (option.length() != 150) throw new IOException("Unexpected option record size");
        publish(saves, "options.dat", Files.readAllBytes(option.toPath()));
        // option.dat's width lives in option-width.dat (absent: the old fixed 800); the archive pairs it with options.dat
        File width = new File(saves, "option-width.dat");
        byte[] bytes = width.isFile() ? Files.readAllBytes(width.toPath()) : new byte[] {'8','0','0','\n'};
        publish(saves, "options-width.dat", bytes);
    }

    private static void publish(File saves, String name, byte[] bytes) throws IOException {
        File part = File.createTempFile(".save-manager-", ".tmp", saves);
        try {
            Files.write(part.toPath(), bytes);
            Files.move(part.toPath(), new File(saves, name).toPath(), StandardCopyOption.ATOMIC_MOVE);
        } finally {
            part.delete();
        }
    }

    static void export(File saves, OutputStream out, String version) throws IOException {
        syncOptions(saves);
        SaveArchive.export(saves, out, version);
    }

    static File restore(File saves, SaveArchive.Snapshot snapshot) throws IOException {
        syncOptions(saves);
        Files.createFile(pending(saves).toPath());
        File backup = SaveArchive.restore(saves, snapshot);
        recover(saves);
        return backup;
    }
}
