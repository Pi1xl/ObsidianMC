#pragma once

#include <concepts>

#include "obsidian/core/network/buffer/ByteBuffer.h"

namespace mcx::net {

	class Connection;

	using PacketID = uint16_t;
	constexpr PacketID PACKET_ID_NONE = static_cast<PacketID>(-1);

	class Packet
	{
	public:
		Packet() = delete;
		explicit Packet(PacketID id) : m_ID(id) {}
		virtual ~Packet() = default;

		virtual void Serialize(const Connection& connection, ByteBuffer& buffer) const = 0;
		virtual void Deserialize(const Connection& connection, ByteBuffer& buffer) = 0;

		PacketID GetID() const { return m_ID; }
	private:
		PacketID m_ID = PACKET_ID_NONE;
	};

#define DEFINE_PACKET(CLASS, ID_VALUE) \
	static constexpr PacketID ID = ID_VALUE; \
	CLASS() : Packet(ID_VALUE) {}

}

template<typename T>
concept Packet_t = std::derived_from<T, mcx::net::Packet> &&
	requires
{
	{ T::ID } -> std::convertible_to<mcx::net::PacketID>;
};
