#include <iostream>
#include <memory>
#include <string>
#include "colour/colour.h"
#include "geometry/plane.h"
#include "geometry/sphere.h"
#include "geometry/triangle.h"
#include "image/image.h"
#include "material/material.h"
#include "math/vector.h"
#include "output/jpeg_saver.h"
#include "render/camera.h"
#include "scene/scene.h"

int main() {
    Camera camera(Vector(0, 0, -1), Vector(0, 0, 0), 2);
    Scene scene(Vector(-1, 1, -1));
    scene.add(std::make_unique<Sphere>(Vector(2, -1, 9), 4, Material(Colour(1, 0, 0))));
    scene.add(std::make_unique<Triangle>(
        Vector(-4.5, -5, 7),
        Vector(-2.0, 1.5, 8),
        Vector(0.0, -5, 6),
        Material(Colour(0.2, 0.5, 1.0))));
    scene.add(std::make_unique<Plane>(Vector(0, -5, 0), Vector(0, 1, 0), Material(Colour(0.8, 0.8, 0.8))));

    Image image = camera.render(scene, 400, 300);

    std::string path = "image.jpg";
    JpegSaver saver;
    saver.save(image, path);
    std::cout << path << "\n";
    return 0;
}
