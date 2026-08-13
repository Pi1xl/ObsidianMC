#pragma once

#include <cstdint>
#include <memory>

namespace mcx::render {

	struct RenderConfig
	{
		uint32_t Width = 1280;
		uint32_t Height = 720;
		const char* Title = "ObsidianMC";
		bool EnableValidation = true;
	};

	class Renderer
	{
	public:
		Renderer();
		~Renderer();

		void Init(const RenderConfig& cfg);
		void Shutdown();

		void PollEvents() const;
		void SwapBuffers() const;

		[[nodiscard]] bool ShouldQuit() const;

		void BeginFrame();
		void EndFrame();

		void SetClearColor(float r, float g, float b, float a = 1.0f);
	private:
		struct Impl;
		std::unique_ptr<Impl> m_Impl;
	};

}
