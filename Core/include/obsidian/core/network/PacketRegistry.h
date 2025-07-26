#pragma once

#include <functional>
#include "obsidian/core/network/Packet.h"
#include "obsidian/core/network/protocol/Protocol.h"

namespace mcx::net {

	struct PacketKey
	{
		ProtocolPhase Phase;
		ProtocolSide Side;
		PacketID ID;

		bool operator==(const PacketKey& other) const = default;
	};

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

	using PacketFactory = std::function<std::shared_ptr<Packet>()>;

	inline std::unordered_map<PacketKey, PacketFactory> packetRegistry;

	// Only for internal use, do not call directly.
	void RegisterPacket(ProtocolPhase phase, ProtocolSide side, PacketID id, PacketFactory factory);

	template<Packet_t T>
	static void Register(ProtocolPhase phase, ProtocolSide side, PacketID id)
	{
		RegisterPacket(phase, side, id, [] { return std::make_shared<T>(); });
	}

	std::shared_ptr<Packet> Create(ProtocolPhase phase, ProtocolSide side, PacketID id);
	bool IsRegistered(ProtocolPhase phase, ProtocolSide side, PacketID id);
	void RegisterAll();

}
