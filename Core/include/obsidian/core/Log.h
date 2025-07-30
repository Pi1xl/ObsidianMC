#pragma once

#include <spdlog/spdlog.h>

namespace mcx {

	class Logger
	{
	public:
		static void Init();

		static std::shared_ptr<spdlog::logger> GetCoreLogger() { return s_CoreLogger; }
		static std::shared_ptr<spdlog::logger> GetClientLogger() { return s_ClientLogger; }
	private:
		static std::shared_ptr<spdlog::logger> s_CoreLogger;
		static std::shared_ptr<spdlog::logger> s_ClientLogger;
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
