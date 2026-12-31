# Bloody

A browser engine written from scratch in [Blood](https://github.com/anomalyco/blood), plus an Android browser.

- **`bloody-core/`** - the engine core: URL parsing, HTML parser and DOM, CSS parser and selector matching, block layout, HTTP/1.1 message handling, and a zstd page cache. Standard library only.
- **`bloody-android/`** - a pure-Blood Android browser shell on `ui.android`. Zero Java: `android:hasCode="false"`, `NativeActivity` and Vulkan (API 28+, arm64-v8a).
- **All builds run on GitHub Actions.** No local builds. See `.github/workflows/ci.yml`.

## Status

Early work in progress.

- `bloody-core` v0.1: 12/12 tests pass in CI; size-optimized binary is built in CI.
- Android APK: the `android-apk` CI job builds `libbloody_app.so`, packages and signs `bloody.apk`, and uploads it as the `bloody-android-apk` artifact on every run.
- The Android shell currently renders a built-in start page for the typed address through the engine (URL -> HTML -> CSS -> layout -> visible text). Live network loading and back/forward are not wired yet.

## Android APK

1. Open the latest green run in [Actions](https://github.com/i7m7r8/bloody/actions/workflows/ci.yml).
2. Download the `bloody-android-apk` artifact and unzip `bloody.apk`.
3. Install with `adb install bloody.apk` (debug-signed, arm64-v8a, Android 9+).

The job copies the official `ui` Android host sources from Blood `v0.0.28`, locks the official `ui` packages with `blood pkg lock`, builds the cdylib for `android-arm64`, then packages it with `aapt2`, `zipalign` and `apksigner` (`scripts/build-apk.sh`).

## What "ultra compress" means here

Blood has no feature called "ultra compress". It has size-optimized builds (`blood build --opt z`) and pure-Blood codecs in `std.compress` (gzip, deflate, zstd) and `pkg/brotli`. Bloody uses these:

- `--opt z` for small release binaries (engine and Android cdylib).
- `std.compress.zstd` (checksummed RFC 8878 frames) to pack and unpack cached pages in `bloody-core/src/cache.blood`.

## Roadmap

1. Engine core: URL, HTML, CSS, layout, HTTP, compression cache. (done, tests in CI)
2. Networking and a page loader that decrypts TLS and decompresses zstd/gzip responses, wired into the Android shell.
3. Back/forward history, tabs and scrolling on Android.
4. Rendering surface and desktop app (`ui`).
5. Snapshots, JavaScript, images, and more layout.
