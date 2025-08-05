#include "obsidian/core/network/PacketRegistry.h"

#include "obsidian/core/Log.h"
#include "obsidian/core/network/Connection.h"

#include "obsidian/core/network/packets/HandshakePacket.h"
#include "obsidian/core/network/packets/PingPacket.h"

namespace mcx::net::registry {

	static std::unordered_map<PacketKey, std::shared_ptr<PacketFormatInfo>> registry;

	void RegisterSharedPacket(const std::shared_ptr<PacketFormatInfo>& info)
	{
		if (info->ID == PACKET_ID_NONE)
			throw std::runtime_error("Packet ID cannot be PACKET_ID_NONE");

		PacketKey key{ info->Phase, info->Side, info->ID };
		if (registry.contains(key)) {
			Logger::Network::Warn("Packet already registered: {} {} ID: 0x{:X}",
				ToString(info->Side), ToString(info->Phase), info->ID);

			throw std::runtime_error("Packet already registered");
		}

		registry[key] = info;
		Logger::Network::Info("Registered {} {} packet with ID 0x{:X}",
			ToString(info->Side), ToString(info->Phase), info->ID);
	}

	std::shared_ptr<Packet> CreatePacket(ProtocolPhase phase, ProtocolSide side, PacketID id)
	{
		PacketKey key{ phase, side, id };
		auto it = registry.find(key);
		if (it == registry.end())
			return nullptr;
		return it->second->Factory();
	}

	void HandlePacket(Connection& conn, const std::shared_ptr<Packet>& packet)
	{
		PacketKey key{ conn.GetPhase(), conn.GetSide(), packet->GetID() };
		auto it = registry.find(key);
		if (it == registry.end()) {
			Logger::Network::Warn("Unhandled packet ID: 0x{:X} for {} {}",
				packet->GetID(), ToString(conn.GetSide()), ToString(conn.GetPhase()));
		}

		it->second->Handler(packet, conn);
	}

	template<>
	void RegisterPackets<ProtocolSide::Serverbound>()
	{
		RegisterPacket<HandshakePacket>(ProtocolPhase::Handshake, ProtocolSide::Serverbound,
			[](const std::shared_ptr<HandshakePacket>& packet, Connection& conn) {
				Logger::Network::Info("Received Handshake: Protocol Version: {}, Phase: {}, Server Address: {}, Port: {}",
					packet->ProtocolVersion, ToString(packet->Phase), packet->ServerAddress, packet->ServerPort);
				conn.SetPhase(packet->Phase);
			});

		RegisterPacket<PingPacket>(ProtocolPhase::Status, ProtocolSide::Serverbound,
			[](const std::shared_ptr<PingPacket>& packet, Connection& conn) {
				auto pong = std::make_shared<PongPacket>();
				pong->Timestamp = packet->Timestamp;
				conn.Send(pong);
			});
	}

	template<>
	void RegisterPackets<ProtocolSide::Clientbound>()
	{
		RegisterPacket<PongPacket>(ProtocolPhase::Status, ProtocolSide::Clientbound,
			[](const std::shared_ptr<PongPacket>& packet, Connection&) {
				std::chrono::steady_clock::time_point now = std::chrono::steady_clock::now();
				auto nowMs = std::chrono::duration_cast<std::chrono::milliseconds>(now.time_since_epoch()).count();
				Logger::Network::Info("Received Pong: Timestamp: {}, Latency: {} ms",
					packet->Timestamp, nowMs - packet->Timestamp);
			});
	}

}
