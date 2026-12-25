package io.github.chroisen2r.exact;

import android.content.Context;
import android.content.SharedPreferences;
import android.content.pm.ApplicationInfo;
import android.content.pm.PackageManager;
import java.io.File;
import java.io.FileInputStream;
import java.io.IOException;
import java.io.InputStream;
import java.security.MessageDigest;
import java.security.NoSuchAlgorithmException;

/**
 * The user's own Chroisen2 1.0.6 APK, which supplies every game file at run time (nothing is packaged).
 * Two sources: a copy imported through the document picker (files/original/), or the original game's
 * installed APK (com.wine.chroisen2eng). Either must hash to the 1.0.6 release.
 */
final class OriginalApk {
    static final String SHA256 = "c439a0f488a1ae4f8a531b79c230999383abeb551df05014d6731edf3b3aaf8e";
    static final String ORIGINAL_PACKAGE = "com.wine.chroisen2eng";

    private OriginalApk() {}

    static File imported(Context context) {
        return new File(new File(context.getFilesDir(), "original"), "chroisen2-1.0.6.apk");
    }

    /** The verified APK path, or null when neither source holds the 1.0.6 release. May hash (slow). */
    static String find(Context context) {
        File copy = imported(context);
        if (copy.isFile() && verified(context, copy)) return copy.getPath();
        try {
            ApplicationInfo info = context.getPackageManager().getApplicationInfo(ORIGINAL_PACKAGE, 0);
            File installed = new File(info.sourceDir);
            if (installed.canRead() && verified(context, installed)) return installed.getPath();
        } catch (PackageManager.NameNotFoundException ignored) {
            // Not installed: the launcher offers the import.
        }
        return null;
    }

    /** Hash once per path, size and modification time; the result is cached in preferences. */
    private static boolean verified(Context context, File file) {
        SharedPreferences prefs = context.getSharedPreferences("original-apk", Context.MODE_PRIVATE);
        String key = file.getPath() + "|" + file.length() + "|" + file.lastModified();
        if (key.equals(prefs.getString("verified", null))) return true;
        try (InputStream in = new FileInputStream(file)) {
            if (!SHA256.equals(sha256(in))) return false;
        } catch (IOException e) {
            return false;
        }
        prefs.edit().putString("verified", key).apply();
        return true;
    }

    static String sha256(InputStream in) throws IOException {
        MessageDigest digest;
        try {
            digest = MessageDigest.getInstance("SHA-256");
        } catch (NoSuchAlgorithmException e) {
            throw new IOException(e);
        }
        byte[] buffer = new byte[1 << 16];
        for (int n; (n = in.read(buffer)) > 0; ) digest.update(buffer, 0, n);
        StringBuilder hex = new StringBuilder();
        for (byte b : digest.digest()) hex.append(String.format("%02x", b & 0xff));
        return hex.toString();
    }
}
