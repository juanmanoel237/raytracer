# 10. Save images as JPEG with stb_image_write

## Context

The client's screening room preview tool only opens JPEG files, so our ray tracer must save images as JPEG in addition to PNG. Because JPEG uses discrete cosine transform (DCT) compression and Huffman coding, implementing an encoder ourselves would be complex and error-prone.

Alternatives considered:
- **libjpeg / libjpeg-turbo**: fast industry-standard C library, but it requires installing system packages inside the dev container and has a verbose C API with error-handling boilerplate (`setjmp`/`longjmp`).
- **TooJpeg**: single-header C++ JPEG encoder, very small, but callback-based for output and does not include a decoder for testing.
- **stb_image_write**: single-header public-domain / MIT library from the `nothings/stb` repository (already evaluated during the PNG decision). It has zero dependencies, writes RGB buffers to JPEG in a single function call, and the same repository provides `stb_image.h` so our unit tests can decode the written JPEG back without adding a second dependency.
- **Writing JPEG ourselves**: no external dependency, but far too much code to write and maintain for a commodity format.

## Decision

We save JPEG images using **`stb_image_write`**, fetched via CMake `FetchContent` as a commit archive from the `nothings/stb` repository and pinned to commit `6b5799bae8a1fe3792691ef4b72ae26434c3e799` (since `stb` has no versioned releases).

Following the existing `ImageSaver` abstraction (ADR 7), only `src/output/jpeg_saver.cpp` includes `stb_image_write.h`, and only `tests/output/test_jpeg_saver.cpp` includes `stb_image.h`. `JpegSaver` implements `ImageSaver` with no changes to `ImageSaver` or `PngSaver`.

## Status

Proposed

## Consequences

- `main` can save the rendered scene directly as a JPEG file viewable by the client's screening room tool.
- Adding JPEG required zero changes to `Image`, `ImageSaver`, `PngSaver`, or any rendering class.
- No third-party source files are committed to the repository; CMake fetches the exact pinned commit.
- As with Catch2 and LodePNG, the first configure requires internet access, and upgrading requires updating the pinned commit hash manually.
- `stb_image_write` is slower and offers fewer encoding options than `libjpeg-turbo`, which is acceptable for preview output and can be swapped behind `ImageSaver` if needed later.
- JPEG is a lossy format, so tests verify exact image dimensions and pixel colours within a small compression tolerance rather than exact byte equality.
