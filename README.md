# Bloody

A browser engine written from scratch in [Blood](https://github.com/anomalyco/blood), plus an Android browser.

- **`bloody-core/`** - the engine core: URL parsing, HTML parser and DOM, CSS parser and selector matching, block layout, HTTP/1.1 message handling, and a zstd page cache.
- **All builds run on GitHub Actions.** No local builds. See `.github/workflows/ci.yml`.

## Status

Early work in progress. `bloody-core` v0.1 has no external package dependencies (standard library only).
The Android browser shell is not added yet.

## What "ultra compress" means here

Blood has no feature called "ultra compress". It has size-optimized builds (`blood build --opt z`) and pure-Blood codecs in `std.compress` (gzip, deflate, zstd) and `pkg/brotli`. Bloody uses these:

- `--opt z` for small release binaries.
- `std.compress.zstd` (checksummed RFC 8878 frames) to pack and unpack cached pages in `bloody-core/src/cache.blood`.

## Roadmap

1. Engine core: URL, HTML, CSS, layout, HTTP, compression cache. (in progress)
2. Networking and a page loader that decrypts TLS and decompresses zstd/gzip responses.
3. Rendering surface and desktop app (`ui`).
4. Android browser app (`ui.android`, APK built in CI) with tabs, address bar, back/forward and page view.
5. Snapshots, JavaScript, images, and more layout.
