#pragma once

// Platform detection macros
#if defined(_WIN32) || defined(_WIN64)
	#define MCX_PLATFORM_WINDOWS
#elif defined(__linux__)
	#define MCX_PLATFORM_LINUX
#elif defined(__APPLE__) || defined(__MACH__)
	#define MCX_PLATFORM_MACOS
#else
	#error "Unknown platform"
#endif

// Architecture detection macros
#if defined(__x86_64__) || defined(_M_X64) || defined(__amd64__)
	#define MCX_ARCH_X64
#elif defined(__i386__) || defined(_M_IX86) || defined(__i686__)
	#define MCX_ARCH_X86
#else
	#error "Unknown architecture"
#endif

// Compiler detection macros
#if defined(__clang__)
	#define MCX_COMPILER_CLANG
#elif defined(__GNUC__) || defined(__GNUG__)
	#define MCX_COMPILER_GCC
#elif defined(_MSC_VER)
	#define MCX_COMPILER_MSVC
#else
	#error "Unknown compiler"
#endif

// Debug/Release detection macros
#if defined(_DEBUG) || !defined(NDEBUG)
	#define MCX_DEBUG_BUILD
#elif defined(NDEBUG)
	#define MCX_RELEASE_BUILD
#else
	#error "Unknown build type"
#endif
