#include "obsidian/core/network/PacketRegistry.h"

#include "obsidian/core/Log.h"
#include "obsidian/core/network/Connection.h"

#include "obsidian/core/network/packets/PingPacket.h"

namespace mcx::net::registry {

	static std::unordered_map<PacketKey, std::shared_ptr<PacketFormatInfo>> registry;

	void RegisterSharedPacket(std::shared_ptr<PacketFormatInfo> info)
	{
		if (info->ID == PACKET_ID_NONE)
			throw std::runtime_error("Packet ID cannot be PACKET_ID_NONE");

		PacketKey key{ info->Phase, info->Side, info->ID };
		if (registry.contains(key)) {
			MCX_CORE_ERROR("Packet already registered: {} {} ID: 0x{:X}",
				ToString(info->Side), ToString(info->Phase), info->ID);

			throw std::runtime_error("Packet already registered");
		}

		registry[key] = info;
		MCX_CORE_INFO("Registered {} {} packet with ID 0x{:X}",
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

	void HandlePacket(Connection& conn, std::shared_ptr<Packet> packet, PacketID id)
	{
		PacketKey key{ conn.GetPhase(), conn.GetSide(), id };
		auto it = registry.find(key);
		if (it == registry.end())
			throw std::runtime_error("Packet not registered");

		it->second->Handler(packet, conn);
	}

	void RegisterAll()
	{
		RegisterPacket<PingPacket>(ProtocolPhase::Status, ProtocolSide::Serverbound,
			[](std::shared_ptr<PingPacket> packet, Connection& conn) {
				auto pong = std::make_shared<PongPacket>();
				pong->Timestamp = packet->Timestamp;
				conn.Send(pong);
			});

		RegisterPacket<PongPacket>(ProtocolPhase::Status, ProtocolSide::Clientbound,
			[](std::shared_ptr<PongPacket> packet, Connection& conn) {
				MCX_CORE_INFO("Received Pong with timestamp: {}", packet->Timestamp);
			});
	}

}
