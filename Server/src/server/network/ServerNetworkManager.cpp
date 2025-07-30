#include "obsidian/server/network/ServerNetworkManager.h"

#include "obsidian/core/network/PacketRegistry.h"

namespace mcx::server {

	ServerNetworkManager::ServerNetworkManager(asio::io_context &context, uint16_t port)
		: m_Context(context),
		m_Acceptor(context, asio::ip::tcp::endpoint(asio::ip::tcp::v4(), port))
	{
	}

	void ServerNetworkManager::Start()
	{
		net::registry::RegisterAll();
		AcceptNext();
	}

	void ServerNetworkManager::AcceptNext()
	{
		m_Acceptor.async_accept([this](std::error_code ec, asio::ip::tcp::socket socket)
		{
			if (!ec) {
				auto conn = std::make_unique<net::Connection>(std::move(socket));
				conn->SetFormat(net::ProtocolFormat::Legacy); // Temporary default
				conn->Start();
				m_Connections.emplace_back(std::move(conn));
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
			}
			else
			{
				conn->Tick();
				++it;
			}
		}
	}

}
