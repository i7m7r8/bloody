# Bloody

A browser engine written from scratch in [Blood](https://github.com/anomalyco/blood), plus an Android browser.

- **`bloody-core/`** - the engine core: URL parsing, HTML parser and DOM, CSS parser and selector matching, block layout, HTTP/1.1 message handling, and a zstd page cache. Standard library only.
- **`bloody-android/`** - a pure-Blood Android browser on `ui.android`. Zero Java: `android:hasCode="false"`, `NativeActivity` and Vulkan (API 28+, arm64-v8a). It fetches pages on a background task with the official `http` and `tls` packages, then parses, styles and lays them out with `bloody-core`.
- **`bloody-smoke/`** - host smoke test: CI fetches `https://example.com/` on a background thread, renders it through `bloody-core`, and checks the result before building the APK.
- **All builds run on GitHub Actions.** No local builds. See `.github/workflows/ci.yml`.

## Status

Version 0.3.0.

- `bloody-core`: URL, HTML (scripts skipped), CSS, block layout, HTTP helpers and zstd cache; 13/13 tests pass in CI.
- Android APK: the `android-apk` CI job builds `libbloody_app.so`, packages and signs `bloody.apk`, and uploads it as the `bloody-android-apk` artifact on every run.
- The Android app has an address bar, Go, Back, Forward and Reload. Go normalizes a bare host to `https://`, then fetches over HTTP or HTTPS with redirects (10 s connect, 20 s headers, 30 s total, 2 MiB body cap), renders through `bloody-core`, and shows the text in a scroll view. The status line shows HTTP status, layout boxes, height and zstd compressed size.
- **Background loading:** each load runs on its own OS thread (`std.sys.Thread`) with its own pure-Blood HTTP/TLS stack. The thread fetches, parses, lays out and renders the page, then sends the result to the UI thread through a channel. The UI thread stays free: scrolling, typing and button taps work while a page loads. A 100 ms timer checks the channel and redraws the page as soon as the result is ready. A new Go, Reload, Back or Forward while a load is running is queued and starts when the current load finishes.
- Limits: pages are shown as plain text. JavaScript, images, external stylesheets, cookies, forms and tabs are not supported yet. Closing the app waits for an active fetch (at most the request timeout). The pure-Blood TLS backend is marked unaudited by Blood upstream.
- The host smoke test runs the same background-thread fetch path in CI.

## Android APK

1. Open the latest green run in [Actions](https://github.com/i7m7r8/bloody/actions/workflows/ci.yml).
2. Download the `bloody-android-apk` artifact and unzip `bloody.apk`.
3. Install with `adb install bloody.apk` (debug-signed, arm64-v8a, Android 9+).

The job copies the official `ui` Android host sources from Blood `v0.0.30`, locks the official `ui`, `http` and `tls` packages with `blood pkg lock`, builds the cdylib for `android-arm64`, then packages it with `aapt2`, `zipalign` and `apksigner` (`scripts/build-apk.sh`). The toolchain is pinned to Blood `0.0.30` in each `package.blood`.

## What "ultra compress" means here

Blood has no feature called "ultra compress". It has size-optimized builds (`blood build --opt z`) and pure-Blood codecs in `std.compress` (gzip, deflate, zstd) and `pkg/brotli`. Bloody uses these:

- `--opt z` for small release binaries (engine and Android cdylib).
- `std.compress.zstd` (checksummed RFC 8878 frames) to pack and unpack cached pages in `bloody-core/src/cache.blood`; the Android status line reports the compressed size for each loaded page.

## Roadmap

1. Engine core: URL, HTML, CSS, layout, HTTP helpers, compression cache. (done, tests in CI)
2. Real page loading in the Android app with redirects, history and text rendering. (done in 0.2.0)
3. Background fetch on a worker thread, with polling redraw. (done in 0.3.0)
4. Images, external CSS and form input.
5. HTML rendering surface (paint text with layout boxes) on Android and desktop (`ui`).
6. JavaScript, snapshots and tabs.
