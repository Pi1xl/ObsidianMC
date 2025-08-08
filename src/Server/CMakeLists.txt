add_library(ObsidianServerLib
        src/server/ServerApp.cpp
        src/server/ServerLoop.cpp
        src/server/network/ServerNetworkManager.cpp
)

target_include_directories(ObsidianServerLib PUBLIC include)
target_link_libraries(ObsidianServerLib PUBLIC ObsidianCore)

add_executable(ObsidianServer
        src/server/Main.cpp
)

target_link_libraries(ObsidianServer PRIVATE ObsidianServerLib)
target_compile_definitions(ObsidianServer PRIVATE OBMC_SERVER_BUILD)

