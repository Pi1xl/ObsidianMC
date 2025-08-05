#pragma once

#include <cstdint>

#define STRINGIFY_IMPL(x) #x
#define STRINGIFY(x) STRINGIFY_IMPL(x)

#define MCX_VERSION_MAJOR 1
#define MCX_VERSION_MINOR 0
#define MCX_VERSION_PATCH 0

namespace mcx::version {

	constexpr uint8_t MAJOR_VERSION = MCX_VERSION_MAJOR;
	constexpr uint8_t MINOR_VERSION = MCX_VERSION_MINOR;
	constexpr uint8_t PATCH_VERSION = MCX_VERSION_PATCH;

	// Protocol version format: 0xMMmmpp
	// where MM is major, mm is minor, and pp is patch version
	constexpr uint32_t PROTOCOL_VERSION = (MAJOR_VERSION << 16) | (MINOR_VERSION << 8) | PATCH_VERSION;
	constexpr auto VERSION_STRING =
		STRINGIFY(MCX_VERSION_MAJOR) "."
		STRINGIFY(MCX_VERSION_MINOR) "."
		STRINGIFY(MCX_VERSION_PATCH);

}

#undef STRINGIFY_IMPL
#undef STRINGIFY
#undef MCX_VERSION_MAJOR
#undef MCX_VERSION_MINOR
#undef MCX_VERSION_PATCH
