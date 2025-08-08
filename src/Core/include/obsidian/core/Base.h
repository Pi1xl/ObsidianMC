#pragma once

#include "obsidian/core/PlatformDetection.h"

// Debug break
#if defined(MCX_COMPILER_MSVC)
	#define MCX_DEBUG_BREAK() __debugbreak()
#elif defined(MCX_COMPILER_GCC) || defined(MCX_COMPILER_CLANG)
	#include <signal.h>
	#define MCX_DEBUG_BREAK() raise(SIGTRAP)
#else
	#error "Unknown compiler for debug break"
#endif
