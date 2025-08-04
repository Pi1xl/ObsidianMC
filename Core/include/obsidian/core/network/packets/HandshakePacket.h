#pragma once

#include "obsidian/core/network/Packet.h"
#include "obsidian/core/network/protocol/Protocol.h"

namespace mcx::net {

	class HandshakePacket : public Packet
	{
	public:
		DEFINE_PACKET(HandshakePacket, 0x01);

		uint32_t ProtocolVersion = 0;
		ProtocolPhase Phase = ProtocolPhase::Status;
		std::string ServerAddress;
		uint16_t ServerPort = 25565;

		virtual void Serialize(const Connection& connection, ByteBuffer& buffer) const override
		{
			buffer.WriteInt32(ProtocolVersion);
			buffer.WriteUInt8(static_cast<uint8_t>(Phase));
			buffer.WriteString(ServerAddress);
			buffer.WriteUInt16(ServerPort);
		}

		virtual void Deserialize(const Connection& connection, ByteBuffer& buffer) override
		{
			ProtocolVersion = buffer.ReadInt32();
			Phase = static_cast<ProtocolPhase>(buffer.ReadUInt8());
			ServerAddress = buffer.ReadString();
			ServerPort = buffer.ReadUInt16();
		}

	};

}
