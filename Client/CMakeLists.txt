add_library(ObsidianClientLib
    src/network/ClientNetworkManager.cpp
    src/ClientApp.cpp
    src/ClientStub.cpp
)
target_include_directories(ObsidianClientLib PUBLIC include)
target_link_libraries(ObsidianClientLib PUBLIC ObsidianCore)

add_executable(ObsidianClient
    src/Main.cpp
)
target_link_libraries(ObsidianClient PRIVATE ObsidianClientLib)
