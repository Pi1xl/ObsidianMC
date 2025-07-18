add_library(ObsidianServerLib
    src/ServerApp.cpp
    src/ServerLoop.cpp
)
target_include_directories(ObsidianServerLib PUBLIC include)
target_link_libraries(ObsidianServerLib PUBLIC ObsidianCore)

add_executable(ObsidianServer
    src/Main.cpp
)
target_link_libraries(ObsidianServer PRIVATE ObsidianServerLib)
target_compile_definitions(ObsidianServer PRIVATE OBMC_SERVER_BUILD)

