#pragma once

#include "obsidian/core/Base.h"

#include <spdlog/spdlog.h>
#include <spdlog/fmt/ostr.h>

namespace mcx {

	class Logger
	{
	public:
		static void Init();

		inline static Ref<spdlog::logger> GetCoreLogger() { return s_CoreLogger; }
		inline static Ref<spdlog::logger> GetClientLogger() { return s_ClientLogger; }
	private:
		static Ref<spdlog::logger> s_CoreLogger;
		static Ref<spdlog::logger> s_ClientLogger;
	};

}

#define MCX_CORE_TRACE(...) ::mcx::Logger::GetCoreLogger()->trace(__VA_ARGS__)
#define MCX_CORE_INFO(...)  ::mcx::Logger::GetCoreLogger()->info(__VA_ARGS__)
#define MCX_CORE_WARN(...)  ::mcx::Logger::GetCoreLogger()->warn(__VA_ARGS__)
#define MCX_CORE_ERROR(...) ::mcx::Logger::GetCoreLogger()->error(__VA_ARGS__)
#define MCX_CORE_FATAL(...) ::mcx::Logger::GetCoreLogger()->critical(__VA_ARGS__)

#define MCX_TRACE(...)      ::mcx::Logger::GetClientLogger()->trace(__VA_ARGS__)
#define MCX_INFO(...)       ::mcx::Logger::GetClientLogger()->info(__VA_ARGS__)
#define MCX_WARN(...)       ::mcx::Logger::GetClientLogger()->warn(__VA_ARGS__)
#define MCX_ERROR(...)      ::mcx::Logger::GetClientLogger()->error(__VA_ARGS__)
#define MCX_FATAL(...)      ::mcx::Logger::GetClientLogger()->critical(__VA_ARGS__)
