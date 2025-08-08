#pragma once

#include "obsidian/core/math/noise/NoiseConcept.h"

namespace mcx::math::noise {

	template<NoiseType BaseNoise>
	class OctaveNoise
	{
	public:
		OctaveNoise(BaseNoise base, int octaves, double persistence, double lacunarity)
			: m_Base(base), m_Octaves(octaves), m_Persistence(persistence), m_Lacunarity(lacunarity) {}

		double Sample(double x, double y) const
		{
			double amplitude = 1.0;
			double frequency = 1.0;
			double total = 0.0;

			for (int i = 0; i < m_Octaves; ++i)
			{
				total += m_Base.Sample(x * frequency, y * frequency) * amplitude;
				amplitude *= m_Persistence;
				frequency *= m_Lacunarity;
			}

			return total;
		}

		double Sample(double x, double y, double z) const
		{
			double amplitude = 1.0;
			double frequency = 1.0;
			double total = 0.0;

			for (int i = 0; i < m_Octaves; ++i)
			{
				total += m_Base.Sample(x * frequency, y * frequency, z * frequency) * amplitude;
				amplitude *= m_Persistence;
				frequency *= m_Lacunarity;
			}

			return total;
		}
	private:
		BaseNoise m_Base;
		int m_Octaves;
		double m_Persistence;
		double m_Lacunarity;
	};

}
