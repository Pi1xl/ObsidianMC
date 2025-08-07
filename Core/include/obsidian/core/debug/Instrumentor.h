#pragma once

#define MCX_ENABLE_PROFILING 1 // Master switch

// TODO: Make this not trigger full rebuilds when toggled
#define MCX_PROFILE_NETWORK 1

#if MCX_ENABLE_PROFILING

#include <string>
#include <chrono>
#include <fstream>
#include <thread>
#include <mutex>

namespace mcx::debug {

	struct ProfileResult
	{
		std::string Name;
		long long Start, End;
		std::thread::id ThreadID;
	};

	struct InstrumentationSession
	{
		std::string Name;
	};

	class Instrumentor
	{
	public:
		static Instrumentor& Get()
		{
			static Instrumentor instance;
			return instance;
		}

		void BeginSession(const std::string& name, const std::string& filepath = "results.json")
		{
			std::lock_guard<std::mutex> lock(m_Mutex);
			if (m_CurrentSession)
				InternalEndSession();

			m_OutputStream.open(filepath);
			if (m_OutputStream.is_open()) {
				m_CurrentSession = new InstrumentationSession{ name };
				WriteHeader();
			}
		}

		void EndSession()
		{
			std::lock_guard<std::mutex> lock(m_Mutex);
			InternalEndSession();
		}

		void WriteProfile(const ProfileResult& result)
		{
			std::lock_guard<std::mutex> lock(m_Mutex);
			if (m_CurrentSession)
			{
				if (m_ProfileCount++ > 0)
					m_OutputStream << ",";

				std::string name = result.Name;
				std::replace(name.begin(), name.end(), '"', '\'');

				m_OutputStream << "{";
				m_OutputStream << "\"cat\":\"function\",";
				m_OutputStream << "\"dur\":" << (result.End - result.Start) << ",";
				m_OutputStream << "\"name\":\"" << result.Name << "\",";
				m_OutputStream << "\"ph\":\"X\",";
				m_OutputStream << "\"pid\":0,";
				m_OutputStream << "\"tid\":" << std::hash<std::thread::id>{}(result.ThreadID) << ",";
				m_OutputStream << "\"ts\":" << result.Start;
				m_OutputStream << "}";

				m_OutputStream.flush();
			}
		}
	private:
		Instrumentor() = default;
		~Instrumentor() { EndSession(); }

		void WriteHeader()
		{
			m_OutputStream << "{\"otherData\": {},\"traceEvents\":[";
			m_OutputStream.flush();
		}

		void WriteFooter()
		{
			m_OutputStream << "]}";
			m_OutputStream.flush();
		}

		void InternalEndSession()
		{
			if (m_CurrentSession)
			{
				WriteFooter();
				m_OutputStream.close();
				delete m_CurrentSession;
				m_CurrentSession = nullptr;
				m_ProfileCount = 0;
			}
		}
	private:
		std::mutex m_Mutex;
		InstrumentationSession* m_CurrentSession = nullptr;
		std::ofstream m_OutputStream;
		int m_ProfileCount = 0;
	};

	class InstrumentationTimer
	{
	public:
		explicit InstrumentationTimer(const char* name);

		~InstrumentationTimer()
		{
			if (!m_Stopped)
				Stop();
		}

		void Stop()
		{
			auto endTimepoint = Clock::now();

			long long start = std::chrono::duration_cast<std::chrono::microseconds>(m_StartTimepoint.time_since_epoch()).count();
			long long end = std::chrono::duration_cast<std::chrono::microseconds>(endTimepoint.time_since_epoch()).count();

			ProfileResult result{ m_Name, start, end, std::this_thread::get_id() };
			Instrumentor::Get().WriteProfile(result);
		}
	private:
		const char* m_Name;
		using Clock = std::conditional_t<
			std::chrono::high_resolution_clock::is_steady,
			std::chrono::high_resolution_clock,
			std::chrono::steady_clock
		>;
		std::chrono::time_point<Clock> m_StartTimepoint;
		bool m_Stopped;
	};

}

	#define MCX_PROFILE_BEGIN_SESSION(name, filepath) ::mcx::debug::InstrumentationSession::Get().StartSession(name, filepath)
	#define MCX_PROFILE_END_SESSION() ::mcx::debug::InstrumentationSession::Get().EndSession()

	#define MCX_PROFILE_IF(channel, code) \
		if constexpr (channel) { code; }

	#define MCX_PROFILE_SCOPE(name, channel) \
		MCX_PROFILE_IF(channel, ::mcx::debug::InstrumentationTimer timer##__LINE__(name))

	#define MCX_PROFILE_FUNCTION(channel) \
		MCX_PROFILE_SCOPE(__FUNCTION__, channel)
#else
	#define MCX_PROFILE_BEGIN_SESSION(name, filepath)
	#define MCX_PROFILE_END_SESSION()
	#define MCX_PROFILE_SCOPE(name)
	#define MCX_PROFILE_FUNCTION()
#endif
