#pragma once

#include "obsidian/core/network/IoRunner.h"

namespace mcx::net {

	class IoContextOwner
	{
	public:
		explicit IoContextOwner(size_t threads = 1)
			: m_Runner(m_Io, threads)
		{
		}

		asio::io_context& Io() { return m_Io; }

		void StopNow()
		{
			m_Runner.StopNow();
		}
	private:
		asio::io_context m_Io;
		IoRunner m_Runner;
	};

}
