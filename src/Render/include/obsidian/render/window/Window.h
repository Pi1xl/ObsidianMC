#pragma once

#include <memory>
#include <cstdint>

namespace mcx::render {

	class Window
	{
	public:
		struct CreateInfo
		{
			uint32_t Width;
			uint32_t Height;
			const char* Title;
		};

		explicit Window(const CreateInfo& ci);
		~Window();

		void PollEvents() const;
		void SwapBuffers() const;

		[[nodiscard]] bool ShouldClose() const;
		void SetShouldClose(bool value) const;

		[[nodiscard]] void* Handle() const;
	private:
		struct Impl;
		std::unique_ptr<Impl> m_Impl;
	};

}
