#ifndef UMBRA_TESTS_VECTOR_MATCHERS_H
#define UMBRA_TESTS_VECTOR_MATCHERS_H

#include "core/point3.h"
#include "core/vector3.h"

#include <catch2/matchers/catch_matchers.hpp>

#include <cmath>
#include <format>
#include <ostream>
#include <string>

namespace umbra
{

// Catch2 prints a value with operator<< when it finds one (found here by ADL), and as "{?}" otherwise.
// std::format writes the shortest text that reads back as the same float, so a failure shows the real values.
inline std::ostream &operator<<(std::ostream &out, const Vector3 &vector)
{
    return out << std::format("({}, {}, {})", vector.x, vector.y, vector.z);
}

inline std::ostream &operator<<(std::ostream &out, const Point3 &point)
{
    return out << std::format("({}, {}, {})", point.x, point.y, point.z);
}

namespace test
{

/// @brief Catch2's WithinAbs for Vector3 and Point3: every component is within `margin` of the expected one.
template <typename T> class WithinAbsMatcher final : public Catch::Matchers::MatcherBase<T>
{
public:
    WithinAbsMatcher(const T &expected, const float margin) : expected_{expected}, margin_{margin} {}

    bool match(const T &actual) const override
    {
        return (std::abs(actual.x - expected_.x) <= margin_) && (std::abs(actual.y - expected_.y) <= margin_) &&
               (std::abs(actual.z - expected_.z) <= margin_);
    }

    std::string describe() const override
    {
        return std::format("is within {} of ({}, {}, {})", margin_, expected_.x, expected_.y, expected_.z);
    }

private:
    T expected_;
    float margin_;
};

/// @brief Usage: `CHECK_THAT(hit->normal, WithinAbs(Vector3{0.0f, 0.0f, 1.0f}, kEpsilon));`
/// Not a template on purpose: a template would also win for `WithinAbs(0.5, kEpsilon)` over Catch2's own
/// `WithinAbs(double, double)` and then fail to compile. With these two overloads both live side by side.
inline WithinAbsMatcher<Vector3> WithinAbs(const Vector3 &expected, const float margin)
{
    return WithinAbsMatcher<Vector3>{expected, margin};
}

inline WithinAbsMatcher<Point3> WithinAbs(const Point3 &expected, const float margin)
{
    return WithinAbsMatcher<Point3>{expected, margin};
}

} // namespace test
} // namespace umbra

#endif // UMBRA_TESTS_VECTOR_MATCHERS_H
