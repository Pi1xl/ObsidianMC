#include "obsidian/client/network/ClientNetworkManager.h"

#include "obsidian/core/Log.h"
#include "obsidian/core/network/PacketRegistry.h"

namespace mcx::client {

	ClientNetworkManager::ClientNetworkManager(asio::io_context& context)
		: m_Context(context)
	{
		net::registry::RegisterPackets<net::ProtocolSide::Clientbound>();
	}

	void ClientNetworkManager::Connect(const std::string& host, uint16_t port)
	{
		asio::ip::tcp::resolver resolver(m_Context);
		auto endpoints = resolver.resolve(host, std::to_string(port));

		asio::ip::tcp::socket socket(m_Context);
		asio::error_code ec;
		asio::connect(socket, endpoints, ec);

		if (ec)
		{
			MCX_CORE_ERROR("[Client] Failed to connect to {}:{} - {}", host, port, ec.message());
			return;
		}

		MCX_CORE_INFO("[Client] Connected to {}:{}", host, port);

		m_Connection = std::make_shared<net::Connection>(std::move(socket));
		m_Connection->Start();
	}

	void ClientNetworkManager::Tick()
	{
		if (m_Connection && m_Connection->IsConnected())
		{
			m_Connection->Tick();
		}
		else if (m_Connection)
		{
			MCX_CORE_WARN("[Client] Connection lost.");
			m_Connection->Disconnect();
			m_Connection.reset();
		}
	}

	void ClientNetworkManager::Disconnect()
	{
		if (m_Connection)
		{
			m_Connection->Disconnect();
			m_Connection.reset();
		}
	}

	bool ClientNetworkManager::IsConnected() const
	{
		return m_Connection && m_Connection->IsConnected();
	}

	void ClientNetworkManager::SendPacket(const std::shared_ptr<net::Packet>& packet)
	{
		if (m_Connection && m_Connection->IsConnected())
			m_Connection->Send(packet);
		else
			MCX_CORE_WARN("[Client] Cannot send packet, not connected.");
	}

}
