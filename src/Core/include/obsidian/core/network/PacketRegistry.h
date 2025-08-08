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

	struct PacketEntry
	{
		PacketID ID;
		ProtocolPhase Phase;
		ProtocolSide Side;

		using HandlerFunc = std::function<void(Connection&, ByteBuffer&)>;
		HandlerFunc Handler;
	};

	void InsertIntoRegistry(PacketEntry entry);

	template<PacketConcept T>
	void RegisterPacket(ProtocolPhase phase, ProtocolSide side, std::function<void(Connection&, T&)> handler)
	{
		PacketEntry entry;
		entry.ID = T::GetID();
		entry.Phase = phase;
		entry.Side = side;

		entry.Handler = [handler = std::move(handler)](Connection& conn, ByteBuffer& buf) {
			T packet;
			packet.Deserialize(buf);
			handler(conn, packet);
		};

		InsertIntoRegistry(std::move(entry));
	}

	void HandlePacket(Connection& conn, PacketID id, ByteBuffer& buf);

	template<ProtocolSide Side>
	void RegisterPackets()
	{
		static_assert([] { return false; }(), "RegisterPackets must be specialized for each ProtocolSide");
	}

	template<>
	void RegisterPackets<ProtocolSide::Serverbound>();
	template<>
	void RegisterPackets<ProtocolSide::Clientbound>();

}
