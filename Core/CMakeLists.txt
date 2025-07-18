add_library(ObsidianCore
	src/Log.cpp
)

target_include_directories(ObsidianCore PUBLIC include)
target_link_libraries(ObsidianCore PUBLIC glm spdlog::spdlog)
