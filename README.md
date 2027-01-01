# Bloody

A small browser engine in pure Blood, with a pure-Blood Android app.

- **`bloody-core/`** - the engine library: URL parsing, HTML parsing, CSS cascade, layout, text extraction, page cache (`zstd`) and the HTTP/web helpers. Tested on CI (`blood test`, 13 tests).
- **`bloody-android/`** - a pure-Blood Android browser on `ui.android`. Zero Java: `android:hasCode="false"`, `NativeActivity` and Vulkan (API 28+, arm64-v8a). It fetches pages on a background task with the official `http` and `tls` packages, then parses, styles and lays them out with `bloody-core`.
- **`bloody-smoke/`** - host smoke test: CI fetches `https://example.com/` on a `PoolTasks` background worker, renders it through `bloody-core`, and checks the result before building the APK.

Version 0.3.0.

## Features

- **Pure Blood HTTP/TLS:** the Android app uses the official `http` and `tls` packages (`http.ClientFetch`, `http.DnsLookup`, `tls.Unaudited`) with `std.sys.Host` layers. No C HTTP stack and no Java code.
- **Ultra compression:** `--opt z` builds and `std.compress.zstd` for the page cache ratio shown in the status line.
- **Background loading:** each load runs on its own background task (a pthread started by the small host helper `bg_android.c`) that enters the Blood runtime and calls the `blood_android_bg_run` export. That export holds the pure-Blood HTTP/TLS stack (`http.DnsLookup`, `tls.Unaudited`, `http.ClientFetch`), fetches, parses, lays out and renders the page, then sends the result to the UI thread through a channel. The UI thread stays free: scrolling, typing and button taps work while a page loads. A 100 ms timer checks the channel and redraws the page as soon as the result is ready. A new Go, Reload, Back or Forward while a load is running is queued and starts when the current load finishes.
- **Real UI:** address field, Go, Back, Forward, Reload and a scrolling page view, drawn by `ui.android` (Vulkan).
- The host smoke test runs the same pure-Blood fetch on a `PoolTasks` background worker in CI.

## Build

All builds run on GitHub Actions (`.github/workflows/ci.yml`); there is no local build step.

- `core`: checks and tests `bloody-core`, then builds a `--opt z` binary and runs it.
- `net-smoke`: builds `bloody-smoke` and fetches `https://example.com/` to check the HTTP/TLS + render path.
- `android-apk`: builds the arm64 `libbloody_app.so` cdylib and packages `bloody.apk`.

The job copies the official `ui` Android host sources from Blood `v0.0.30`, locks the official `ui`, `http` and `tls` packages with `blood pkg lock`, builds the cdylib for `android-arm64`, then packages it with `aapt2`, `zipalign` and `apksigner` (`scripts/build-apk.sh`). The toolchain is pinned to Blood `0.0.30` in each `package.blood`.

## Status

1. Core engine with tests. (done)
2. Android app with real UI and real fetch. (done in 0.2.0)
3. Background fetch on a worker task, with polling redraw. (done in 0.3.0)
4. Not yet done: JS, images, stylesheet fetching, on-device verification.
