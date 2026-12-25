package io.github.chroisen2r.exact;

import io.github.chroisen2r.SaveArchive;
import java.io.ByteArrayInputStream;
import java.io.ByteArrayOutputStream;
import java.io.File;
import java.nio.file.Files;
import java.nio.file.Path;
import java.util.Arrays;

/** Exercise both directions against SaveArchive's validator, without Android or a real save. */
public final class ProfileArchiveTest {
    public static void main(String[] args) throws Exception {
        Path root = Path.of(args[0]);
        Path saves = Files.createDirectory(root.resolve("saves"));
        Path derived = saves.resolve("option.dat"), legacy = saves.resolve("options.dat");
        Path mods = saves.resolve("mods.dat");
        byte[] options = new byte[150];
        options[10] = 7;
        String profile = "chroisen2r-mods-v1\ncamera_zoom 1\n";
        Files.write(derived, options);
        Files.writeString(mods, profile);
        ByteArrayOutputStream zip = new ByteArrayOutputStream();
        ProfileArchive.export(saves.toFile(), zip, "0.2.0");
        SaveArchive.Snapshot incoming = SaveArchive.validate(new ByteArrayInputStream(zip.toByteArray()));
        assert incoming.fileCount() == 3;
        Files.write(derived, new byte[150]);
        Files.writeString(mods, "chroisen2r-mods-v1\n");
        File backup = ProfileArchive.restore(saves.toFile(), incoming);
        assert Files.readString(mods).equals(profile);
        assert Arrays.equals(Files.readAllBytes(legacy), options);
        assert Files.readString(saves.resolve("options-width.dat")).equals("800\n");
        assert !Files.exists(derived);
        assert Files.readAllBytes(backup.toPath().resolve("options.dat"))[10] == 0;

        // Simulate process death after the importer started replacing files.
        Files.write(derived, options);
        Files.createFile(root.resolve(".refresh-option"));
        Files.writeString(root.resolve(".save-import-rollback"), backup.getName());
        ProfileArchive.recover(saves.toFile());
        assert !Files.exists(derived);
        assert !Files.exists(root.resolve(".refresh-option"));
        assert Files.readString(mods).equals("chroisen2r-mods-v1\n");
        assert Files.readAllBytes(legacy)[10] == 0;
    }
}
