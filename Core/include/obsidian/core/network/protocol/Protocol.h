#pragma once

#include <cstdint>

namespace mcx::net {

	enum class ProtocolPhase : uint8_t
	{
		Handshake,
		Status,
		Login,
		Play
	};

	enum class ProtocolSide : uint8_t
	{
		Serverbound,
		Clientbound
	};

	enum class ProtocolFormat : uint8_t
	{
		Legacy,
		Obsidian
	};

	using PacketID = uint16_t;

}
