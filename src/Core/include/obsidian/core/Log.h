#pragma once

#include <memory>
#include <string_view>

#include <spdlog/spdlog.h>

namespace mcx::LoggerID {

	inline constexpr std::string_view CORE = "Core";
	inline constexpr std::string_view CLIENT = "Client";
	inline constexpr std::string_view SERVER = "Server";

	inline constexpr std::string_view NETWORK = "Network";
	inline constexpr std::string_view RENDER = "Render";

	inline constexpr std::string_view MOD_PREFIX = "Mod.";

}

namespace mcx::Logger {

	std::shared_ptr<spdlog::logger> CreateLogger(std::string_view id);

	std::shared_ptr<spdlog::logger> Get(std::string_view id);

	// Clear dynamic logger (e.g. on mod unload)
	void Unregister(std::string_view id);

	void Init();

	void SetLevel(std::string_view id, spdlog::level::level_enum level);

	template<typename... Args>
	inline void Log(spdlog::level::level_enum level, const std::shared_ptr<spdlog::logger>& logger, Args&&... args)
	{
		logger->log(level, std::forward<Args>(args)...);
	}

	template<typename... Args>
	inline void Log(spdlog::level::level_enum level, std::string_view id, Args&&... args)
	{
		auto logger = Get(id);
		logger->log(level, std::forward<Args>(args)...);
	}

	template<typename T, typename... Args>
	inline void Trace(T&& target, Args&&... args)
	{
		Log(spdlog::level::trace, std::forward<T>(target), std::forward<Args>(args)...);
	}

	template<typename T, typename... Args>
	inline void Debug(T&& target, Args&&... args)
	{
		Log(spdlog::level::debug, std::forward<T>(target), std::forward<Args>(args)...);
	}

	template<typename T, typename... Args>
	inline void Info(T&& target, Args&&... args)
	{
		Log(spdlog::level::info, std::forward<T>(target), std::forward<Args>(args)...);
	}

	template<typename T, typename... Args>
	inline void Warn(T&& target, Args&&... args)
	{
		Log(spdlog::level::warn, std::forward<T>(target), std::forward<Args>(args)...);
	}

	template<typename T, typename... Args>
	inline void Error(T&& target, Args&&... args)
	{
		Log(spdlog::level::err, std::forward<T>(target), std::forward<Args>(args)...);
	}

	template<typename T, typename... Args>
	inline void Critical(T&& target, Args&&... args)
	{
		Log(spdlog::level::critical, std::forward<T>(target), std::forward<Args>(args)...);
	}

}

#define DEFINE_LOGGER(NAME, ID) \
namespace mcx::Logger { \
	inline std::shared_ptr<spdlog::logger> Get##NAME##Logger() { \
		static auto logger = CreateLogger(ID); \
		return logger; \
	} \
} \
namespace mcx::Logger::NAME { \
	template <typename... Args> \
	inline void Trace(fmt::format_string<Args...> fmt, Args&&... args) { \
		mcx::Logger::Trace(ID, fmt, std::forward<Args>(args)...); \
	} \
	template <typename... Args> \
	inline void Debug(fmt::format_string<Args...> fmt, Args&&... args) { \
		mcx::Logger::Debug(ID, fmt, std::forward<Args>(args)...); \
	} \
	template <typename... Args> \
	inline void Info(fmt::format_string<Args...> fmt, Args&&... args) { \
		mcx::Logger::Info(ID, fmt, std::forward<Args>(args)...); \
	} \
	template <typename... Args> \
	inline void Warn(fmt::format_string<Args...> fmt, Args&&... args) { \
		mcx::Logger::Warn(ID, fmt, std::forward<Args>(args)...); \
	} \
	template <typename... Args> \
	inline void Error(fmt::format_string<Args...> fmt, Args&&... args) { \
		mcx::Logger::Error(ID, fmt, std::forward<Args>(args)...); \
	} \
	template <typename... Args> \
	inline void Critical(fmt::format_string<Args...> fmt, Args&&... args) { \
		mcx::Logger::Critical(ID, fmt, std::forward<Args>(args)...); \
	} \
}

DEFINE_LOGGER(Core, mcx::LoggerID::CORE);
DEFINE_LOGGER(Client, mcx::LoggerID::CLIENT);
DEFINE_LOGGER(Server, mcx::LoggerID::SERVER);
DEFINE_LOGGER(Network, mcx::LoggerID::NETWORK);
DEFINE_LOGGER(Render, mcx::LoggerID::RENDER);

#undef DEFINE_LOGGER
