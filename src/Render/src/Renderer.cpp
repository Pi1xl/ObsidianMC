#include "obsidian/render/Renderer.h"

#include "obsidian/core/Log.h"

#include "VulkanContext.h"
#include "obsidian/render/window/Window.h"

namespace mcx::render {

	struct Renderer::Impl
	{
		RenderConfig Cfg{};
		std::unique_ptr<Window> Window;
		VulkanContext Vulkan;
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

		m_Impl->Vulkan.Init(static_cast<GLFWwindow*>(m_Impl->Window->Handle()), m_Impl->Cfg.EnableValidation);
		m_Impl->Vulkan.SetClearColor(0.12f, 0.12f, 0.14f);

		m_Impl->IsInitialized = true;
	}

	void Renderer::Shutdown()
	{
		if (!m_Impl->IsInitialized) return;

		Logger::Render::Info("Shutting down Renderer");

		m_Impl->Vulkan.Shutdown();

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
		m_Impl->Vulkan.BeginFrame();
	}

	void Renderer::EndFrame()
	{
		m_Impl->Vulkan.EndFrame();
	}

	void Renderer::SetClearColor(float r, float g, float b, float a)
	{
		m_Impl->Vulkan.SetClearColor(r, g, b, a);
	}

}
