package io.github.chroisen2r.exact;

import android.app.Activity;
import android.content.Intent;
import android.content.pm.ShortcutInfo;
import android.content.pm.ShortcutManager;
import android.net.Uri;
import android.os.Bundle;
import android.view.Gravity;
import android.widget.Button;
import android.widget.LinearLayout;
import android.widget.TextView;
import android.widget.Toast;
import java.util.Arrays;
import java.io.File;
import java.io.FileOutputStream;
import java.io.IOException;
import java.io.InputStream;
import java.io.OutputStream;
import java.security.DigestInputStream;
import java.security.MessageDigest;
import java.security.NoSuchAlgorithmException;

/**
 * Finds the user's 1.0.6 APK (installed original game or an earlier import) and starts the game; otherwise
 * offers to import one through the system document picker. The copy is hashed while it is written and kept
 * only when it is the 1.0.6 release.
 *
 * Before the first start, the saves an earlier app version left in files/saves (an update over a 0.1.x
 * release) are copied to files/backups/before-0.2.0/.
 */
public final class LauncherActivity extends Activity {
    private static final int PICK_APK = 1;
    private TextView status;
    private Button choose;

    @Override
    protected void onCreate(Bundle savedInstanceState) {
        super.onCreate(savedInstanceState);
        if (SaveAccess.busy() || SaveAccess.gameOpen()) {
            if (SaveAccess.gameOpen() && !SaveAccess.busy()) startActivity(new Intent(this, ExactActivity.class));
            else Toast.makeText(this, R.string.save_manager_busy, Toast.LENGTH_LONG).show();
            finish();
            return;
        }
        SaveAccess.preparing = true;
        LinearLayout layout = new LinearLayout(this);
        layout.setOrientation(LinearLayout.VERTICAL);
        layout.setGravity(Gravity.CENTER);
        layout.setPadding(48, 48, 48, 48);
        status = new TextView(this);
        status.setTextSize(18);
        status.setGravity(Gravity.CENTER);
        choose = new Button(this);
        choose.setText("Choose the Chroisen2 1.0.6 APK");
        choose.setEnabled(false);
        choose.setOnClickListener(v -> pick());
        layout.addView(status);
        layout.addView(choose);
        setContentView(layout);
        status.setText("Checking for your Chroisen2 1.0.6 APK…");
        new Thread(() -> {
            try {
                ProfileArchive.recover(new File(getFilesDir(), "saves"));
                ModAssets.install(this);
            } catch (IOException error) {
                runOnUiThread(() -> {
                    SaveAccess.preparing = false;
                    status.setText("Cannot prepare saves and mods. " + error.getMessage());
                });
                return;
            }
            backUpEarlierSaves();
            final String found = OriginalApk.find(this);
            runOnUiThread(() -> {
                SaveAccess.preparing = false;
                if (isFinishing() || isDestroyed()) return;
                if (found != null) start();
                else ask("This build runs the exact matched source of Chroisen2 and reads every game file from "
                        + "your own copy of the 1.0.6 APK. No game files are included.");
            });
        }).start();
    }

    private void ask(String message) {
        status.setText(message);
        choose.setEnabled(true);
    }

    private void pick() {
        Intent intent = new Intent(Intent.ACTION_OPEN_DOCUMENT);
        intent.addCategory(Intent.CATEGORY_OPENABLE);
        intent.setType("*/*");
        startActivityForResult(intent, PICK_APK);
    }

    @Override
    protected void onActivityResult(int requestCode, int resultCode, Intent data) {
        super.onActivityResult(requestCode, resultCode, data);
        if (requestCode != PICK_APK || resultCode != RESULT_OK || data == null || data.getData() == null) return;
        Uri uri = data.getData();
        choose.setEnabled(false);
        status.setText("Importing and checking the APK…");
        new Thread(() -> {
            String error = importApk(uri);
            runOnUiThread(() -> {
                if (error == null) start();
                else ask(error);
            });
        }).start();
    }

    /** Copies files/saves/*.dat once to files/backups/before-0.2.0/ (an update over an earlier app version). */
    private void backUpEarlierSaves() {
        File saves = new File(getFilesDir(), "saves");
        File backup = new File(new File(getFilesDir(), "backups"), "before-0.2.0");
        File[] files = saves.listFiles((dir, name) -> name.endsWith(".dat"));
        if (files == null || files.length == 0 || backup.exists()) return;
        File part = new File(backup.getPath() + ".part");
        part.mkdirs();
        byte[] buffer = new byte[1 << 16];
        for (File file : files) {
            try (InputStream in = new java.io.FileInputStream(file);
                    OutputStream out = new FileOutputStream(new File(part, file.getName()))) {
                for (int n; (n = in.read(buffer)) > 0; ) out.write(buffer, 0, n);
            } catch (IOException e) {
                return; /* keep trying on the next start; the saves themselves are untouched */
            }
        }
        part.renameTo(backup);
    }

    private String importApk(Uri uri) {
        try (InputStream raw = getContentResolver().openInputStream(uri)) {
            if (raw == null) return "Could not read that file.";
            return store(raw);
        } catch (IOException e) {
            return "Could not read that file: " + e.getMessage();
        }
    }

    /** Copies an APK stream to the import location, keeping it only when it is the 1.0.6 release. */
    private String store(InputStream raw) {
        File target = OriginalApk.imported(this);
        File part = new File(target.getPath() + ".part");
        target.getParentFile().mkdirs();
        MessageDigest digest;
        try {
            digest = MessageDigest.getInstance("SHA-256");
        } catch (NoSuchAlgorithmException e) {
            return "SHA-256 is unavailable: " + e.getMessage();
        }
        try (InputStream in = new DigestInputStream(raw, digest);
                OutputStream out = new FileOutputStream(part)) {
            byte[] buffer = new byte[1 << 16];
            for (int n; (n = in.read(buffer)) > 0; ) out.write(buffer, 0, n);
        } catch (IOException e) {
            part.delete();
            return "Could not read that file: " + e.getMessage();
        }
        StringBuilder hex = new StringBuilder();
        for (byte b : digest.digest()) hex.append(String.format("%02x", b & 0xff));
        if (!OriginalApk.SHA256.equals(hex.toString())) {
            part.delete();
            return "That file is not the Chroisen2 1.0.6 APK (SHA-256 " + hex.substring(0, 16) + "…). Choose another.";
        }
        if (!part.renameTo(target)) return "Could not store the APK in the app's private folder.";
        return null;
    }

    private void start() {
        if (SaveAccess.busy() || SaveAccess.gameOpen()) return;
        // The three long-press icon shortcuts 0.1.32 had: Export saves, Import saves, Export crash report (saves + logs).
        // 0.2.0 installs only got the first two, so top up whenever one is missing.
        ShortcutManager shortcuts = getSystemService(ShortcutManager.class);
        if (shortcuts != null && shortcuts.getDynamicShortcuts().size() < 3)
            shortcuts.setDynamicShortcuts(Arrays.asList(
                    shortcut("export_saves", R.string.export_saves, Intent.ACTION_CREATE_DOCUMENT),
                    shortcut("import_saves", R.string.import_saves, Intent.ACTION_OPEN_DOCUMENT),
                    new ShortcutInfo.Builder(this, "export_crash_report")
                            .setShortLabel(getString(R.string.export_crash_report))
                            .setIntent(new Intent(this, CrashReportActivity.class).setAction(Intent.ACTION_VIEW))
                            .build()));
        Intent game = new Intent(this, ExactActivity.class);
        // Debug replay extras (ExactActivity.replayArguments ignores them in release builds).
        if (getIntent() != null && getIntent().getExtras() != null) game.putExtras(getIntent().getExtras());
        SaveAccess.preparing = true;
        startActivity(game);
        finish();
    }

    private ShortcutInfo shortcut(String id, int label, String action) {
        return new ShortcutInfo.Builder(this, id).setShortLabel(getString(label))
                .setIntent(new Intent(this, SaveManagerActivity.class).setAction(action)).build();
    }
}
