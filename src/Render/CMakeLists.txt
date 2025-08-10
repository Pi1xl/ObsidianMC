add_library(ObsidianRender
        src/Renderer.cpp
        src/window/Window.cpp
)

target_link_libraries(ObsidianRender
    PUBLIC ObsidianCore
    PRIVATE glfw
)

target_include_directories(ObsidianRender
    PUBLIC include
    PRIVATE src
)
