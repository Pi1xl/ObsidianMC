#include "obsidian/core/Log.h"

#include <spdlog/sinks/stdout_color_sinks.h>
#include <spdlog/sinks/basic_file_sink.h>

namespace mcx {

    Ref<spdlog::logger> Logger::s_CoreLogger;
    Ref<spdlog::logger> Logger::s_ClientLogger;

    void Logger::Init()
    {
        std::vector<spdlog::sink_ptr> sinks;

        auto consoleSink = MakeRef<spdlog::sinks::stdout_color_sink_mt>();
        consoleSink->set_pattern("%^[%T] %n: %v%$");

        auto fileSink = MakeRef<spdlog::sinks::basic_file_sink_mt>("obsidian.log", true);
        fileSink->set_pattern("[%T] %n: %v");

        sinks.emplace_back(consoleSink);
        sinks.emplace_back(fileSink);

        s_CoreLogger = MakeRef<spdlog::logger>("Core", sinks.begin(), sinks.end());
        s_CoreLogger->set_level(spdlog::level::trace);
        s_CoreLogger->flush_on(spdlog::level::warn);

        s_ClientLogger = MakeRef<spdlog::logger>("Client", sinks.begin(), sinks.end());
        s_ClientLogger->set_level(spdlog::level::trace);
        s_ClientLogger->flush_on(spdlog::level::warn);

        spdlog::register_logger(s_ClientLogger);
        spdlog::register_logger(s_CoreLogger);
    }

}
