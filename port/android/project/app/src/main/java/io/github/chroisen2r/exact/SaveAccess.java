package io.github.chroisen2r.exact;

/** Main-thread ownership of the saves between the game and the save manager. Never start SDL over an active import,
 * or reuse the game's C globals after SDL has shut down to give the manager the saves. */
final class SaveAccess {
    private static ExactActivity game;
    private static Object manager;
    private static Runnable afterGame;
    private static boolean stopped;
    /* the game was closed for the save manager, so open it again (fresh process) once that's done. */
    private static boolean reopen;
    private static android.content.Context app;
    static boolean preparing;

    static boolean busy() { return preparing || manager != null || stopped; }
    static boolean gameOpen() { return game != null; }
    static void beginGame(ExactActivity owner) {
        preparing = false;
        game = owner;
        app = owner.getApplicationContext();
    }

    static boolean beginManager(Object session) {
        if (busy()) return false;
        manager = session;
        return true;
    }

    static void closeGame(Runnable ready) {
        afterGame = ready;
        reopen = true;
        game.finish();
    }

    static void endGame(ExactActivity owner) {
        if (game != owner) return;
        game = null;
        stopped = true;
        Runnable ready = afterGame;
        afterGame = null;
        if (ready != null) ready.run();
        exitIfIdle();
    }

    static void endManager(Object session) {
        if (manager == session) manager = null;
        exitIfIdle();
    }

    private static void exitIfIdle() {
        if (!stopped || manager != null) return;
        // The manager's screen has only just closed, which still lets us start the restart screen from here.
        if (reopen && app != null) RestartActivity.start(app);
        android.os.Process.killProcess(android.os.Process.myPid());
    }
}
