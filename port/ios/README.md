# Chroisen2R on iOS

The same game code as the other ports in a native app (SDL3). The player's own Chroisen 2 1.0.6 APK is chosen with the
Files picker on the first start, or copied into the app's folder in Files. No game file is part of the app.

```sh
# On a Linux PC that has built the matched objects. MAC is a Mac you can reach with ssh, with Xcode and CMake.
node --import tsx tools/src/port-ios.ts build --host USER@MAC --jobs 8    # simulator app
node --import tsx tools/src/port-ios.ts build --host USER@MAC --device    # arm64 app for devices, unsigned
node --import tsx tools/src/port-ios.ts test --host USER@MAC              # simulator run without a window
```

The Linux PC is needed because the matched objects in `out/relink/units` come from Linux compilers. They only decide
which file provides each function; no Linux code goes into the app. Without `--host` the same commands run on the Mac
itself, if you copy that folder there. That way has not been tried.

`build` stages the sources in `out/port-ios/stage`, downloads pinned SDL3 and FreeType, and runs CMake's Xcode
generator. The app is unsigned: the simulator runs it as it is, and a device needs your own signing identity.

With `--host`, the build and the test work in one folder on the Mac: `chroisen2r-ios-port` in your home folder there,
or the one you name with `--remote DIR`. That includes Xcode's derived data (`xcode-home`) and the test's simulators.
Xcode's own temporary files and caches under `/var/folders` are not moved.

`test` uses its own simulator device set in that folder, so your simulators stay as they are. It needs the APK in
`inputs/original/` and copies it to the Mac for the run. At the end it removes the APK, uninstalls the app with its
copy, and shuts the simulator down, also when a step fails. The game's sound is switched off for the run. The Mac's
simulator service also keeps a small log folder per test device in `~/Library/Logs/CoreSimulator`.

## How it works

- `ios-main.m`: first-run screen, picker, folders, background handling, then the shared port host.
- Saves are in `Documents/saves` and the log is in `Documents/logs`. Both show in Files. The APK is kept in Application
  Support, outside iCloud backup.
- Apple's linker cannot rename symbols, so every matched unit is compiled through a small generated file that does it
  in the preprocessor (`tools/src/port-ios.ts`, `unitWrapper`).
- Original code often declares a byte or halfword argument as an int. ARM's old ABI allowed that. Apple's does not, so
  those functions get word-sized thunks (`tools/src/port-units.ts`, `narrowFunctions`).

## Known gaps

- Run on the simulator only. The device build compiles and links but has not been run on a device.
- Real finger touches, and choosing a file by hand in the picker, have not been tested.
- After a save slot is deleted or imported in the Saves page, the app must be opened again. iOS apps cannot restart
  themselves.
