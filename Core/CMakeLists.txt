add_library(ObsidianCore
	src/Log.cpp
    src/network/Connection.cpp
    src/network/buffer/ByteBuffer.cpp
)

target_include_directories(ObsidianCore PUBLIC include)
target_link_libraries(ObsidianCore PUBLIC glm spdlog::spdlog nlohmann_json asio)

target_include_directories(ObsidianCore PUBLIC
    ${asio_SOURCE_DIR}/asio/include
)
