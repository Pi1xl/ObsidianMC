#include "obsidian/core/Log.h"

#include <spdlog/sinks/stdout_color_sinks.h>
#include <spdlog/sinks/basic_file_sink.h>

namespace mcx::Logger {

	static std::shared_ptr<spdlog::sinks::stdout_color_sink_mt> s_ConsoleSink;
	static std::shared_ptr<spdlog::sinks::basic_file_sink_mt> s_FileSink;
	static std::vector<spdlog::sink_ptr> s_Sinks;

	static void SetupSinks() {
		s_ConsoleSink = std::make_shared<spdlog::sinks::stdout_color_sink_mt>();
		s_ConsoleSink->set_pattern("%^[%T] %n: %v%$");

		s_FileSink = std::make_shared<spdlog::sinks::basic_file_sink_mt>("obsidian.log", true);
		s_FileSink->set_pattern("[%T] [%l] %n: %v");

		s_Sinks = { s_ConsoleSink, s_FileSink };
	}

	std::shared_ptr<spdlog::logger> CreateLogger(std::string_view id)
	{
		auto logger = std::make_shared<spdlog::logger>(std::string(id), s_Sinks.begin(), s_Sinks.end());
		logger->set_level(spdlog::level::trace); // TODO: set from config
		logger->flush_on(spdlog::level::info);
		spdlog::register_logger(logger);
		return logger;
	}

	std::shared_ptr<spdlog::logger> Get(std::string_view id)
	{
		if (auto logger = spdlog::get(std::string(id)))
			return logger;

		Logger::Core::Warn("Logger with ID '{}' not found, creating new logger.", id);
		return CreateLogger(id);
	}

	void UnregisterLogger(std::string_view id)
	{
		spdlog::drop(std::string(id));
	}

	void Init()
	{
		if (s_Sinks.empty())
			SetupSinks();

		spdlog::set_level(spdlog::level::info);
		spdlog::set_pattern("[%T] [%l] %n: %v");

		CreateLogger(LoggerID::CORE);
		CreateLogger(LoggerID::CLIENT);
		CreateLogger(LoggerID::SERVER);
		CreateLogger(LoggerID::NETWORK);
		CreateLogger(LoggerID::RENDER);
	}

	void SetLevel(std::string_view id, spdlog::level::level_enum level)
	{
		if (auto logger = Get(id))
			logger->set_level(level);
	}


}
