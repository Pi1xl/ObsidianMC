#pragma once

#include <cstdint>
#include <array>
#include <random>
#include <algorithm>

#include "obsidian/core/math/noise/NoiseConcept.h"

namespace mcx::math::noise {

	class PerlinNoise
	{
	public:
		explicit PerlinNoise(uint32_t seed)
		{
			for (int i = 0; i < 256; ++i)
				p[i] = i;

			std::mt19937 rng(seed);
			std::shuffle(p.begin(), p.begin() + 256, rng);

			for (int i = 0; i < 256; ++i)
				p[i + 256] = p[i];
		}

		double Sample(double x, double y) const { return Noise(x, y, 0.0); }
		double Sample(double x, double y, double z) const { return Noise(x, y, z); }
	private:
		std::array<int, 512> p;

		static double Fade(double t) { return t * t * t * (t * (t * 6 - 15) + 10); }
		static double Lerp(double a, double b, double t) { return a + t * (b - a); }
		static double Grad(int hash, double x, double y, double z)
		{
			int h = hash & 15;
			double u = h < 8 ? x : y;
			double v = h < 4 ? y : (h == 12 || h == 14 ? x : z);
			return ((h & 1) == 0 ? u : -u) + ((h & 2) == 0 ? v : -v);
		}

		double Noise(double x, double y, double z) const
		{
			int X = static_cast<int>(std::floor(x)) & 255;
			int Y = static_cast<int>(std::floor(y)) & 255;
			int Z = static_cast<int>(std::floor(z)) & 255;

			x -= std::floor(x);
			y -= std::floor(y);
			z -= std::floor(z);

			double u = Fade(x);
			double v = Fade(y);
			double w = Fade(z);

			int A = p[X] + Y, AA = p[A] + Z, AB = p[A + 1] + Z;
			int B = p[X + 1] + Y, BA = p[B] + Z, BB = p[B + 1] + Z;

			return Lerp(
				Lerp(
					Lerp(Grad(p[AA], x, y, z), Grad(p[BA], x - 1, y, z), u),
					Lerp(Grad(p[AB], x, y - 1, z), Grad(p[BB], x - 1, y - 1, z), u),
					v
				),
				Lerp(
					Lerp(Grad(p[AA + 1], x, y, z - 1), Grad(p[BA + 1], x - 1, y, z - 1), u),
					Lerp(Grad(p[AB + 1], x, y - 1, z - 1), Grad(p[BB + 1], x - 1, y - 1, z - 1), u),
					v
				),
				w
			);
		}
	};

}
