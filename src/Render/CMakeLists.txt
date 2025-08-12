find_package(Vulkan REQUIRED)

add_library(ObsidianRender
        src/Renderer.cpp
        src/VulkanContext.cpp
        src/window/Window.cpp
)

target_link_libraries(ObsidianRender
    PUBLIC ObsidianCore
    PRIVATE
        glfw
        Vulkan::Vulkan
)

target_include_directories(ObsidianRender
    PUBLIC include
    PRIVATE src
)
