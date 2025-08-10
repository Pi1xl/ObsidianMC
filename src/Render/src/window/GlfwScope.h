#pragma once

#include <stdexcept>

#include <GLFW/glfw3.h>

#include "obsidian/core/Log.h"

namespace mcx::render::detail {

	struct GlfwScope
	{
		GlfwScope()
		{
			if (!glfwInit())
				throw std::runtime_error("Failed to initialize GLFW");

			glfwSetErrorCallback([](int code, const char* message) {
				Logger::Render::Error("GLFW Error {}: {}", code, message);
			});

			Logger::Render::Info("GLFW initialized successfully");
		}

		~GlfwScope()
		{
			glfwTerminate();
		}

		GlfwScope(const GlfwScope&) = delete;
		GlfwScope& operator=(const GlfwScope&) = delete;
	};

	inline GlfwScope& Glfw()
	{
		static GlfwScope scope{};
		return scope;
	}

}
