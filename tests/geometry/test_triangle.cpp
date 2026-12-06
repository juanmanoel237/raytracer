#include <catch2/catch_test_macros.hpp>
#include <catch2/matchers/catch_matchers_floating_point.hpp>
#include <optional>
#include "colour/colour.h"
#include "geometry/hit.h"
#include "geometry/ray.h"
#include "geometry/triangle.h"
#include "material/material.h"
#include "math/vector.h"
#include "test_helpers.h"

using Catch::Matchers::WithinAbs;

TEST_CASE("a ray through the middle of a triangle hits it", "[triangle]") {
    Triangle triangle(
        Vector(-2, -2, 5), Vector(0, 4, 5), Vector(2, -2, 5), Material(Colour(0, 0, 1)));
    Ray ray(Vector(0, 0, -1), Vector(0, 0, 1));
    std::optional<Hit> hit = triangle.hit(ray);
    REQUIRE(hit.has_value());
    REQUIRE_THAT(hit->t, WithinAbs(6, tolerance));
    requireVectorsEqual(hit->point, Vector(0, 0, 5));
    requireVectorsEqual(hit->normal, Vector(0, 0, -1));
    requireColoursEqual(hit->material.colour(), Colour(0, 0, 1));
}

TEST_CASE("a tilted triangle gives its unit normal at the hit point", "[triangle]") {
    Triangle triangle(
        Vector(-2, -4, 8), Vector(0, 4, 14), Vector(2, -4, 8), Material(Colour(0, 1, 0)));
    Ray ray(Vector(0, 0, -1), Vector(0, 0, 1));
    std::optional<Hit> hit = triangle.hit(ray);
    REQUIRE(hit.has_value());
    REQUIRE_THAT(hit->t, WithinAbs(12, tolerance));
    requireVectorsEqual(hit->point, Vector(0, 0, 11));
    requireVectorsEqual(hit->normal, Vector(0, 0.6, -0.8));
    requireColoursEqual(hit->material.colour(), Colour(0, 1, 0));
}

TEST_CASE("a ray that passes beside a triangle misses it", "[triangle]") {
    Triangle triangle(
        Vector(-2, -2, 5), Vector(0, 4, 5), Vector(2, -2, 5), Material(Colour(0, 0, 1)));
    Ray beside(Vector(3, 0, -1), Vector(0, 0, 1));
    Ray below(Vector(0, -3, -1), Vector(0, 0, 1));
    REQUIRE_FALSE(triangle.hit(beside).has_value());
    REQUIRE_FALSE(triangle.hit(below).has_value());
}

TEST_CASE("a ray parallel to a triangle misses it", "[triangle]") {
    Triangle triangle(
        Vector(-2, -2, 5), Vector(0, 4, 5), Vector(2, -2, 5), Material(Colour(0, 0, 1)));
    Ray ray(Vector(0, 0, 0), Vector(1, 0, 0));
    REQUIRE_FALSE(triangle.hit(ray).has_value());
}

TEST_CASE("a triangle behind the ray's origin is missed", "[triangle]") {
    Triangle triangle(
        Vector(-2, -2, -5), Vector(0, 4, -5), Vector(2, -2, -5), Material(Colour(0, 0, 1)));
    Ray ray(Vector(0, 0, -1), Vector(0, 0, 1));
    REQUIRE_FALSE(triangle.hit(ray).has_value());
}
