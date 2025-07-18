#pragma once

#include <memory>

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

namespace mcx {

	// Unique ownership (default)
	template<typename T>
	using Scope = std::unique_ptr<T>;

	template<typename T, typename... Args>
	constexpr Scope<T> MakeScope(Args&&... args) {
		return std::make_unique<T>(std::forward<Args>(args)...);
	}

	// Shared ownership
	template<typename T>
	using Ref = std::shared_ptr<T>;

	template<typename T, typename... Args>
	constexpr Ref<T> MakeRef(Args&&... args) {
		return std::make_shared<T>(std::forward<Args>(args)...);
	}

}
