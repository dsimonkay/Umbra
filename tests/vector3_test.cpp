#include "core/vector3.h"

#include "vector_matchers.h"

#include <catch2/catch_test_macros.hpp>
#include <catch2/generators/catch_generators.hpp>
#include <catch2/matchers/catch_matchers_floating_point.hpp>

namespace umbra
{
namespace
{
using Catch::Matchers::WithinAbs;
using Catch::Matchers::WithinULP;
using test::WithinAbs;

constexpr float kEpsilon = 1.0e-6f;

// Length() and UnitVector() call std::sqrt, which is constexpr only from C++26, so these cannot be static_asserts.

TEST_CASE("Vector3::Length", "[vector3]")
{
    // The extra parentheses keep the commas of Vector3{...} out of the macro's argument list.
    SECTION("Small integers: the squares add up exactly and sqrt is correctly rounded (IEEE 754), so it is exact")
    {
        CHECK_THAT((Vector3{2.0f, 3.0f, 6.0f}.Length()), WithinULP(7.0f, 0));
        CHECK_THAT((Vector3{-4.0f, 4.0f, -7.0f}.Length()), WithinULP(9.0f, 0));
        CHECK_THAT(Vector3{}.Length(), WithinULP(0.0f, 0));
    }

    SECTION("A length that is not a whole number")
    {
        CHECK_THAT((Vector3{1.0f, -2.0f, 3.0f}.Length()), WithinAbs(3.7416573867739413, kEpsilon)); // sqrt(14)
    }
}

TEST_CASE("Vector3::UnitVector", "[vector3]")
{
    SECTION("The direction does not depend on the length")
    {
        const float scale = GENERATE(0.001f, 1.0f, 1000.0f);
        CAPTURE(scale);
        const Vector3 expected{2.0f / 7.0f, -3.0f / 7.0f, 6.0f / 7.0f};
        CHECK_THAT((scale * Vector3{2.0f, -3.0f, 6.0f}).UnitVector(), WithinAbs(expected, kEpsilon));
    }

    SECTION("The result is a unit vector by the measure of HitRecord::SetFaceNormal's assert")
    {
        const Vector3 vector = GENERATE(Vector3{1.0f, -2.0f, 3.0f}, Vector3{0.3f, 0.7f, -0.1f},
                                        Vector3{-4000.0f, 4000.0f, -7000.0f}, Vector3{0.002f, -0.001f, 0.002f});
        CAPTURE(vector);
        CHECK_THAT(vector.UnitVector().SquaredLength(), WithinAbs(1.0, kEpsilon));
    }
}

} // namespace
} // namespace umbra
