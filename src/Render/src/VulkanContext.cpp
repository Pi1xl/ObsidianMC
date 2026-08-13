#include "VulkanContext.h"

#include <vector>
#include <array>
#include <stdexcept>
#include <cstring>
#include <algorithm>

#include <GLFW/glfw3.h>

#define VK_CHECK(x) { \
	VkResult _r = (x); \
	if (_r != VK_SUCCESS) { \
		throw std::runtime_error("Vulkan error: " + std::to_string(_r)); \
	} \
}

namespace mcx::render {

	static std::vector<const char*> GetRequiredExtensions()
	{
		uint32_t count = 0;
		const char** req = glfwGetRequiredInstanceExtensions(&count);
		std::vector<const char*> exts(req, req + count);
#ifndef NDEBUG
		exts.emplace_back(VK_EXT_DEBUG_UTILS_EXTENSION_NAME);
#endif
		return exts;
	}

	void VulkanContext::Init(GLFWwindow* window, bool enableValidation)
	{
		m_ValidationEnabled = enableValidation;

		CreateInstance();
		CreateSurface(window);
		PickPhysicalDevice();
		CreateDeviceAndQueues();
		CreateSwapchain();
		CreateCommandResources();
		CreateSync();
	}

	void VulkanContext::Shutdown()
	{
		if (m_Device) vkDeviceWaitIdle(m_Device);

		if (m_SemRenderDone) vkDestroySemaphore(m_Device, m_SemRenderDone, nullptr);
		if (m_SemImageAvail) vkDestroySemaphore(m_Device, m_SemImageAvail, nullptr);
		if (m_InFlight) vkDestroyFence(m_Device, m_InFlight, nullptr);

		if (m_CommandPool) vkDestroyCommandPool(m_Device, m_CommandPool, nullptr);

		if (!m_SwapImageViews.empty())
		{
			for (auto view : m_SwapImageViews)
				vkDestroyImageView(m_Device, view, nullptr);
			m_SwapImageViews.clear();
		}

		if (!m_SwapImages.empty())
		{
			for (auto img : m_SwapImages)
				vkDestroyImage(m_Device, img, nullptr);
			m_SwapImages.clear();
		}

		if (m_Swapchain) vkDestroySwapchainKHR(m_Device, m_Swapchain, nullptr);

		if (m_Device) vkDestroyDevice(m_Device, nullptr);
		if (m_Surface) vkDestroySurfaceKHR(m_Instance, m_Surface, nullptr);
		if (m_Instance) vkDestroyInstance(m_Instance, nullptr);

		m_Device = VK_NULL_HANDLE;
		m_Instance = VK_NULL_HANDLE;
	}

	bool VulkanContext::BeginFrame()
	{
		// Wait previous frame
		VK_CHECK(vkWaitForFences(m_Device, 1, &m_InFlight, VK_TRUE, UINT64_MAX));
		VK_CHECK(vkResetFences(m_Device, 1, &m_InFlight));

		// Acquire image
		VkResult acq = vkAcquireNextImageKHR(
			m_Device, m_Swapchain, UINT64_MAX, m_SemImageAvail, VK_NULL_HANDLE, &m_ImageIndex);

		if (acq == VK_ERROR_OUT_OF_DATE_KHR) {
			// TODO: Recreate swapchain
			return false;
		}
		VK_CHECK(acq);

		RecordClearCmd(m_ImageIndex);
		return true;
	}

	void VulkanContext::EndFrame()
	{
		// Submit command buffer
		VkPipelineStageFlags waitStage = VK_PIPELINE_STAGE_COLOR_ATTACHMENT_OUTPUT_BIT;

		VkSubmitInfo submit{ VK_STRUCTURE_TYPE_SUBMIT_INFO };
		submit.waitSemaphoreCount = 1;
		submit.pWaitSemaphores = &m_SemImageAvail;
		submit.pWaitDstStageMask = &waitStage;
		submit.commandBufferCount = 1;
		submit.pCommandBuffers = &m_CommandBuffer;
		submit.signalSemaphoreCount = 1;
		submit.pSignalSemaphores = &m_SemRenderDone;

		VK_CHECK(vkQueueSubmit(m_GraphicsQ, 1, &submit, m_InFlight));

		// Present the image
		VkPresentInfoKHR present{ VK_STRUCTURE_TYPE_PRESENT_INFO_KHR };
		present.waitSemaphoreCount = 1;
		present.pWaitSemaphores = &m_SemRenderDone;
		present.swapchainCount = 1;
		present.pSwapchains = &m_Swapchain;
		present.pImageIndices = &m_ImageIndex;

		VkResult pr = vkQueuePresentKHR(m_PresentQ, &present);
		if (pr == VK_ERROR_OUT_OF_DATE_KHR || pr == VK_SUBOPTIMAL_KHR) {
			// TODO: Recreate swapchain
			return;
		}
		VK_CHECK(pr);
	}

	void VulkanContext::CreateInstance()
	{
		VkApplicationInfo app{ VK_STRUCTURE_TYPE_APPLICATION_INFO };
		app.pApplicationName = "ObsidianMC";
		app.applicationVersion = VK_MAKE_VERSION(1, 0, 0);
		app.pEngineName = "Obsidian";
		app.engineVersion = VK_MAKE_VERSION(0, 1, 0);
		app.apiVersion = VK_API_VERSION_1_3;

		auto exts = GetRequiredExtensions();

#ifndef NDEBUG
		const char* layers[] = { "VK_LAYER_KHRONOS_validation" };
#endif

		VkInstanceCreateInfo ci{ VK_STRUCTURE_TYPE_INSTANCE_CREATE_INFO };
		ci.pApplicationInfo = &app;
		ci.enabledExtensionCount = static_cast<uint32_t>(exts.size());
		ci.ppEnabledExtensionNames = exts.data();
#ifndef NDEBUG
		ci.enabledLayerCount = 1;
		ci.ppEnabledLayerNames = layers;
#endif

		VK_CHECK(vkCreateInstance(&ci, nullptr, &m_Instance));
	}

	void VulkanContext::CreateSurface(GLFWwindow* window)
	{
		VK_CHECK(glfwCreateWindowSurface(m_Instance, window, nullptr, &m_Surface));
	}

	void VulkanContext::PickPhysicalDevice()
	{
		uint32_t count = 0;
		VK_CHECK(vkEnumeratePhysicalDevices(m_Instance, &count, nullptr));
		if (!count) throw std::runtime_error("No Vulkan physical devices found");

		std::vector<VkPhysicalDevice> devices(count);
		VK_CHECK(vkEnumeratePhysicalDevices(m_Instance, &count, devices.data()));

		for (auto device : devices)
		{
			// Queue families
			uint32_t qCount = 0;
			vkGetPhysicalDeviceQueueFamilyProperties(device, &qCount, nullptr);
			std::vector<VkQueueFamilyProperties> qFamilies(qCount);
			vkGetPhysicalDeviceQueueFamilyProperties(device, &qCount, qFamilies.data());

			for (uint32_t i = 0; i < qCount; ++i)
			{
				VkBool32 present = VK_FALSE;
				vkGetPhysicalDeviceSurfaceSupportKHR(device, i, m_Surface, &present);
				bool graphics = (qFamilies[i].queueFlags & VK_QUEUE_GRAPHICS_BIT) != 0;
				if (graphics) m_GraphicsQFamily = i;
				if (present) m_PresentQFamily = i;
			}

			if (m_GraphicsQFamily || m_PresentQFamily || qCount > 0)
			{
				// Verify swapchain support
				uint32_t fmtCount = 0, pmCount = 0;
				vkGetPhysicalDeviceSurfaceFormatsKHR(device, m_Surface, &fmtCount, nullptr);
				vkGetPhysicalDeviceSurfacePresentModesKHR(device, m_Surface, &pmCount, nullptr);
				if (fmtCount && pmCount) {
					m_PhysicalDevice = device;
					break;
				}
			}
		}

		if (!m_PhysicalDevice)
			throw std::runtime_error("No suitable GPU with present support");
	}

	void VulkanContext::CreateDeviceAndQueues()
	{
		float priority = 1.0f;
		std::vector<VkDeviceQueueCreateInfo> qcis;
		std::vector<uint32_t> unique = { m_GraphicsQFamily };
		if (m_PresentQFamily != m_GraphicsQFamily) unique.emplace_back(m_PresentQFamily);

		for (uint32_t qf : unique)
		{
			VkDeviceQueueCreateInfo qci{ VK_STRUCTURE_TYPE_DEVICE_QUEUE_CREATE_INFO };
			qci.queueFamilyIndex = qf;
			qci.queueCount = 1;
			qci.pQueuePriorities = &priority;
			qcis.emplace_back(qci);
		}

		VkPhysicalDeviceVulkan13Features v13{ VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_VULKAN_1_3_FEATURES };
		v13.synchronization2 = VK_TRUE;
		v13.dynamicRendering = VK_TRUE;

		const char* exts = { VK_KHR_SWAPCHAIN_EXTENSION_NAME };

		VkPhysicalDeviceFeatures features{};
		VkDeviceCreateInfo dci{ VK_STRUCTURE_TYPE_DEVICE_CREATE_INFO };
		dci.queueCreateInfoCount = static_cast<uint32_t>(qcis.size());
		dci.pQueueCreateInfos = qcis.data();
		dci.pEnabledFeatures = &features;
		dci.pNext = &v13; // Vulkan 1.3 features
		dci.enabledExtensionCount = 1;
		dci.ppEnabledExtensionNames = &exts;
#ifndef NDEBUG
		constexpr std::array<const char*, 2> layers = { "VK_LAYER_KHRONOS_validation" };
		dci.enabledLayerCount = 1;
		dci.ppEnabledLayerNames = layers.data();
#endif

		VK_CHECK(vkCreateDevice(m_PhysicalDevice, &dci, nullptr, &m_Device));
		vkGetDeviceQueue(m_Device, m_GraphicsQFamily, 0, &m_GraphicsQ);
		vkGetDeviceQueue(m_Device, m_PresentQFamily, 0, &m_PresentQ);
	}

	void VulkanContext::CreateSwapchain()
	{
		// Formats
		uint32_t fmtCount = 0;
		vkGetPhysicalDeviceSurfaceFormatsKHR(m_PhysicalDevice, m_Surface, &fmtCount, nullptr);
		std::vector<VkSurfaceFormatKHR> formats(fmtCount);
		vkGetPhysicalDeviceSurfaceFormatsKHR(m_PhysicalDevice, m_Surface, &fmtCount, formats.data());

		// Pick a SRGB-ish if available, or just the first one
		VkSurfaceFormatKHR chosen = formats[0];
		for (auto f : formats)
		{
			if (f.format == VK_FORMAT_B8G8R8A8_SRGB && f.colorSpace == VK_COLOR_SPACE_SRGB_NONLINEAR_KHR)
				{ chosen = f; break;}
			if (f.format == VK_FORMAT_B8G8R8A8_UNORM)
				{ chosen = f; } // Decent fallback
		}
		m_SwapFormat = chosen.format;

		// Present modes
		uint32_t pmCount = 0;
		vkGetPhysicalDeviceSurfacePresentModesKHR(m_PhysicalDevice, m_Surface, &pmCount, nullptr);
		std::vector<VkPresentModeKHR> presentModes(pmCount);
		vkGetPhysicalDeviceSurfacePresentModesKHR(m_PhysicalDevice, m_Surface, &pmCount, presentModes.data());

		VkPresentModeKHR presentMode = VK_PRESENT_MODE_FIFO_KHR; // Always available
		if (std::find(presentModes.begin(), presentModes.end(), VK_PRESENT_MODE_MAILBOX_KHR) != presentModes.end())
			presentMode = VK_PRESENT_MODE_MAILBOX_KHR;

		// Surface capabilities -> extent
		VkSurfaceCapabilitiesKHR capabilities{};
		vkGetPhysicalDeviceSurfaceCapabilitiesKHR(m_PhysicalDevice, m_Surface, &capabilities);
		if (capabilities.currentExtent.width != UINT32_MAX) {
			m_SwapExtent = capabilities.currentExtent;
		} else {
			// Fallback to window framebuffer size
			// TODO: Make this dynamic (from GLFWwindow)
			int width = 0, height = 0;
			m_SwapExtent = {
				static_cast<uint32_t>(std::clamp(1280, static_cast<int>(capabilities.minImageExtent.width), static_cast<int>(capabilities.maxImageExtent.width))),
				static_cast<uint32_t>(std::clamp(720, static_cast<int>(capabilities.minImageExtent.height), static_cast<int>(capabilities.maxImageExtent.height)))
			};
		}

		uint32_t imageCount = capabilities.minImageCount + 1;
		if (capabilities.maxImageCount > 0 && imageCount > capabilities.maxImageCount)
			imageCount = capabilities.maxImageCount;

		VkSwapchainCreateInfoKHR sci{ VK_STRUCTURE_TYPE_SWAPCHAIN_CREATE_INFO_KHR };
		sci.surface = m_Surface;
		sci.minImageCount = imageCount;
		sci.imageFormat = m_SwapFormat;
		sci.imageColorSpace = chosen.colorSpace;
		sci.imageExtent = m_SwapExtent;
		sci.imageArrayLayers = 1;
		sci.imageUsage = VK_IMAGE_USAGE_TRANSFER_DST_BIT;
		// Sharing mode
		std::array<uint32_t, 2> qidx = { m_GraphicsQFamily, m_PresentQFamily };
		if (m_GraphicsQFamily != m_PresentQFamily) {
			sci.imageSharingMode = VK_SHARING_MODE_CONCURRENT;
			sci.queueFamilyIndexCount = 2;
			sci.pQueueFamilyIndices = qidx.data();
		} else {
			sci.imageSharingMode = VK_SHARING_MODE_EXCLUSIVE;
		}
		sci.preTransform = capabilities.currentTransform;
		sci.compositeAlpha = VK_COMPOSITE_ALPHA_OPAQUE_BIT_KHR;
		sci.presentMode = presentMode;
		sci.clipped = VK_TRUE;

		VK_CHECK(vkCreateSwapchainKHR(m_Device, &sci, nullptr, &m_Swapchain));

		uint32_t got = 0;
		VK_CHECK(vkGetSwapchainImagesKHR(m_Device, m_Swapchain, &got, nullptr));
		m_SwapImages.resize(got);
		VK_CHECK(vkGetSwapchainImagesKHR(m_Device, m_Swapchain, &got, m_SwapImages.data()));

		m_SwapImageViews.resize(got); // m_SwapImages.size() == got
		for (size_t i = 0; i < got; ++i)
			m_SwapImageViews[i] = CreateImageView(m_SwapImages[i], m_SwapFormat);
	}

	void VulkanContext::CreateCommandResources()
	{
		VkCommandPoolCreateInfo pci{ VK_STRUCTURE_TYPE_COMMAND_POOL_CREATE_INFO };
		pci.queueFamilyIndex = m_GraphicsQFamily;
		pci.flags = VK_COMMAND_POOL_CREATE_RESET_COMMAND_BUFFER_BIT;
		VK_CHECK(vkCreateCommandPool(m_Device, &pci, nullptr, &m_CommandPool));

		VkCommandBufferAllocateInfo ai{ VK_STRUCTURE_TYPE_COMMAND_BUFFER_ALLOCATE_INFO };
		ai.commandPool = m_CommandPool;
		ai.level = VK_COMMAND_BUFFER_LEVEL_PRIMARY;
		ai.commandBufferCount = 1;
		VK_CHECK(vkAllocateCommandBuffers(m_Device, &ai, &m_CommandBuffer));
	}

	void VulkanContext::CreateSync()
	{
		VkSemaphoreCreateInfo si{ VK_STRUCTURE_TYPE_SEMAPHORE_CREATE_INFO };
		VkFenceCreateInfo fi{ VK_STRUCTURE_TYPE_FENCE_CREATE_INFO };
		fi.flags = VK_FENCE_CREATE_SIGNALED_BIT; // So first frame doesn't hang

		VK_CHECK(vkCreateSemaphore(m_Device, &si, nullptr, &m_SemImageAvail));
		VK_CHECK(vkCreateSemaphore(m_Device, &si, nullptr, &m_SemRenderDone));
		VK_CHECK(vkCreateFence(m_Device, &fi, nullptr, &m_InFlight));
	}

	void VulkanContext::RecordClearCmd(uint32_t imageIndex)
	{
		VK_CHECK(vkResetCommandBuffer(m_CommandBuffer, 0));
		VkCommandBufferBeginInfo bi{ VK_STRUCTURE_TYPE_COMMAND_BUFFER_BEGIN_INFO };
		VK_CHECK(vkBeginCommandBuffer(m_CommandBuffer, &bi));

		VkImage image = m_SwapImages[imageIndex];

		// Barrier: UNDEFINED -> TRANSFER_DST_OPTIMAL (discard old contents)
		VkImageMemoryBarrier2 barrier1{ VK_STRUCTURE_TYPE_IMAGE_MEMORY_BARRIER_2 };
		barrier1.srcStageMask = VK_PIPELINE_STAGE_2_TOP_OF_PIPE_BIT;
		barrier1.srcAccessMask = 0;
		barrier1.dstStageMask = VK_PIPELINE_STAGE_2_TRANSFER_BIT;
		barrier1.dstAccessMask = VK_ACCESS_2_TRANSFER_WRITE_BIT;
		barrier1.oldLayout = VK_IMAGE_LAYOUT_UNDEFINED;
		barrier1.newLayout = VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL;
		barrier1.image = image;
		barrier1.subresourceRange = { VK_IMAGE_ASPECT_COLOR_BIT, 0, 1, 0, 1 };

		VkDependencyInfo dep1{ VK_STRUCTURE_TYPE_DEPENDENCY_INFO };
		dep1.imageMemoryBarrierCount = 1;
		dep1.pImageMemoryBarriers = &barrier1;
		vkCmdPipelineBarrier2(m_CommandBuffer, &dep1);

		// Clear
		VkClearColorValue clr{ { m_ClearColor[0], m_ClearColor[1], m_ClearColor[2], m_ClearColor[3] } };
		VkImageSubresourceRange range{ VK_IMAGE_ASPECT_COLOR_BIT, 0, 1, 0, 1 };
		vkCmdClearColorImage(m_CommandBuffer, image, VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL, &clr, 1, &range);

		// Barrier: TRANSFER_DST_OPTIMAL -> PRESENT_SRC_KHR
		VkImageMemoryBarrier2 barrier2{ VK_STRUCTURE_TYPE_IMAGE_MEMORY_BARRIER_2 };
		barrier2.srcStageMask = VK_PIPELINE_STAGE_2_TRANSFER_BIT;
		barrier2.srcAccessMask = VK_ACCESS_2_TRANSFER_WRITE_BIT;
		barrier2.dstStageMask = VK_PIPELINE_STAGE_2_BOTTOM_OF_PIPE_BIT;
		barrier2.dstAccessMask = 0;
		barrier2.oldLayout = VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL;
		barrier2.newLayout = VK_IMAGE_LAYOUT_PRESENT_SRC_KHR;
		barrier2.image = image;
		barrier2.subresourceRange = { VK_IMAGE_ASPECT_COLOR_BIT, 0, 1, 0, 1 };

		VkDependencyInfo dep2{ VK_STRUCTURE_TYPE_DEPENDENCY_INFO };
		dep2.imageMemoryBarrierCount = 1;
		dep2.pImageMemoryBarriers = &barrier2;
		vkCmdPipelineBarrier2(m_CommandBuffer, &dep2);

		VK_CHECK(vkEndCommandBuffer(m_CommandBuffer));
	}

	VkImageView VulkanContext::CreateImageView(VkImage img, VkFormat fmt)
	{
		VkImageViewCreateInfo ci{ VK_STRUCTURE_TYPE_IMAGE_VIEW_CREATE_INFO };
		ci.image = img;
		ci.viewType = VK_IMAGE_VIEW_TYPE_2D;
		ci.format = fmt;
		ci.subresourceRange = { VK_IMAGE_ASPECT_COLOR_BIT, 0, 1, 0, 1 };

		VkImageView view;
		VK_CHECK(vkCreateImageView(m_Device, &ci, nullptr, &view));
		return view;
	}

}
