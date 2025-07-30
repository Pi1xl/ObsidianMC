add_library(ObsidianCore
	src/Log.cpp
    src/legacy/math/GivensParameters.cpp
    src/network/Connection.cpp
    src/network/PacketRegistry.cpp
    src/network/buffer/ByteBuffer.cpp
)

target_include_directories(ObsidianCore PUBLIC include)
target_link_libraries(ObsidianCore PUBLIC glm spdlog::spdlog nlohmann_json)

target_include_directories(ObsidianCore PUBLIC
    ${asio_SOURCE_DIR}/asio/include
)

if (WIN32)
    target_link_libraries(ObsidianCore PUBLIC ws2_32 mswsock)
endif()
