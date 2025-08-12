#include "obsidian/Render/window/Window.h"

#define GLFW_INCLUDE_NONE
#include <GLFW/glfw3.h>

#include "window/GlfwScope.h"

#include "obsidian/core/Log.h"

namespace mcx::render {

	struct Window::Impl {
		GLFWwindow* Handle = nullptr;
	};

	Window::Window(const CreateInfo& ci)
		: m_Impl(std::make_unique<Impl>())
	{
		(void)detail::Glfw();

		glfwWindowHint(GLFW_CLIENT_API, GLFW_NO_API);

		m_Impl->Handle = glfwCreateWindow(
			static_cast<int>(ci.Width),
			static_cast<int>(ci.Height),
			ci.Title, nullptr, nullptr);

		if (!m_Impl->Handle)
			throw std::runtime_error("Failed to create GLFW window");

		Logger::Render::Info("Created GLFW window: {}x{}, title: '{}'",
			ci.Width, ci.Height, ci.Title);
	}

	Window::~Window()
	{
		if (m_Impl->Handle)
			glfwDestroyWindow(m_Impl->Handle);
	}

	void Window::PollEvents() const
	{
		glfwPollEvents();
	}

	void Window::SwapBuffers() const
	{
		glfwSwapBuffers(m_Impl->Handle);
	}

	bool Window::ShouldClose() const
	{
		return glfwWindowShouldClose(m_Impl->Handle);
	}

	void Window::SetShouldClose(bool value) const
	{
		glfwSetWindowShouldClose(m_Impl->Handle, value);
	}

	void* Window::Handle() const
	{
		return m_Impl->Handle;
	}

}
