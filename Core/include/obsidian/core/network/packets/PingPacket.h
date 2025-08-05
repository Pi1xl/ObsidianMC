#pragma once

#include "obsidian/core/network/Packet.h"

namespace mcx::net {

	class PingPacket : public Packet<0x02, PingPacket>
	{
	public:
		int64_t Timestamp = 0;

		void Serialize(ByteBuffer& buffer) const
		{
			buffer.Write(Timestamp);
		}

		void Deserialize(ByteBuffer& buffer)
		{
			Timestamp = buffer.Read<int64_t>();
		}
	};

	class PongPacket : public Packet<0x03, PongPacket>
	{
	public:
		int64_t Timestamp = 0;

		void Serialize(ByteBuffer& buffer) const
		{
			buffer.Write(Timestamp);
		}

		void Deserialize(ByteBuffer& buffer)
		{
			Timestamp = buffer.Read<int64_t>();
		}
	};

}
