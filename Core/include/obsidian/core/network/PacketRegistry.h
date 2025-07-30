#pragma once

#include <functional>
#include <memory>

#include "obsidian/core/network/Packet.h"
#include "obsidian/core/network/protocol/Protocol.h"

namespace mcx::net {

	class Connection;

	struct PacketKey
	{
		ProtocolPhase Phase;
		ProtocolSide Side;
		PacketID ID;

		bool operator==(const PacketKey& other) const = default;
	};

	constexpr PacketID PACKET_ID_NONE = static_cast<PacketID>(-1);

}

template<>
struct std::hash<mcx::net::PacketKey>
{
	size_t operator()(const mcx::net::PacketKey& k) const noexcept
	{
		return static_cast<size_t>(k.Phase) << 24
			| static_cast<size_t>(k.Side) << 16
			| static_cast<size_t>(k.ID);
	}
};

namespace mcx::net::registry {

	struct PacketFormatInfo
	{
		PacketID LegacyID = PACKET_ID_NONE;
		PacketID ObsidianID = PACKET_ID_NONE;
		ProtocolPhase Phase;
		ProtocolSide Side;
		std::function<void(std::shared_ptr<Packet>, Connection&)> Handler;
		std::function<std::shared_ptr<Packet>()> Factory;
	};

	void RegisterSharedPacket(std::shared_ptr<PacketFormatInfo> info);
	std::shared_ptr<Packet> CreatePacket(ProtocolFormat format, ProtocolPhase phase, ProtocolSide side, PacketID id);
	void HandlePacket(Connection& conn, std::shared_ptr<Packet> packet, PacketID id);

	template<Packet_t T>
	void RegisterPacket(PacketID legacyID, PacketID obsidianID, ProtocolPhase phase, ProtocolSide side,
		std::function<void(std::shared_ptr<T>, Connection&)> handler)
	{
		auto info = std::make_shared<PacketFormatInfo>();
		info->LegacyID = legacyID;
		info->ObsidianID = obsidianID;
		info->Phase = phase;
		info->Side = side;
		info->Handler = std::move(handler);
		info->Factory = [] { return std::make_shared<T>(); };

		RegisterSharedPacket(info);
	}

	void RegisterAll();

}
