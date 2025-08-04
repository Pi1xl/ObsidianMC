#include <chrono>

#include "obsidian/core/Log.h"
#include "obsidian/core/Version.h"
#include "obsidian/client/network/ClientNetworkManager.h"

#include "obsidian/core/network/packets/HandshakePacket.h"
#include "obsidian/core/network/packets/PingPacket.h"

int main() {
	mcx::Logger::Init();

	MCX_CORE_INFO("Starting Obsidian Client {}",
		mcx::version::VERSION_STRING);

	asio::io_context context;
	mcx::client::ClientNetworkManager client(context);
	client.Connect("127.0.0.1", 25565);

	std::shared_ptr<mcx::net::HandshakePacket> handshakePacket = std::make_shared<mcx::net::HandshakePacket>();
	handshakePacket->ProtocolVersion = mcx::version::PROTOCOL_VERSION;
	handshakePacket->Phase = mcx::net::ProtocolPhase::Status;
	handshakePacket->ServerAddress = "127.0.0.1";
	handshakePacket->ServerPort = 25565;
	client.SendPacket(handshakePacket);
	client.SetPhase(mcx::net::ProtocolPhase::Status);

	while (true) {
		context.poll();
		client.Tick();
		std::this_thread::sleep_for(std::chrono::milliseconds(1000));

		std::shared_ptr<mcx::net::PingPacket> pingPacket = std::make_shared<mcx::net::PingPacket>();
		std::chrono::steady_clock::time_point start = std::chrono::steady_clock::now();
		pingPacket->Timestamp = std::chrono::duration_cast<std::chrono::milliseconds>(start.time_since_epoch()).count();
		client.SendPacket(pingPacket);

		if (!client.IsConnected())
			break;
	}
}
