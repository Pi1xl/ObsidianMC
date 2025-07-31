#pragma once
#include <asio.hpp>
#include <memory>
#include "obsidian/core/network/Connection.h"

namespace mcx::client {

	class ClientNetworkManager
	{
	public:
		ClientNetworkManager(asio::io_context& context);
		void Connect(const std::string& host, uint16_t port);
		void Tick();
		void Disconnect();
		bool IsConnected() const;

		void SendPacket(const std::shared_ptr<net::Packet>& packet);

	private:
		asio::io_context& m_Context;
		std::shared_ptr<net::Connection> m_Connection;
	};

}
