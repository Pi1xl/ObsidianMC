#pragma once

#include <asio.hpp>
#include <memory>
#include "obsidian/core/network/Connection.h"

namespace mcx::client {

	class ClientNetworkManager
	{
	public:
		explicit ClientNetworkManager(asio::io_context& context);
		void Connect(const std::string& host, uint16_t port);
		void Tick();
		void Disconnect();
		bool IsConnected() const;

		template<net::PacketConcept T>
		void SendPacket(T& packet) const
		{
			m_Connection->Send(packet);
		}

		void SetPhase(net::ProtocolPhase phase) const
		{
			if (m_Connection)
				m_Connection->SetPhase(phase);
		}

	private:
		asio::io_context& m_Context;
		std::shared_ptr<net::Connection> m_Connection;
	};

}
