#include <chrono>

#include "obsidian/core/Log.h"
#include "obsidian/core/Version.h"
#include "obsidian/client/network/ClientNetworkManager.h"

#include "obsidian/core/math/noise/NoiseUtils.h"
#include "obsidian/core/math/noise/OctaveNoise.h"
#include "obsidian/core/math/noise/PerlinNoise.h"

#include "obsidian/core/network/packets/HandshakePacket.h"
#include "obsidian/core/network/packets/PingPacket.h"

int main()
{
	using namespace mcx;

	Logger::Init();

	Logger::Client::Info("Starting Obsidian Client v{}",
		version::VERSION_STRING);

	{
		using namespace mcx::math::noise;

		const PerlinNoise perlin(1337);
		const OctaveNoise terrain(perlin, 6, 0.5, 2.0);

		SaveNoiseAsPPM(perlin, 512, 512, "perlin.ppm", 0.05);
		SaveNoiseAsPPM(terrain, 512, 512, "terrain.ppm", 0.05);
	}

	constexpr auto host = "127.0.0.1";
	constexpr uint16_t port = 25565;

	asio::io_context context;
	client::ClientNetworkManager client(context);
	client.Connect(host, 25565);

	net::HandshakePacket handshakePacket;
	handshakePacket.ProtocolVersion = version::PROTOCOL_VERSION;
	handshakePacket.Phase = net::ProtocolPhase::Status;
	handshakePacket.ServerAddress = host;
	handshakePacket.ServerPort = port;
	client.SendPacket(handshakePacket);
	client.SetPhase(net::ProtocolPhase::Status);

	while (true) {
		context.poll();
		client.Tick();
		std::this_thread::sleep_for(std::chrono::milliseconds(1000));

		net::PingPacket pingPacket;
		std::chrono::steady_clock::time_point start = std::chrono::steady_clock::now();
		pingPacket.Timestamp = std::chrono::duration_cast<std::chrono::milliseconds>(start.time_since_epoch()).count();
		client.SendPacket(pingPacket);

		if (!client.IsConnected())
			break;
	}
}
