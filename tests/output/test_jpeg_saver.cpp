#include <catch2/catch_test_macros.hpp>
#include <catch2/matchers/catch_matchers_floating_point.hpp>
#include <stdexcept>
#include "colour/colour.h"
#include "image/image.h"
#include "output/jpeg_saver.h"

#define STB_IMAGE_IMPLEMENTATION
#include "stb_image.h"

using Catch::Matchers::WithinAbs;

TEST_CASE("a JPEG file holds the image dimensions and pixel colours", "[jpeg]") {
    Image image(4, 4);
    for (int row = 0; row < 4; row++) {
        for (int column = 0; column < 4; column++) {
            image.setPixel(column, row, Colour(1, 0.5, 0));
        }
    }

    JpegSaver saver;
    saver.save(image, "test_jpeg_saver.jpg");

    int width = 0;
    int height = 0;
    int channels = 0;
    unsigned char* bytes = stbi_load("test_jpeg_saver.jpg", &width, &height, &channels, 3);

    REQUIRE(bytes != nullptr);
    REQUIRE(width == 4);
    REQUIRE(height == 4);

    // JPEG compression is lossy, so compare each channel within a small tolerance.
    const double jpegTolerance = 5.0;
    for (int i = 0; i < width * height; i++) {
        REQUIRE_THAT(static_cast<double>(bytes[i * 3]), WithinAbs(255.0, jpegTolerance));
        REQUIRE_THAT(static_cast<double>(bytes[i * 3 + 1]), WithinAbs(128.0, jpegTolerance));
        REQUIRE_THAT(static_cast<double>(bytes[i * 3 + 2]), WithinAbs(0.0, jpegTolerance));
    }

    stbi_image_free(bytes);
}

TEST_CASE("JpegSaver throws when the file cannot be written", "[jpeg]") {
    Image image(2, 2);
    JpegSaver saver;
    REQUIRE_THROWS_AS(saver.save(image, "nonexistent_dir/test.jpg"), std::runtime_error);
}
