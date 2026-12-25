package io.github.chroisen2r.exact;

import android.app.Activity;
import android.content.Context;
import android.content.Intent;
import android.os.Bundle;
import java.io.File;

/**
 * brings the game back after it had to end its process (a slot delete from the in-game Saves page, or
 * an import/export that closed the running game). The matched game keeps its state in C globals, so only a new
 * process gives a clean start. This tiny screen runs in its own ":restart" process (AndroidManifest.xml): it
 * waits until the old game process is really gone (so its profile lock and globals go with it), then opens the
 * launcher in a fresh task and quits. Same trick as ProcessPhoenix.
 */
public final class RestartActivity extends Activity {
    private static final String PID = "c2r.pid";

    /** Starts the restart screen for the calling (game) process. Call it before that process ends. */
    static void start(Context context) {
        Intent intent = new Intent(context, RestartActivity.class).putExtra(PID, android.os.Process.myPid());
        if (!(context instanceof Activity)) intent.addFlags(Intent.FLAG_ACTIVITY_NEW_TASK);
        try {
            context.startActivity(intent);
        } catch (RuntimeException blocked) {
            // no restart then; the game just closes like before and the player opens it again
        }
    }

    @Override
    protected void onCreate(Bundle state) {
        super.onCreate(state);
        int pid = getIntent().getIntExtra(PID, 0);
        new Thread(() -> {
            waitGone(pid, 5000);
            if (alive(pid)) {
                // still hanging around after 5 s: finish it off (same app, so we're allowed to)
                android.os.Process.killProcess(pid);
                waitGone(pid, 3000);
            }
            sleep(150); // let the system notice the old process is gone before it picks one for the launcher
            runOnUiThread(() -> {
                try {
                    startActivity(new Intent(this, LauncherActivity.class)
                            .addFlags(Intent.FLAG_ACTIVITY_NEW_TASK | Intent.FLAG_ACTIVITY_CLEAR_TASK));
                } catch (RuntimeException blocked) {
                    // can't open it (left the app meanwhile?): the player just opens the game again
                }
                finish();
                overridePendingTransition(0, 0);
                // nothing else lives in this process; don't leave it idling
                Runtime.getRuntime().exit(0);
            });
        }, "c2r-restart").start();
    }

    /** Back does nothing here, the restart takes a moment at most. */
    @Override
    public void onBackPressed() {}

    private static boolean alive(int pid) {
        return pid > 0 && pid != android.os.Process.myPid() && new File("/proc/" + pid).exists();
    }

    private static void waitGone(int pid, long millis) {
        for (long waited = 0; alive(pid) && waited < millis; waited += 50) sleep(50);
    }

    private static void sleep(long millis) {
        try {
            Thread.sleep(millis);
        } catch (InterruptedException ignored) {
            Thread.currentThread().interrupt();
        }
    }
}
