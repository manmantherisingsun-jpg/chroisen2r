# the Android app

the same game code and host as the PC build, compiled with the Android NDK. the app is `io.github.chroisen2r.exact`. it asks for no permissions and contains no game files: on first start you pick your own 1.0.6 APK, or it finds the original game if it's installed.

```sh
pnpm android:setup --accept-sdk-licenses   # SDK, NDK, JDK, SDL2, FreeType, libiconv
pnpm port:android:build                    # arm64-v8a
pnpm port:android:build --abi arm64-v8a,armeabi-v7a
pnpm port:android:verify
```

run `pnpm decomp:verify` first; the build uses its output. the APK is `out/port-android/project/app/build/outputs/apk/debug/app-debug.apk`, signed with a debug key made on your machine (`out/port-android/exact-signing.jks`). keep that file: Android only installs a newer build over an older one if both have the same key.

Gradle checks every plugin and library it downloads against the SHA-256 list in `project/gradle/verification-metadata.xml` and stops at one that is unknown or differs. after changing a version in `project/`, delete the list and make it again with `pnpm port:android:build --write-hashes`. it was made on Linux; a build on another system needs its own entry for `aapt2`.

- `project/`: the Gradle project. `LauncherActivity` finds and checks the APK, `ExactActivity` runs the game
- `jni/`: the start of the native side: log file, back button, touch
- `shared/`: saves import and export
- `compat/`: small headers the NDK doesn't have

touch works like the original: every finger is its own press, and Back asks the game first and then offers to quit.
