/* iOS entry of the exact-source port (host code, no matched source).

   SDL3 owns UIKit's start and calls main here on the main thread. The app needs the player's own Chroisen 2 1.0.6
   APK: chosen with the system file picker, or dropped into the app's folder in Files. It is checked by hash and kept
   in Application Support. Saves are in Documents/saves, so Files shows them. Then the port host's main runs
   (port/host/main.c, compiled as C2R_port_main) with the SDL3 backend, whose present call is renamed to the one
   below so nothing is drawn while the app is in the background. */
#include "../shared/touch-host.h"
#include "app.h"
#include "import.h"
#include "launcher.h"
#include <SDL3/SDL_main.h>
#import <UIKit/UIKit.h>
#import <UniformTypeIdentifiers/UniformTypeIdentifiers.h>
#include <stdlib.h>
#include <unistd.h>

int C2R_port_main(int argc, char **argv);

/* ---- windows and the picker --------------------------------------------------------------------------- */
static UIWindow *key_window(void) {
    for (UIScene *scene in UIApplication.sharedApplication.connectedScenes)
        if ([scene isKindOfClass:UIWindowScene.class])
            for (UIWindow *window in ((UIWindowScene *)scene).windows)
                if (window.isKeyWindow) return window;
    return nil;
}
static UIViewController *top_controller(void) {
    UIViewController *controller = key_window().rootViewController;
    while (controller.presentedViewController) controller = controller.presentedViewController;
    return controller;
}
static void pump(void) {
    [NSRunLoop.currentRunLoop runMode:NSDefaultRunLoopMode beforeDate:[NSDate dateWithTimeIntervalSinceNow:0.05]];
}

@interface C2RPicker : NSObject <UIDocumentPickerDelegate, UIAdaptivePresentationControllerDelegate>
@property(copy) void (^done)(NSURL *file); /* nil: cancelled */
@end
@implementation C2RPicker
- (void)finish:(NSURL *)file {
    void (^done)(NSURL *) = self.done;
    self.done = nil;
    if (done) done(file);
}
- (void)documentPicker:(UIDocumentPickerViewController *)picker didPickDocumentsAtURLs:(NSArray<NSURL *> *)urls {
    [self finish:urls.firstObject];
}
- (void)documentPickerWasCancelled:(UIDocumentPickerViewController *)picker { [self finish:nil]; }
- (void)presentationControllerDidDismiss:(UIPresentationController *)controller { [self finish:nil]; }
@end

/* Files copies the choice into the app's temporary folder first (asCopy), so no access rights are needed. */
static void pick_file(UIViewController *from, void (^done)(NSURL *file)) {
    static C2RPicker *delegate;
    UIDocumentPickerViewController *picker =
        [[UIDocumentPickerViewController alloc] initForOpeningContentTypes:@[ UTTypeData ] asCopy:YES];
    delegate = [C2RPicker new];
    delegate.done = done;
    picker.delegate = delegate;
    picker.presentationController.delegate = delegate;
    [from presentViewController:picker animated:YES completion:nil];
}

/* ---- in-game Saves page (port/shared/touch-host.c) ----------------------------------------------------- */
void platform_share(const char *path) {
    UIViewController *from = top_controller();
    NSURL *file = [NSURL fileURLWithPath:@(path)];
    UIActivityViewController *sheet = [[UIActivityViewController alloc] initWithActivityItems:@[ file ]
                                                                        applicationActivities:nil];
    sheet.popoverPresentationController.sourceView = from.view;
    sheet.popoverPresentationController.sourceRect = CGRectMake(CGRectGetMidX(from.view.bounds), CGRectGetMidY(from.view.bounds), 1, 1);
    [from presentViewController:sheet animated:YES completion:nil];
}
void platform_pick(SDL_DialogFileCallback callback, void *userdata) {
    pick_file(top_controller(), ^(NSURL *file) {
        const char *files[2] = {file ? file.fileSystemRepresentation : NULL, NULL};
        callback(userdata, files, -1);
    });
}

/* ---- background ----------------------------------------------------------------------------------------- */
static bool background;
static bool SDLCALL lifecycle(void *unused, SDL_Event *event) {
    if (event->type == SDL_EVENT_WILL_ENTER_BACKGROUND) background = true;
    else if (event->type == SDL_EVENT_DID_ENTER_FOREGROUND) background = false;
    return true;
}
/* iOS forbids drawing in the background: hold the game here until the player returns. */
bool c2r_ios_present(SDL_Renderer *renderer) {
    while (background) {
        SDL_PumpEvents();
        SDL_Delay(50);
    }
    return SDL_RenderPresent(renderer);
}

/* ---- the first-run screen --------------------------------------------------------------------------------- */
@interface C2RSetup : UIViewController
@property(strong) UILabel *message;
@property(strong) UIButton *choose;
@property(strong) NSURL *file;
@end
@implementation C2RSetup
- (UIInterfaceOrientationMask)supportedInterfaceOrientations { return UIInterfaceOrientationMaskLandscape; }
- (BOOL)prefersStatusBarHidden { return YES; }
- (void)viewDidLoad {
    UILabel *title = [UILabel new];
    UIStackView *stack;
    [super viewDidLoad];
    self.view.backgroundColor = [UIColor colorWithRed:0.08 green:0.12 blue:0.16 alpha:1];
    title.text = @"Chroisen2R";
    title.font = [UIFont preferredFontForTextStyle:UIFontTextStyleLargeTitle];
    title.textColor = [UIColor colorWithRed:0.91 green:0.76 blue:0.47 alpha:1];
    title.accessibilityTraits = UIAccessibilityTraitHeader;
    self.message = [UILabel new];
    self.message.numberOfLines = 0;
    self.message.textAlignment = NSTextAlignmentCenter;
    self.message.textColor = UIColor.whiteColor;
    self.message.font = [UIFont preferredFontForTextStyle:UIFontTextStyleBody];
    self.message.text = @"Choose your own copy of the original Chroisen 2 APK, version 1.0.6. It stays on this device.";
    self.choose = [UIButton buttonWithType:UIButtonTypeSystem];
    self.choose.configuration = UIButtonConfiguration.filledButtonConfiguration;
    [self.choose setTitle:@"Choose APK" forState:UIControlStateNormal];
    [self.choose addTarget:self action:@selector(pick) forControlEvents:UIControlEventPrimaryActionTriggered];
    stack = [[UIStackView alloc] initWithArrangedSubviews:@[ title, self.message, self.choose ]];
    stack.axis = UILayoutConstraintAxisVertical;
    stack.alignment = UIStackViewAlignmentCenter;
    stack.spacing = 20;
    stack.translatesAutoresizingMaskIntoConstraints = NO;
    [self.view addSubview:stack];
    [NSLayoutConstraint activateConstraints:@[
        [stack.centerXAnchor constraintEqualToAnchor:self.view.centerXAnchor],
        [stack.centerYAnchor constraintEqualToAnchor:self.view.centerYAnchor],
        [stack.widthAnchor constraintLessThanOrEqualToAnchor:self.view.safeAreaLayoutGuide.widthAnchor constant:-48],
        [stack.widthAnchor constraintLessThanOrEqualToConstant:560]
    ]];
}
- (void)pick {
    pick_file(self, ^(NSURL *file) { self.file = file; });
}
@end

static NSFileManager *files(void) { return NSFileManager.defaultManager; }

/* Copies a candidate into place when it is the supported APK. The message says what else it is. */
static bool accept_apk(NSString *from, NSString *to, NSString **message) {
    ImportJob job = {0};
    NSString *part = [to stringByAppendingString:@".part"];
    NSError *error = nil;
    if (!import_identify(from.fileSystemRepresentation, &job)) {
        *message = @(job.message);
        return false;
    }
    [files() removeItemAtPath:part error:nil];
    if (![files() copyItemAtPath:from toPath:part error:&error] ||
        rename(part.fileSystemRepresentation, to.fileSystemRepresentation)) {
        *message = error.localizedDescription ?: @"Could not store the APK.";
        return false;
    }
    /* The player can always provide it again: keep 47 MB out of their iCloud backup. */
    [[NSURL fileURLWithPath:to] setResourceValue:@YES forKey:NSURLIsExcludedFromBackupKey error:nil];
    return true;
}

/* An APK the player put into the app's folder with Files. */
static bool accept_dropped(NSString *documents, NSString *apk, NSString **message) {
    for (NSString *name in [files() contentsOfDirectoryAtPath:documents error:nil]) {
        NSString *path = [documents stringByAppendingPathComponent:name];
        if ([name.pathExtension caseInsensitiveCompare:@"apk"] != NSOrderedSame) continue;
        if (!accept_apk(path, apk, message)) continue;
        [files() removeItemAtPath:path error:nil];
        return true;
    }
    return false;
}

static void show_message(UIViewController *from, NSString *text) {
    __block bool closed = false;
    UIAlertController *alert = [UIAlertController alertControllerWithTitle:@"Chroisen2R" message:text
                                                            preferredStyle:UIAlertControllerStyleAlert];
    [alert addAction:[UIAlertAction actionWithTitle:@"OK" style:UIAlertActionStyleDefault
                                            handler:^(UIAlertAction *action) { closed = true; }]];
    [from presentViewController:alert animated:YES completion:nil];
    while (!closed) pump();
}

static UIWindow *setup_window(UIViewController *controller) {
    UIWindow *window = nil;
    for (UIScene *scene in UIApplication.sharedApplication.connectedScenes)
        if ([scene isKindOfClass:UIWindowScene.class])
            window = [[UIWindow alloc] initWithWindowScene:(UIWindowScene *)scene];
    if (!window) window = [[UIWindow alloc] initWithFrame:UIScreen.mainScreen.bounds];
    window.rootViewController = controller;
    [window makeKeyAndVisible];
    return window;
}

/* Shows the first-run screen until a supported APK is in place. */
static void run_setup(NSString *documents, NSString *apk, NSString *message) {
    C2RSetup *setup = [C2RSetup new];
    UIWindow *window = setup_window(setup);
    NSDate *look = [NSDate date];
    if (message) setup.message.text = message;
    for (;;) {
        NSString *problem = nil;
        pump();
        if (setup.file) {
            NSURL *file = setup.file;
            bool ok;
            setup.file = nil;
            setup.choose.enabled = NO;
            setup.message.text = @"Checking the APK…";
            pump();
            ok = accept_apk(file.path, apk, &problem);
            [files() removeItemAtURL:file error:nil];
            if (ok) break;
            setup.message.text = problem;
            setup.choose.enabled = YES;
        } else if (look.timeIntervalSinceNow < -2) {
            /* Also notice an APK copied over in Files while this screen is up. */
            if (accept_dropped(documents, apk, &problem)) break;
            if (problem) setup.message.text = problem;
            look = [NSDate date];
        }
    }
    window.hidden = YES;
}

static NSString *folder(NSSearchPathDirectory which) {
    NSString *path = NSSearchPathForDirectoriesInDomains(which, NSUserDomainMask, YES).firstObject;
    [files() createDirectoryAtPath:path withIntermediateDirectories:YES attributes:nil error:nil];
    return path;
}

int main(int argc, char *argv[]) {
    @autoreleasepool {
        NSString *documents = folder(NSDocumentDirectory);
        NSString *apk = [folder(NSApplicationSupportDirectory) stringByAppendingPathComponent:@"chroisen2-1.0.6.apk"];
        NSString *saves = [documents stringByAppendingPathComponent:@"saves"];
        NSString *logs = [documents stringByAppendingPathComponent:@"logs"];
        NSString *mods = [NSBundle.mainBundle.resourcePath stringByAppendingPathComponent:@"mods/builtin"];
        NSString *frames = [NSTemporaryDirectory() stringByAppendingPathComponent:@"frames"];
        NSString *problem = nil;
        char note[1024];
        int code;
        for (NSString *path in @[ saves, logs ])
            [files() createDirectoryAtPath:path withIntermediateDirectories:YES attributes:nil error:nil];
        /* The crash report (F4 or the title's SAVES page) includes the newest log. */
        if (!getenv("C2R_LOG_CONSOLE"))
            freopen([logs stringByAppendingPathComponent:@"game.log"].fileSystemRepresentation, "w", stderr);
        setvbuf(stderr, NULL, _IOLBF, 0);
        if (![files() fileExistsAtPath:apk] && !accept_dropped(documents, apk, &problem))
            run_setup(documents, apk, problem);
        setenv("C2R_MODS_DIR", mods.fileSystemRepresentation, 1);
        if (launcher_backup_saves(documents.fileSystemRepresentation, 10, note, sizeof note) < 0)
            fprintf(stderr, "backup: %s\n", note);
        SDL_SetHint(SDL_HINT_ORIENTATIONS, "LandscapeLeft LandscapeRight");
#if TARGET_OS_SIMULATOR
        /* Metal on an Intel Mac's simulator has no RGB565 textures and stops the app; devices have them. */
        SDL_SetHint(SDL_HINT_RENDER_DRIVER, "opengles2");
#endif
        SDL_SetHint(SDL_HINT_IOS_HIDE_HOME_INDICATOR, "2");
        touch_host_open();
        SDL_AddEventWatch(lifecycle, NULL);
        {
            const char *fixed[] = {argv[0], "--apk", apk.fileSystemRepresentation, "--saves", saves.fileSystemRepresentation,
                                   "--out", frames.fileSystemRepresentation, "--mods-dir", mods.fileSystemRepresentation,
                                   "--fullscreen", "--scale-mode", "letterbox,linear"};
            int n = (int)SDL_arraysize(fixed), i;
            char **args = calloc((size_t)(n + argc), sizeof *args);
            for (i = 0; i < n; i++) args[i] = SDL_strdup(fixed[i]);
            /* Launch arguments (Xcode, simctl) go to the port host: --script, --sdl-script, -v... */
            for (i = 1; i < argc; i++) args[n++] = argv[i];
            code = C2R_port_main(n, args);
        }
        fprintf(stderr, "game ended: %d\n", code);
        fflush(NULL);
        if (app_restart_requested() || code) {
            /* The game keeps its state in C globals and iOS cannot restart an app: the player opens it again. */
            UIViewController *blank = [C2RSetup new];
            UIWindow *window = setup_window(blank);
            ((C2RSetup *)blank).choose.hidden = YES;
            ((C2RSetup *)blank).message.text = @"";
            show_message(blank, app_restart_requested() ? @"Your saves changed. Open Chroisen2R again to load them."
                                                        : @"The game could not start. See logs/game.log in Files.");
            window.hidden = YES;
        }
        exit(code);
    }
}
