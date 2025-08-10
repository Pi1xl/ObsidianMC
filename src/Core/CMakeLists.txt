add_library(ObsidianCore
        src/Log.cpp
        src/legacy/math/GivensParameters.cpp
        src/network/Connection.cpp
        src/network/PacketRegistry.cpp
        src/network/buffer/ByteBuffer.cpp
)

target_precompile_headers(ObsidianCore
    PRIVATE src/pch/pch.h)

target_include_directories(ObsidianCore
    PUBLIC include
    PRIVATE src/pch)

target_link_libraries(ObsidianCore PUBLIC glm spdlog::spdlog nlohmann_json)

target_include_directories(ObsidianCore PUBLIC
    ${asio_SOURCE_DIR}/asio/include
)

if (WIN32)
    target_link_libraries(ObsidianCore PUBLIC ws2_32 mswsock)
    add_compile_definitions(_WIN32_WINNT=0x0601)
endif()
