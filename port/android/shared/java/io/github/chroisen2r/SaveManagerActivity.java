package io.github.chroisen2r;

import android.app.Activity;
import android.app.AlertDialog;
import android.content.Context;
import android.content.Intent;
import android.net.Uri;
import android.os.Bundle;
import android.os.Handler;
import android.os.Looper;
import android.widget.TextView;
import android.widget.Toast;
import java.io.File;
import java.io.IOException;
import java.io.InputStream;
import java.io.OutputStream;
import java.util.UUID;

/** SAF entry points stay independent of engine startup and require no storage permission. */
public final class SaveManagerActivity extends Activity {
    private static final int DOCUMENT = 205;
    private static Session retainedSession;
    private Session session;
    private AlertDialog dialog;
    private TextView progress;

    /** Android opens this shortcut to create or restore a retained import or export session. */
    @Override
    protected void onCreate(Bundle savedInstanceState) {
        super.onCreate(savedInstanceState);
        progress = new TextView(this);
        progress.setPadding(32, 32, 32, 32);
        setContentView(progress);
        session = (Session) getLastNonConfigurationInstance();
        if (session == null && savedInstanceState != null && retainedSession != null
                && retainedSession.id.equals(savedInstanceState.getString("sessionId"))) session = retainedSession;
        if (session == null) {
            session = new Session(getApplicationContext(), Intent.ACTION_OPEN_DOCUMENT.equals(getIntent().getAction()));
            if (!SaveAccess.beginManager(session)) {
                Toast.makeText(this, R.string.save_manager_busy, Toast.LENGTH_LONG).show();
                finish();
                return;
            }
            retainedSession = session;
            if (savedInstanceState != null) {
                session.pickerLaunched = savedInstanceState.getBoolean("pickerLaunched");
                String uri = savedInstanceState.getString("document");
                if (uri != null) session.document = Uri.parse(uri);
                // An interrupted import is rolled back; it never resumes overwriting without confirmation.
                session.interruptedRestore = savedInstanceState.getBoolean("restoring");
                session.result = savedInstanceState.getString("result");
            }
        }
        session.attach(this);
    }

    /** Retains the document-picker session while Android recreates the activity. */
    @Override
    public Object onRetainNonConfigurationInstance() { return session; }

    /** Rejects a second launch while the current save-management lease remains active. */
    @Override
    protected void onNewIntent(Intent intent) {
        super.onNewIntent(intent);
        Toast.makeText(this, R.string.save_manager_busy, Toast.LENGTH_LONG).show();
    }

    /** Persists picker and worker state so recreation does not resume an unconfirmed restore. */
    @Override
    protected void onSaveInstanceState(Bundle output) {
        if (session != null) {
            output.putString("sessionId", session.id);
            output.putBoolean("pickerLaunched", session.pickerLaunched);
            if (session.document != null) output.putString("document", session.document.toString());
            output.putBoolean("restoring", session.restoring);
            output.putString("result", session.result);
        }
        super.onSaveInstanceState(output);
    }

    /** Detaches UI and releases the session only when the activity is truly finishing. */
    @Override
    protected void onDestroy() {
        if (dialog != null) dialog.dismiss();
        if (session != null) {
            session.detach(this);
            if (isFinishing()) session.close();
        }
        super.onDestroy();
    }

    /** Keeps Back from abandoning an active save worker, but otherwise uses normal Activity behavior. */
    @Override
    public void onBackPressed() {
        if (session != null && session.working) Toast.makeText(this, R.string.saves_wait, Toast.LENGTH_SHORT).show();
        else super.onBackPressed();
    }

    /** Receives the chosen archive or output document from the Android document picker. */
    @Override
    protected void onActivityResult(int requestCode, int resultCode, Intent data) {
        super.onActivityResult(requestCode, resultCode, data);
        if (requestCode != DOCUMENT || session == null) return;
        if (resultCode != RESULT_OK || data == null || data.getData() == null) { finish(); return; }
        session.document = data.getData();
        session.run(false);
    }

    /** Session.refresh calls this to render required game closure and restore confirmation. */
    private void render() {
        if (isFinishing()) return;
        setTitle(session.importing ? R.string.import_saves : R.string.export_saves);
        if (session.result != null) {
            if (dialog != null) dialog.dismiss();
            dialog = new AlertDialog.Builder(this).setTitle(getTitle()).setMessage(session.result)
                .setPositiveButton(android.R.string.ok, (d, which) -> finish()).setOnCancelListener(d -> finish()).show();
            return;
        }
        progress.setText(session.working ? R.string.saves_wait : R.string.saves_choose_document);
        if (session.working || session.closingGame) return;
        if (SaveAccess.gameOpen()) {
            dialog = new AlertDialog.Builder(this).setTitle(R.string.saves_close_title)
                .setMessage(R.string.saves_close_message)
                .setNegativeButton(android.R.string.cancel, (d, which) -> finish())
                .setPositiveButton(R.string.saves_close_game, (d, which) -> {
                    session.closingGame = true;
                    progress.setText(R.string.saves_wait);
                    SaveAccess.closeGame(() -> {
                        session.closingGame = false;
                        session.refresh();
                    });
                }).setOnCancelListener(d -> finish()).show();
            return;
        }
        if (session.snapshot != null) {
            String slots = session.snapshot.slots().isEmpty() ? getString(R.string.saves_no_slots)
                : session.snapshot.slots().toString().replace("[", "").replace("]", "");
            dialog = new AlertDialog.Builder(this).setTitle(R.string.saves_confirm_title)
                .setMessage(getString(R.string.saves_confirm_message, slots, session.snapshot.fileCount(),
                    session.snapshot.version, session.snapshot.timestamp))
                .setNegativeButton(android.R.string.cancel, (d, which) -> finish())
                .setPositiveButton(R.string.import_saves, (d, which) -> session.run(true))
                .setOnCancelListener(d -> finish()).show();
            return;
        }
        if (session.document != null || session.interruptedRestore) { session.run(false); return; }
        if (session.pickerLaunched) return;
        session.pickerLaunched = true;
        Intent document = new Intent(session.importing ? Intent.ACTION_OPEN_DOCUMENT : Intent.ACTION_CREATE_DOCUMENT);
        document.addCategory(Intent.CATEGORY_OPENABLE);
        document.setType("application/zip");
        if (session.importing) document.putExtra(Intent.EXTRA_MIME_TYPES,
            new String[] { "application/zip", "application/x-zip-compressed", "application/octet-stream" });
        else document.putExtra(Intent.EXTRA_TITLE, SaveArchive.defaultName());
        try { startActivityForResult(document, DOCUMENT); }
        catch (RuntimeException error) { session.finish(getString(R.string.saves_failed, error.getMessage())); }
    }

    /** Holds the picker and worker state using application context while the activity rotates. */
    private static final class Session {
        final Context context;
        final boolean importing;
        final String id = UUID.randomUUID().toString();
        final Handler main = new Handler(Looper.getMainLooper());
        SaveManagerActivity observer;
        Uri document;
        SaveArchive.Snapshot snapshot;
        String result;
        boolean pickerLaunched, working, restoring, closingGame, closed, interruptedRestore;

        /** Creates the import or export session selected by SaveManagerActivity's launch intent. */
        Session(Context context, boolean importing) { this.context = context; this.importing = importing; }
        /** onCreate calls this after creation or rotation to attach the activity and render saved state. */
        void attach(SaveManagerActivity activity) { observer = activity; refresh(); }
        /** onDestroy calls this to stop rendering to a destroyed activity while retaining work. */
        void detach(SaveManagerActivity activity) { if (observer == activity) observer = null; }
        /** Activity callbacks and the worker call this to render an attached, open session. */
        void refresh() { if (!closed && observer != null) observer.render(); }
        /** close and the finished worker call this to release the session's SaveAccess lease. */
        void release() {
            SaveAccess.endManager(this);
            if (retainedSession == this) retainedSession = null;
        }
        /** onDestroy calls this for a finishing activity and defers release until its worker returns. */
        void close() { closed = true; if (!working) release(); }
        /** render calls this for picker failures to publish a message to the attached activity. */
        void finish(String message) { result = message; refresh(); }

        /** Runs validation, import, or export off the main thread after the UI has confirmed the operation. */
        void run(boolean restore) {
            if (working || closed) return;
            working = true;
            restoring = restore;
            refresh();
            new Thread(() -> {
                String message = null;
                SaveArchive.Snapshot validated = null;
                File saves = new File(context.getFilesDir(), "saves");
                try {
                    SaveArchive.recover(saves);
                    if (interruptedRestore) {
                        message = context.getString(R.string.saves_interrupted);
                    } else if (restore) {
                        File backup = SaveArchive.restore(saves, snapshot);
                        message = context.getString(R.string.saves_imported, backup.getName());
                    } else if (importing) {
                        try (InputStream input = context.getContentResolver().openInputStream(document)) {
                            if (input == null) throw new IOException("Cannot open save ZIP");
                            validated = SaveArchive.validate(input);
                        }
                    } else {
                        String version = context.getPackageManager().getPackageInfo(context.getPackageName(), 0).versionName;
                        try (OutputStream output = context.getContentResolver().openOutputStream(document, "wt")) {
                            if (output == null) throw new IOException("Cannot open save destination");
                            SaveArchive.export(saves, output, version);
                        }
                        message = context.getString(R.string.saves_exported);
                    }
                } catch (Exception error) { message = context.getString(R.string.saves_failed, error.getMessage()); }
                final String completed = message;
                final SaveArchive.Snapshot ready = validated;
                main.post(() -> {
                    working = false;
                    restoring = false;
                    if (ready != null) snapshot = ready;
                    result = completed;
                    if (closed) release();
                    else refresh();
                });
            }, "save-manager").start();
        }
    }
}
