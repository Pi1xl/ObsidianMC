#pragma once

#include <functional>
#include "obsidian/core/Base.h"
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
		return static_cast<size_t>(k.Phase) << 16 ^
			static_cast<size_t>(k.Side) << 8 ^
			static_cast<size_t>(k.ID);
	}
};

namespace mcx::net {

	class PacketRegistry
	{
	public:
		using PacketFactory = std::function<Ref<Packet>()>;

		template<Packet_t T>
		void Register(ProtocolPhase phase, ProtocolSide side, PacketID id)
		{
			PacketKey key{ phase, side, id };
			if (m_Registry.contains(key))
				throw std::runtime_error("Packet with the same key already exists in the registry");

			m_Registry[key] = [] {
				return MakeScope<T>();
			};
		}

		Ref<Packet> Create(ProtocolPhase phase, ProtocolSide side, PacketID id) const;

		bool IsRegistered(ProtocolPhase phase, ProtocolSide side, PacketID id) const;
	private:
		std::unordered_map<PacketKey, PacketFactory> m_Registry;
	};

}
