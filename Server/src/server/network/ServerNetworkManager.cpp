#include "obsidian/server/network/ServerNetworkManager.h"

#include "obsidian/core/Log.h"
#include "obsidian/core/network/PacketRegistry.h"

namespace mcx::server {

	ServerNetworkManager::ServerNetworkManager(asio::io_context &context, uint16_t port)
		: m_Context(context),
		m_Acceptor(context, asio::ip::tcp::endpoint(asio::ip::tcp::v4(), port))
	{
	}

	void ServerNetworkManager::Start()
	{
		net::registry::RegisterPackets<net::ProtocolSide::Serverbound>();
		AcceptNext();

		MCX_CORE_INFO("[Server] Network manager started, listening on port {0}", m_Acceptor.local_endpoint().port());
	}

	void ServerNetworkManager::AcceptNext()
	{
		m_Acceptor.async_accept([this](std::error_code ec, asio::ip::tcp::socket socket)
		{
			if (ec)
			{
				MCX_CORE_ERROR("[Server] Accept error: {}", ec.message());
			}
			else
			{
				auto conn = std::make_shared<net::Connection>(std::move(socket));
				conn->Start();
				conn->SetSide(net::ProtocolSide::Serverbound);
				m_Connections.emplace_back(std::move(conn));

				MCX_CORE_INFO("[Server] New connection accepted: {0}", m_Connections.back()->GetRemoteAddress());
			}
			AcceptNext();
		});
	}

	void ServerNetworkManager::Tick()
	{
		for (auto it = m_Connections.begin(); it != m_Connections.end(); )
		{
			auto& conn = *it;
			if (!conn->IsConnected())
			{
				conn->Disconnect();
				it = m_Connections.erase(it);

				MCX_CORE_INFO("[Server] Connection closed: {0}", conn->GetRemoteAddress());
			}
			else
			{
				conn->Tick();
				++it;
			}
		}
	}

	void ServerNetworkManager::Stop()
	{
		for (auto& conn : m_Connections)
			conn->Disconnect();

		m_Connections.clear();
		m_Acceptor.close();

		MCX_CORE_INFO("[Server] Network manager stopped");
	}

}
