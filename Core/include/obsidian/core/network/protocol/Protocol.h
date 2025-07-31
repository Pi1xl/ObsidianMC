#pragma once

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

	using PacketID = uint16_t;

	constexpr std::string_view ToString(ProtocolPhase phase) {
		switch (phase) {
			case ProtocolPhase::Handshake: return "handshake";
			case ProtocolPhase::Status: return "status";
			case ProtocolPhase::Login: return "login";
			case ProtocolPhase::Play: return "play";
			default: return "unknown";
		}
	}

	constexpr std::string_view ToString(ProtocolSide side) {
		switch (side) {
			case ProtocolSide::Clientbound: return "clientbound";
			case ProtocolSide::Serverbound: return "serverbound";
			default: return "unknown";
		}
	}

}
