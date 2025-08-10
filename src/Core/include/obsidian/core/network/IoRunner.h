#pragma once

#include <thread>

#include <asio.hpp>

namespace mcx::net {

	class IoRunner
	{
	public:
		explicit IoRunner(asio::io_context& io, size_t threads = 1)
			: m_Io(io),
			  m_Guard(asio::make_work_guard(io))
		{
			for (size_t i = 0; i < threads; ++i)
			{
				m_Threads.emplace_back([this]() {
					m_Io.run();
				});
			}
		}

		~IoRunner()
		{
			m_Guard.reset();
			for (auto& thread : m_Threads)
			{
				if (thread.joinable())
					thread.join();
			}
		}

		void StopNow()
		{
			m_Guard.reset();
			m_Io.stop();
			for (auto& thread : m_Threads)
			{
				if (thread.joinable())
					thread.join();
			}
			m_Threads.clear();
		}
	private:
		asio::io_context& m_Io;
		asio::executor_work_guard<asio::io_context::executor_type> m_Guard;
		std::vector<std::jthread> m_Threads;
	};

}
