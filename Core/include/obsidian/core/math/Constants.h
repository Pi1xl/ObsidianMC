#pragma once

#define _USE_MATH_DEFINES
#include <cmath>

namespace mcx::math {

    constexpr float PI = static_cast<float>(M_PI);
    constexpr float TWO_PI = static_cast<float>(M_PI * 2.0);
    constexpr float HALF_PI = static_cast<float>(M_PI / 2.0);
    constexpr float QUARTER_PI = static_cast<float>(M_PI / 4.0);

    constexpr float RAD_TO_DEG = 180.0f / PI;
    constexpr float DEG_TO_RAD = PI / 180.0f;

    constexpr float EPSILON = 1e-6f;

}
