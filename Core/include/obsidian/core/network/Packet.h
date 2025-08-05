#pragma once

#include <concepts>

#include "obsidian/core/network/buffer/ByteBuffer.h"

namespace mcx::net {

	class Connection;

	using PacketID = uint16_t;
	constexpr PacketID PACKET_ID_NONE = static_cast<PacketID>(-1);

	template<PacketID ID, typename Derived>
	class Packet
	{
	public:
		static Derived Write(ByteBuffer& buffer)
		{
			Derived p;
			p.Serialize(buffer);
			return p;
		}

		void Read(ByteBuffer& buffer)
		{
			static_cast<const Derived*>(this)->Serialize(buffer);
		}

		static constexpr PacketID GetID() { return ID; }
	};

	template<typename T>
	concept PacketConcept = requires(T pkt, ByteBuffer& buf)
	{
		{ T::GetID() } -> std::same_as<PacketID>;
		{ pkt.Serialize(buf) } -> std::same_as<void>;
		{ pkt.Deserialize(buf) } -> std::same_as<void>;
	};

}
