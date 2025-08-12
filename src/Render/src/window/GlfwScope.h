#pragma once

#include <stdexcept>

#include <GLFW/glfw3.h>

#include "obsidian/core/Log.h"

namespace mcx::render::detail {

	struct GlfwScope
	{
		GlfwScope()
		{
			glfwSetErrorCallback([](int code, const char* message) {
				Logger::Render::Error("GLFW Error {}: {}", code, message);
			});

			if (!glfwInit()) {
				const char* error = nullptr;
				glfwGetError(&error);
				throw std::runtime_error("Failed to initialize GLFW: " + std::string(error ? error : "Unknown error"));
			}

			Logger::Render::Info("GLFW initialized successfully");
		}

		~GlfwScope() { glfwTerminate(); }

		GlfwScope(const GlfwScope&) = delete;
		GlfwScope& operator=(const GlfwScope&) = delete;
	};

	inline GlfwScope& Glfw()
	{
		static GlfwScope scope{};
		return scope;
	}

}
