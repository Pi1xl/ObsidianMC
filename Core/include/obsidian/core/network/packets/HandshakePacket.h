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
			buffer.Write<int32_t>(ProtocolVersion);
			buffer.WriteByte(static_cast<uint8_t>(Phase));
			buffer.WriteString(ServerAddress);
			buffer.Write<uint16_t>(ServerPort);
		}

		virtual void Deserialize(const Connection& connection, ByteBuffer& buffer) override
		{
			ProtocolVersion = buffer.Read<int32_t>();
			Phase = static_cast<ProtocolPhase>(buffer.Read<uint8_t>());
			ServerAddress = buffer.ReadString();
			ServerPort = buffer.ReadUInt16();
		}

	};

}
