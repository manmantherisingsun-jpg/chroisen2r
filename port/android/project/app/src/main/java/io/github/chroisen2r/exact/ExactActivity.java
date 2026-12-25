package io.github.chroisen2r.exact;

import android.app.AlertDialog;
import android.os.Bundle;
import android.view.View;
import android.view.WindowInsets;
import android.view.WindowInsetsController;
import android.view.WindowManager;
import java.io.File;
import org.libsdl.app.SDLActivity;

/**
 * SDL2's activity running libmain.so: the matched source behind the port host (port/host) and the Android
 * glue (port/android/jni/android-main.c). Saves stay in this app's private files/saves.
 */
public final class ExactActivity extends SDLActivity {
    private String[] replay;

    @Override
    protected void onCreate(Bundle state) {
        SaveAccess.beginGame(this);
        replay = replayArguments(this, getIntent());
        super.onCreate(state);
        // the in-game menu is drawn natively in the game frame (port/app/app-overlay.c), as on the desktop.
    }
    /**
     * The port host opens a resizable SDL window, so SDL keeps the system bars; the game's SKIP and HUD
     * buttons sit under the status bar. Hide the bars (swipe brings them back briefly) and draw into the
     * display cutout. SDL re-applies its own window style when the window is created, hence the delay.
     */
    private void immersive() {
        getWindow().getAttributes().layoutInDisplayCutoutMode =
                WindowManager.LayoutParams.LAYOUT_IN_DISPLAY_CUTOUT_MODE_SHORT_EDGES;
        View decor = getWindow().getDecorView();
        if (android.os.Build.VERSION.SDK_INT >= 30) {
            getWindow().setDecorFitsSystemWindows(false);
            WindowInsetsController controller = decor.getWindowInsetsController();
            if (controller != null) {
                controller.hide(WindowInsets.Type.systemBars());
                controller.setSystemBarsBehavior(WindowInsetsController.BEHAVIOR_SHOW_TRANSIENT_BARS_BY_SWIPE);
            }
        } else {
            decor.setSystemUiVisibility(View.SYSTEM_UI_FLAG_IMMERSIVE_STICKY | View.SYSTEM_UI_FLAG_FULLSCREEN
                    | View.SYSTEM_UI_FLAG_HIDE_NAVIGATION | View.SYSTEM_UI_FLAG_LAYOUT_STABLE
                    | View.SYSTEM_UI_FLAG_LAYOUT_HIDE_NAVIGATION | View.SYSTEM_UI_FLAG_LAYOUT_FULLSCREEN);
        }
    }

    /**
     * Called from the native thread (android-main.c port_back) when the game did not use Back, as the
     * original activity did: unsaved progress is lost on YES.
     */
    public void confirmQuit() {
        runOnUiThread(() -> new AlertDialog.Builder(this)
                .setTitle("Quit the game")
                .setMessage("Progress since the last save will be lost. Quit now?")
                .setPositiveButton("YES", (dialog, which) -> finish())
                .setNegativeButton("NO", null)
                .show());
    }

    /**
     * called from the native thread (android-main.c) after a slot delete on the Saves page, once the
     * game has stopped and let go of the profile lock, right before SDL finishes this activity. Same as the
     * desktop restart: the restart screen waits for this process to end, then opens the launcher fresh.
     */
    public void restartGame() {
        RestartActivity.start(this);
    }

    /**
     * The matched source keeps its state in C globals that only a new process resets. The original's
     * ExitGame finished the activity and then killed its own process; do the same once SDL has joined its
     * native thread (SDLActivity.onDestroy), so a relaunch never starts on the previous session's globals.
     */
    @Override
    protected void onDestroy() {
        super.onDestroy();
        SaveAccess.endGame(this);
    }

    @Override
    public void onWindowFocusChanged(boolean hasFocus) {
        super.onWindowFocusChanged(hasFocus);
        if (hasFocus) {
            immersive();
            getWindow().getDecorView().postDelayed(this::immersive, 500);
        }
    }

    @Override
    protected String[] getLibraries() {
        return new String[] {"SDL2", "main"};
    }

    /**
     * Debug builds only: with the extra c2r.script (a private files/replays script) the host runs that script
     * headless on its virtual clock (port/replays format; frames and save hashes go to the log), in
     * files/replay/<c2r.replay>/{saves,frames}, and the activity finishes when the script ends.
     */
    static String[] replayArguments(android.content.Context context, android.content.Intent intent) {
        boolean debuggable = (context.getApplicationInfo().flags
                & android.content.pm.ApplicationInfo.FLAG_DEBUGGABLE) != 0;
        String script = intent == null ? null : intent.getStringExtra("c2r.script");
        if (!debuggable || script == null) return null;
        // The launcher is exported. Only run scripts already staged by the test harness.
        try {
            File source = new File(script).getCanonicalFile();
            File allowed = new File(context.getFilesDir(), "replays").getCanonicalFile();
            if (!allowed.equals(source.getParentFile()) || !source.isFile()) return null;
            script = source.getPath();
        } catch (java.io.IOException invalid) {
            return null;
        }
        String name = intent.getStringExtra("c2r.replay");
        if (name != null && !name.matches("[a-zA-Z0-9_-]+")) return null;
        File dir = new File(new File(context.getFilesDir(), "replay"), name == null ? "default" : name);
        new File(dir, "saves").mkdirs();
        new File(dir, "frames").mkdirs();
        return new String[] {"--saves", new File(dir, "saves").getPath(), "--out",
            new File(dir, "frames").getPath(), "--no-mods", "--script", script, "-v"};
    }

    /**
     * the game canvas fills the screen as in 0.1.32: 480 pixels
     * high, as wide as the real display's aspect (cutout area included), 480..2048, even and never a multiple of 3
     * (the original 150% scaler reads one sample past the row). Replays keep the host's 800.
     */
    int canvasWidth() {
        android.util.DisplayMetrics display = new android.util.DisplayMetrics();
        getWindowManager().getDefaultDisplay().getRealMetrics(display);
        int longer = Math.max(display.widthPixels, display.heightPixels);
        int shorter = Math.min(display.widthPixels, display.heightPixels);
        if (shorter <= 0) return 800;
        int width = (int) Math.round(480.0 * longer / shorter);
        width = Math.max(480, Math.min(2048, width));
        width = (width + 1) & ~1;
        if (width % 3 == 0) width += 2;
        return width;
    }

    @Override
    protected String[] getArguments() {
        File files = getFilesDir();
        File saves = new File(files, "saves");
        File frames = new File(files, "frames");
        File logs = new File(files, "logs");
        saves.mkdirs();
        frames.mkdirs();
        logs.mkdirs();
        String apk = OriginalApk.find(this);
        if (apk == null) apk = OriginalApk.imported(this).getPath();
        String[] run = replay != null ? replay : new String[] {
            "--saves", saves.getPath(), "--out", frames.getPath(), "--width", Integer.toString(canvasWidth())};
        String[] args = new String[6 + run.length];
        args[0] = "--log";
        args[1] = new File(logs, replay == null ? "exact.log" : "replay.log").getPath();
        args[2] = "--apk";
        args[3] = apk;
        args[4] = "--mods-dir";
        args[5] = ModAssets.directory(this).getPath();
        System.arraycopy(run, 0, args, 6, run.length);
        return args;
    }
}
