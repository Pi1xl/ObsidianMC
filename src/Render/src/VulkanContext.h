#pragma once

#include <vector>

#include <vulkan/vulkan.h>

struct GLFWwindow;

namespace mcx::render {

	class VulkanContext
	{
	public:
		void Init(GLFWwindow* window, bool enableValidation = true);
		void Shutdown();

		bool BeginFrame();
		void EndFrame();

		void SetClearColor(float r, float g, float b, float a = 1.0f)
		{
			m_ClearColor[0] = r;
			m_ClearColor[1] = g;
			m_ClearColor[2] = b;
			m_ClearColor[3] = a;
		}
	private:
		// Init helpers
		void CreateInstance();
		void CreateSurface(GLFWwindow* window);
		void PickPhysicalDevice();
		void CreateDeviceAndQueues();
		void CreateSwapchain();
		void CreateCommandResources();
		void CreateSync();

		// Small utilities
		void RecordClearCmd(uint32_t imageIndex);
		VkImageView CreateImageView(VkImage img, VkFormat fmt);
	private:
		bool m_ValidationEnabled = false;

		// Core
		VkInstance m_Instance = VK_NULL_HANDLE;
		VkSurfaceKHR m_Surface = VK_NULL_HANDLE;
		VkPhysicalDevice m_PhysicalDevice = VK_NULL_HANDLE;
		VkDevice m_Device = VK_NULL_HANDLE;

		// Queues
		uint32_t m_GraphicsQFamily = 0;
		uint32_t m_PresentQFamily = 0;
		VkQueue m_GraphicsQ = VK_NULL_HANDLE;
		VkQueue m_PresentQ = VK_NULL_HANDLE;

		// Swapchain
		VkSwapchainKHR m_Swapchain = VK_NULL_HANDLE;
		VkFormat m_SwapFormat{};
		VkExtent2D m_SwapExtent{};
		std::vector<VkImage> m_SwapImages{};
		std::vector<VkImageView> m_SwapImageViews{};

		// Commands
		VkCommandPool m_CommandPool = VK_NULL_HANDLE;
		VkCommandBuffer m_CommandBuffer = VK_NULL_HANDLE;

		// Synchronization
		VkSemaphore m_SemImageAvail = VK_NULL_HANDLE;
		VkSemaphore m_SemRenderDone = VK_NULL_HANDLE;
		VkFence m_InFlight = VK_NULL_HANDLE;

		// Per-frame state
		uint32_t m_ImageIndex = 0;
		float m_ClearColor[4] = { 0.0f, 0.0f, 0.0f, 1.0f }; // RGBA
	};

}
