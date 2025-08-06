#include "obsidian/core/network/PacketRegistry.h"

#include "obsidian/core/Log.h"
#include "obsidian/core/network/Connection.h"

#include "obsidian/core/network/packets/HandshakePacket.h"
#include "obsidian/core/network/packets/PingPacket.h"

namespace mcx::net::registry {

	static std::unordered_map<PacketKey, PacketEntry> registry;

	void InsertIntoRegistry(PacketEntry entry)
	{
		PacketKey key{ entry.Phase, entry.Side, entry.ID };
		if (auto it = registry.find(key); it != registry.end()) {
			Logger::Network::Error("Packet with ID {} already registered for phase {} and side {}",
				entry.ID, ToString(entry.Phase), ToString(entry.Side));
			return;
		}

		registry[key] = PacketEntry(entry.ID, entry.Phase, entry.Side, std::move(entry.Handler));
	}

	void HandlePacket(Connection& conn, PacketID id, ByteBuffer& buf)
	{
		PacketKey key{ conn.GetPhase(), conn.GetSide(), id };
		if (auto it = registry.find(key); it != registry.end())
			it->second.Handler(conn, buf);
		else
			Logger::Network::Error("Received unknown packet ID {} for phase {} and side {}",
				id, ToString(conn.GetPhase()), ToString(conn.GetSide()));
	}

	template<>
	void RegisterPackets<ProtocolSide::Serverbound>()
	{
		RegisterPacket<HandshakePacket>(ProtocolPhase::Handshake, ProtocolSide::Serverbound,
			[](Connection& conn, HandshakePacket& packet) {
				Logger::Network::Info("Received Handshake: Protocol Version: {}, Phase: {}, Server Address: {}, Port: {}",
					packet.ProtocolVersion, ToString(packet.Phase), packet.ServerAddress, packet.ServerPort);
				conn.SetPhase(packet.Phase);
			});

		RegisterPacket<PingPacket>(ProtocolPhase::Status, ProtocolSide::Serverbound,
			[](Connection& conn, PingPacket& packet) {
				using namespace std::chrono;
				auto now = duration_cast<milliseconds>(steady_clock::now().time_since_epoch()).count();

				PongPacket pong;
				pong.Timestamp = packet.Timestamp;
				pong.ServerTime = now;
				conn.Send(pong);
			});
	}

	template<>
	void RegisterPackets<ProtocolSide::Clientbound>()
	{
		RegisterPacket<PongPacket>(ProtocolPhase::Status, ProtocolSide::Clientbound,
			[](Connection&, PongPacket& packet) {
				using namespace std::chrono;
				auto now = duration_cast<milliseconds>(steady_clock::now().time_since_epoch()).count();

				LatencyStats stats;
				stats.Rtt = now - packet.Timestamp;
				stats.ClientToServer = packet.ServerTime - packet.Timestamp;
				stats.ServerToClient = now - packet.ServerTime;

				Logger::Network::Info("Latency: RTT: {}ms | Up: {}ms | Down: {}ms",
					stats.Rtt, stats.ClientToServer, stats.ServerToClient);
			});
	}

}
