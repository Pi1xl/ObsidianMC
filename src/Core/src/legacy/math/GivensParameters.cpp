#include "obsidian/core/legacy/math/GivensParameters.h"

#include <cmath>

namespace mcx::legacy::math {

	static float CosFromSin(float sin, float angle)
	{
		float cos = glm::sqrt(1.0f - sin * sin);
		return std::copysign(cos, glm::cos(angle));
	}

    float GivensParameters::Cos() const
	{
		return cosHalf * cosHalf - sinHalf * sinHalf;
	}

	float GivensParameters::Sin() const
	{
		return 2.0f * sinHalf * cosHalf;
	}

	GivensParameters GivensParameters::Inverse() const
	{
		return GivensParameters(-sinHalf, cosHalf);
	}

	glm::quat GivensParameters::QuatAroundX() const
	{
		return glm::quat(cosHalf, sinHalf, 0, 0);
	}

	glm::quat GivensParameters::QuatAroundY() const
	{
		return glm::quat(cosHalf, 0, sinHalf, 0);
	}

	glm::quat GivensParameters::QuatAroundZ() const
	{
		return glm::quat(cosHalf, 0, 0, sinHalf);
	}

	glm::mat3 GivensParameters::MatAroundX() const
	{
		float sin = Sin();
    	float cos = Cos();

    	return glm::mat3(
			1.0f, 0.0f, 0.0f,
			0.0f, cos, -sin,
			0.0f, sin, cos
		);
	}

	glm::mat3 GivensParameters::MatAroundY() const
	{
		float sin = Sin();
		float cos = Cos();

		return glm::mat3(
			cos, 0.0f, sin,
			0.0f, 1.0f, 0.0f,
			-sin, 0.0f, cos
		);
	}

	glm::mat3 GivensParameters::MatAroundZ() const
	{
		float sin = Sin();
    	float cos = Cos();

    	return glm::mat3(
			cos, -sin, 0.0f,
			sin, cos, 0.0f,
			0.0f, 0.0f, 1.0f
    	);
    }

	GivensParameters GivensParameters::FromUnnormalized(float sinHalf, float cosHalf)
	{
		float length = glm::inversesqrt(sinHalf * sinHalf + cosHalf * cosHalf);
    	return GivensParameters(sinHalf * length, cosHalf * length);
	}

	GivensParameters GivensParameters::FromPositiveAngle(float angle)
	{
		float sinHalf = glm::sin(angle / 2.0f);
    	float cosHalf = CosFromSin(sinHalf, angle);
		return GivensParameters(sinHalf, cosHalf);
	}

}
