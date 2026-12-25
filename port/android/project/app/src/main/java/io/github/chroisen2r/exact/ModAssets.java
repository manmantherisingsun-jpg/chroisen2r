package io.github.chroisen2r.exact;

import android.content.Context;
import android.content.res.AssetManager;
import java.io.File;
import java.io.IOException;
import java.io.InputStream;
import java.nio.file.Files;
import java.nio.file.StandardCopyOption;

/** The port loader reads ordinary files. Refresh just the signed APK's offline packages,
 * never scripts from an imported save or a shared directory. */
final class ModAssets {
    static File directory(Context context) {
        return new File(context.getFilesDir(), "builtin");
    }

    static void install(Context context) throws IOException {
        AssetManager assets = context.getAssets();
        for (String id : assets.list("exact")) {
            if (id.equals("menu.json")) continue;
            File dir = new File(directory(context), id);
            Files.createDirectories(dir.toPath());
            for (String name : assets.list("exact/" + id)) {
                File part = new File(dir, name + ".part");
                try (InputStream in = assets.open("exact/" + id + "/" + name)) {
                    Files.copy(in, part.toPath(), StandardCopyOption.REPLACE_EXISTING);
                    Files.move(part.toPath(), new File(dir, name).toPath(), StandardCopyOption.ATOMIC_MOVE);
                }
            }
        }
    }
}
