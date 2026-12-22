#include "core/sphere.h"

#include "vector_matchers.h"

#include <catch2/catch_test_macros.hpp>
#include <catch2/matchers/catch_matchers_floating_point.hpp>

namespace umbra
{
namespace
{
using Catch::Matchers::WithinAbs;
using test::WithinAbs;

constexpr float kEpsilon = 1.0e-5f;

TEST_CASE("A ray hitting (or not) a sphere", "[sphere]")
{
    const Sphere sphere{Point3{0.0f, 0.0f, -1.0f}, 0.5f};
    const Interval in_front{0.001f}; // RayColor's interval: only hits in front of the ray's origin count

    SECTION("A ray from outside hits the near side, and the normal points back at the ray")
    {
        const Ray ray{Point3{0.0f, 0.0f, 0.0f}, Vector3{0.0f, 0.0f, -1.0f}};
        const auto hit = sphere.Hit(ray, in_front);
        REQUIRE(hit.has_value());
        CHECK_THAT(hit->t, WithinAbs(0.5f, kEpsilon));
        CHECK_THAT(hit->point, WithinAbs(Point3{0.0f, 0.0f, -0.5f}, kEpsilon));
        CHECK_THAT(hit->normal, WithinAbs(Vector3{0.0f, 0.0f, 1.0f}, kEpsilon));
        CHECK(hit->front_face);
    }

    SECTION("The direction need not be a unit vector: t scales with it, the point stays the same")
    {
        const Ray ray{Point3{0.0f, 0.0f, 0.0f}, Vector3{0.0f, 0.0f, -2.0f}};
        const auto hit = sphere.Hit(ray, in_front);
        REQUIRE(hit.has_value());
        CHECK_THAT(hit->t, WithinAbs(0.25f, kEpsilon));
        CHECK_THAT(hit->point, WithinAbs(Point3{0.0f, 0.0f, -0.5f}, kEpsilon));
        CHECK_THAT(hit->normal, WithinAbs(Vector3{0.0f, 0.0f, 1.0f}, kEpsilon));
    }

    SECTION("A ray beside the sphere misses it")
    {
        const Ray ray{Point3{0.75f, 0.0f, 0.0f}, Vector3{0.0f, 0.0f, -1.0f}};
        CHECK_FALSE(sphere.Hit(ray, in_front).has_value());
    }

    SECTION("A hit beyond the interval's max does not count (Scene::Hit relies on this)")
    {
        const Ray ray{Point3{0.0f, 0.0f, 0.0f}, Vector3{0.0f, 0.0f, -1.0f}};
        CHECK_FALSE(sphere.Hit(ray, Interval{0.001f, 0.25f}).has_value()); // both roots, 0.5 and 1.5, are beyond
    }

    SECTION("A sphere behind the ray is not hit in front of it, but Interval{} (min = -inf) finds it at t < 0")
    {
        const Sphere sphere_behind{Point3{0.0f, 0.0f, 1.0f}, 0.5f};
        const Ray ray{Point3{0.0f, 0.0f, 0.0f}, Vector3{0.0f, 0.0f, -1.0f}};
        CHECK_FALSE(sphere_behind.Hit(ray, in_front).has_value());

        const auto hit = sphere_behind.Hit(ray, Interval{});
        REQUIRE(hit.has_value());
        CHECK_THAT(hit->t, WithinAbs(-1.5f, kEpsilon));
    }

    SECTION("A ray starting inside hits the far side, and the normal still points back at the ray")
    {
        const Ray ray{Point3{0.0f, 0.0f, -0.75f}, Vector3{0.0f, 0.0f, -1.0f}};
        const auto hit = sphere.Hit(ray, in_front);
        REQUIRE(hit.has_value());
        CHECK_THAT(hit->t, WithinAbs(0.75f, kEpsilon)); // the near root, -0.25, is behind the origin
        CHECK_THAT(hit->point, WithinAbs(Point3{0.0f, 0.0f, -1.5f}, kEpsilon));
        CHECK_THAT(hit->normal, WithinAbs(Vector3{0.0f, 0.0f, 1.0f}, kEpsilon)); // the outward normal is (0, 0, -1)
        CHECK_FALSE(hit->front_face);
    }

    SECTION("A tangent ray hits, and it counts as coming from outside")
    {
        // The discriminant and direction · normal are both exactly 0 here. A tangent line lies outside the
        // sphere except for the one point it touches, so the ray comes from outside (devlog 2026-10-28).
        const Ray ray{Point3{0.5f, 0.0f, 0.0f}, Vector3{0.0f, 0.0f, -1.0f}};
        const auto hit = sphere.Hit(ray, in_front);
        REQUIRE(hit.has_value());
        CHECK_THAT(hit->t, WithinAbs(1.0f, kEpsilon));
        CHECK_THAT(hit->point, WithinAbs(Point3{0.5f, 0.0f, -1.0f}, kEpsilon));
        CHECK_THAT(hit->normal, WithinAbs(Vector3{1.0f, 0.0f, 0.0f}, kEpsilon));
        CHECK(hit->front_face);
    }
}

} // namespace
} // namespace umbra
