#pragma once

#include <concepts>

namespace mcx::math::noise {


	template<typename T>
	concept NoiseType = requires(const T& n, double x, double y, double z)
	{
		{ n.Sample(x, y) } -> std::convertible_to<double>;
		{ n.Sample(x, y, z) } -> std::convertible_to<double>;
	};

}
