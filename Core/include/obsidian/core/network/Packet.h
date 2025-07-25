#pragma once

#include <concepts>

#include "obsidian/core/network/buffer/ByteBuffer.h"

namespace mcx::net {

	class Connection;

	using PacketID = uint16_t;

	class Packet
	{
	public:
		virtual ~Packet() = default;

		virtual void Serialize(const Connection& connection, ByteBuffer& buffer) const = 0;
		virtual void Deserialize(const Connection& connection, ByteBuffer& buffer) = 0;
	};

}

template<typename T>
concept Packet_t = std::derived_from<T, mcx::net::Packet>;
