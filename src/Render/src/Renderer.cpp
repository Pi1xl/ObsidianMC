#include "obsidian/render/Renderer.h"

#include "obsidian/render/window/Window.h"

#include "obsidian/core/Log.h"

namespace mcx::render {

	struct Renderer::Impl
	{
		RenderConfig Cfg{};
		std::unique_ptr<Window> Window;
		bool IsInitialized = false;
	};

	Renderer::Renderer()
		: m_Impl(std::make_unique<Impl>())
	{
	}

	Renderer::~Renderer()
	{
		Shutdown();
	}

	void Renderer::Init(const RenderConfig& cfg)
	{
		if (m_Impl->IsInitialized) return;

		Logger::Render::Info("Initializing Renderer with config: {}x{}, title: '{}'",
			cfg.Width, cfg.Height, cfg.Title);

		m_Impl->Cfg = cfg;
		Window::CreateInfo wci{ cfg.Width, cfg.Height, cfg.Title };
		m_Impl->Window = std::make_unique<Window>(wci);

		// TODO: Initialize graphics API (OpenGL, Vulkan, etc.)

		m_Impl->IsInitialized = true;
	}

	void Renderer::Shutdown()
	{
		if (!m_Impl->IsInitialized) return;

		Logger::Render::Info("Shutting down Renderer");

		// TODO: Cleanup graphics API resources

		m_Impl->Window.reset();
		m_Impl->IsInitialized = false;
	}

	void Renderer::PollEvents() const
	{
		if (m_Impl->Window)
			m_Impl->Window->PollEvents();
	}

	void Renderer::SwapBuffers() const
	{
		if (m_Impl->Window)
			m_Impl->Window->SwapBuffers();
	}

	bool Renderer::ShouldQuit() const
	{
		return m_Impl->Window && m_Impl->Window->ShouldClose();
	}

	void Renderer::BeginFrame()
	{
		// TODO: Acquire swapchain image, begin command buffer recording, etc.
	}

	void Renderer::EndFrame()
	{
		// TODO: Submit command buffer, present swapchain image, etc.

		if (m_Impl->Window)
			m_Impl->Window->SwapBuffers();
	}

}
