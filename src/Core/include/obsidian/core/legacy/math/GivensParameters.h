#pragma once

#include <glm/glm.hpp>
#include <glm/gtc/quaternion.hpp>

#pragma message(__FILE__ " uses legacy math — consider refactoring!")

namespace mcx::legacy::math {

    class GivensParameters
    {
    public:
        float sinHalf, cosHalf;

        GivensParameters(float sinHalf, float cosHalf)
            : sinHalf(sinHalf), cosHalf(cosHalf) {}

        float Cos() const;
        float Sin() const;

        GivensParameters Inverse() const;

        glm::quat QuatAroundX() const;
        glm::quat QuatAroundY() const;
        glm::quat QuatAroundZ() const;

        glm::mat3 MatAroundX() const;
        glm::mat3 MatAroundY() const;
        glm::mat3 MatAroundZ() const;

        static GivensParameters FromUnnormalized(float sinHalf, float cosHalf);
        static GivensParameters FromPositiveAngle(float angle);
    };

}
