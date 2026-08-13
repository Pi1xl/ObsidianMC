#include <thread>
#include <chrono>
#include <memory>

#include <asio.hpp>
#include <glm/glm.hpp>

#include "obsidian/core/Log.h"
#include "obsidian/core/Version.h"

#include "obsidian/client/network/ClientNetworkManager.h"
#include "obsidian/core/network/IoContextOwner.h"
#include "obsidian/core/network/packets/HandshakePacket.h"
#include "obsidian/core/network/packets/PingPacket.h"

#include "obsidian/render/Renderer.h"

namespace mcx {

	class PingScheduler
	{
	public:
		PingScheduler(asio::io_context& io, client::ClientNetworkManager& client,
			std::chrono::milliseconds interval)
			: m_Timer(io),
			  m_Client(client),
			  m_Interval(interval)
		{
		}

		void Start() { Arm(); }
		void Stop() { m_Timer.cancel(); }
	private:
		void Arm()
		{
			m_Timer.expires_after(m_Interval);
			m_Timer.async_wait([this](const asio::error_code& ec) {
				if (ec) return;
				if (!m_Client.IsConnected()) return;

				net::PingPacket pkt;
				auto now = std::chrono::time_point_cast<std::chrono::milliseconds>(
					std::chrono::steady_clock::now());
				pkt.Timestamp = now.time_since_epoch().count();
				m_Client.SendPacket(pkt);

				Arm();
			});
		}
	private:
		asio::steady_timer m_Timer;
		client::ClientNetworkManager& m_Client;
		std::chrono::milliseconds m_Interval;
	};

}

int main()
{
	using namespace mcx;

	Logger::Init();
	Logger::Client::Info("Starting Obsidian Client v{}", version::VERSION_STRING);

	constexpr std::string_view HOST = "127.0.0.1";
	constexpr uint16_t PORT = 25565;

	// Network bootstrap
	net::IoContextOwner ioContext;
	client::ClientNetworkManager client(ioContext.Io());

	client.Connect(std::string(HOST), PORT);

	// Send handshake once
	net::HandshakePacket pkt;
	pkt.ProtocolVersion = version::PROTOCOL_VERSION;
	pkt.Phase = net::ProtocolPhase::Status;
	pkt.ServerAddress = HOST;
	pkt.ServerPort = PORT;
	client.SendPacket(pkt);
	client.SetPhase(net::ProtocolPhase::Status);

	std::unique_ptr<PingScheduler> pinger;
	if constexpr (constexpr bool ENABLE_PING = true) {
		pinger = std::make_unique<PingScheduler>(
			ioContext.Io(), client, std::chrono::seconds(1));
		pinger->Start();
	}

	std::string CLIENT_TITLE = "Obsidian Client v" + std::string(version::VERSION_STRING);
	render::RenderConfig cfg{ 1280, 720, CLIENT_TITLE.c_str(), true };
	render::Renderer renderer;
	renderer.Init(cfg);

	while (!renderer.ShouldQuit())
	{
		renderer.PollEvents();
		renderer.BeginFrame();

		client.Tick();

		renderer.EndFrame();

		std::this_thread::sleep_for(std::chrono::milliseconds(1));
	}

	if (renderer.ShouldQuit())
		Logger::Client::Info("Exit: Window close request.");

	Logger::Client::Info("Client shutting down...");

	if (pinger) pinger->Stop();
	renderer.Shutdown();
	client.Disconnect();

	Logger::Client::Info("Client shutdown complete.");
	return 0;
}
