#include "geometry/triangle.h"
#include <cmath>

Triangle::Triangle(const Vector& a, const Vector& b, const Vector& c, const Material& material)
    : _a(a), _b(b), _c(c), _normal((b - a).cross(c - a).normalised()), _material(material) {}

std::optional<Hit> Triangle::hit(const Ray& ray) const {
    Vector edge1 = _b - _a;
    Vector edge2 = _c - _a;
    Vector p = ray.direction().cross(edge2);
    double determinant = edge1.dot(p);
    if (std::abs(determinant) < 1e-12) {
        return std::nullopt;
    }

    double invDet = 1.0 / determinant;
    Vector tVec = ray.origin() - _a;
    double u = tVec.dot(p) * invDet;
    if (u < 0.0 || u > 1.0) {
        return std::nullopt;
    }

    Vector q = tVec.cross(edge1);
    double v = ray.direction().dot(q) * invDet;
    if (v < 0.0 || u + v > 1.0) {
        return std::nullopt;
    }

    double t = edge2.dot(q) * invDet;
    if (t <= 0.0) {
        return std::nullopt;
    }

    return Hit{t, ray.at(t), _normal, _material};
}
