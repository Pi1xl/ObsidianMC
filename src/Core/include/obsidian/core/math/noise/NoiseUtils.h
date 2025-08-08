#pragma once

#include <vector>
#include <string>
#include <fstream>
#include <algorithm>

#include "obsidian/core/math/noise/NoiseConcept.h"

namespace mcx::math::noise {

	template<NoiseType NoiseT>
	void SaveNoiseAsPPM(const NoiseT& noise, int width, int height,
		const std::string& filename, double scale = 0.05)
	{
		std::vector<unsigned char> pixels(width * height);

		for (int y = 0; y < height; ++y)
		{
			for (int x = 0; x < width; ++x)
			{
				double value = noise.Sample(x * scale, y * scale);

				value = (value + 1.0) * 0.5;
				value = std::clamp(value, 0.0, 1.0);
				pixels[y * width + x] = static_cast<unsigned char>(value * 255);
			}
		}

		std::ofstream out(filename, std::ios::binary);
		if (!out)
			throw std::runtime_error("Failed to open file for writing: " + filename);

		// P5 = grayscale
		out << "P5\n" << width << " " << height << "\n255\n";
		out.write(reinterpret_cast<const char*>(pixels.data()), pixels.size());

		out.close();

		Logger::Core::Info("Saved noise image to {}", filename);
	}

}
