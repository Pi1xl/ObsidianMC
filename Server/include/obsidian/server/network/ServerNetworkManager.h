#pragma once

#include <vector>
#include <memory>

#include <asio.hpp>

#include "obsidian/core/network/Connection.h"

namespace mcx::server {

	class ServerNetworkManager
	{
	public:
		ServerNetworkManager(asio::io_context& context, uint16_t port);

		void Start();
		void Tick();
		void Stop();
	private:
		void AcceptNext();
	private:
		asio::io_context& m_Context;
		asio::ip::tcp::acceptor m_Acceptor;
		std::vector<std::unique_ptr<net::Connection>> m_Connections;
	};

}
