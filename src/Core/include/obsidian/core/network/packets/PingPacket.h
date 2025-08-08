#pragma once

#include "obsidian/core/network/Packet.h"

namespace mcx::net {

	struct LatencyStats
	{
		uint64_t Rtt = 0;            // Round trip
		uint64_t ClientToServer = 0; // Uplink
		uint64_t ServerToClient = 0; // Downlink
	};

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
		int64_t ServerTime = 0;

		void Serialize(ByteBuffer& buffer) const
		{
			buffer.Write(Timestamp);
			buffer.Write(ServerTime);
		}

		void Deserialize(ByteBuffer& buffer)
		{
			Timestamp = buffer.Read<int64_t>();
			ServerTime = buffer.Read<int64_t>();
		}
	};

}
