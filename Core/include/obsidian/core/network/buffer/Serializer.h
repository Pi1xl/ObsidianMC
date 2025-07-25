#pragma once

#include "obsidian/core/network/protocol/Protocol.h"
#include "obsidian/core/network/buffer/ByteBuffer.h"

namespace mcx::net {

	template<ProtocolFormat F>
	struct Serializer;

	template<>
	struct Serializer<ProtocolFormat::Legacy>
	{
		static void WriteInt32(ByteBuffer& buffer, int32_t value)
		{
			buffer.WriteVarInt(value);
		}

		static void WriteString(ByteBuffer& buffer, std::string& str)
		{
			buffer.WriteVarString(str);
		}
	};

	template<>
	struct Serializer<ProtocolFormat::Obsidian>
	{
		static void WriteInt32(ByteBuffer& buffer, int32_t value)
		{
			buffer.WriteRawInt32(value);
		}

		static void WriteString(ByteBuffer& buffer, std::string& str)
		{
			buffer.WriteRawString(str);
		}
	};

}
