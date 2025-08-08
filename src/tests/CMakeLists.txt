add_executable(ObsidianTests
        src/test_main.cpp
        src/test_logging.cpp
)

target_link_libraries(ObsidianTests PRIVATE ObsidianCore glm spdlog::spdlog)
