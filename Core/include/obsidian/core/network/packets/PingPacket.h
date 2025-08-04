#pragma once

#include "obsidian/core/network/Packet.h"

namespace mcx::net {

	class PingPacket : public Packet
	{
	public:
		DEFINE_PACKET(PingPacket, 0x02);

		int64_t Timestamp = 0;

		virtual void Serialize(const Connection& connection, ByteBuffer& buffer) const override
		{
			buffer.WriteInt64(Timestamp);
		}

		virtual void Deserialize(const Connection& connection, ByteBuffer& buffer) override
		{
			Timestamp = buffer.ReadInt64();
		}
	};

	class PongPacket : public Packet
	{
	public:
		DEFINE_PACKET(PongPacket, 0x03);

		int64_t Timestamp = 0;

		virtual void Serialize(const Connection& connection, ByteBuffer& buffer) const override
		{
			buffer.WriteInt64(Timestamp);
		}

		virtual void Deserialize(const Connection& connection, ByteBuffer& buffer) override
		{
			Timestamp = buffer.ReadInt64();
		}
	};

}
