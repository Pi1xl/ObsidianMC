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

	struct PacketFormatInfo
	{
		PacketID ID = PACKET_ID_NONE;
		ProtocolPhase Phase;
		ProtocolSide Side;
		std::function<void(std::shared_ptr<Packet>, Connection&)> Handler;
		std::function<std::shared_ptr<Packet>()> Factory;
	};

	void RegisterSharedPacket(const std::shared_ptr<PacketFormatInfo>& info);
	std::shared_ptr<Packet> CreatePacket(ProtocolPhase phase, ProtocolSide side, PacketID id);
	void HandlePacket(Connection& conn, const std::shared_ptr<Packet>& packet);

	template<Packet_t T, typename Callable>
	void RegisterPacket(ProtocolPhase phase, ProtocolSide side, Callable&& handler)
	{
		auto info = std::make_shared<PacketFormatInfo>();
		info->ID = T::ID;
		info->Phase = phase;
		info->Side = side;

		// Wrap the handler to match the base signature
		info->Handler = [handler = std::forward<Callable>(handler)](const std::shared_ptr<Packet>& basePtr, Connection& conn) {
			if (auto derivedPtr = std::dynamic_pointer_cast<T>(basePtr))
				handler(derivedPtr, conn);
			else
				throw std::runtime_error("Invalid packet type in handler for ID: " + std::to_string(T::ID));
		};

		info->Factory = [] { return std::make_shared<T>(); };

		RegisterSharedPacket(info);
	}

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
