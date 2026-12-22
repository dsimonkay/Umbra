#include "core/hit_record.h"

#include <cassert>
#include <cmath>

namespace umbra
{

void HitRecord::SetFaceNormal(const Ray &ray, const Vector3 &outward_normal)
{
    [[maybe_unused]] constexpr float epsilon = 1.0e-6f; // only the assert uses it, and -DNDEBUG removes that
    assert((std::abs(outward_normal.SquaredLength() - 1.0f) < epsilon) && "The outward normal is not a unit vector.");

    // `<=`, not RTiOW's `<`: a tangent ray (dot == 0) lies outside the sphere except for the one point it
    // touches, so it comes from outside. With `<` its normal would point into the sphere (devlog 2026-10-28).
    front_face = (ray.direction.Dot(outward_normal) <= 0.0f);
    normal = front_face ? outward_normal : -outward_normal;
}

} // namespace umbra
