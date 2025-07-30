#pragma once

#include <deque>
#include <memory>

#include "asio/ip/tcp.hpp"
#include "asio/streambuf.hpp"

#include "obsidian/core/network/Packet.h"
#include "obsidian/core/network/PacketRegistry.h"
#include "obsidian/core/network/buffer/ByteBuffer.h"
#include "obsidian/core/network/protocol/Protocol.h"
#include "obsidian/core/util/UUID.h"

namespace mcx::net {

	struct DeserializedPacket
	{
		PacketID ID;
		std::shared_ptr<Packet> Packet;
	};

	class Connection : public std::enable_shared_from_this<Connection>
	{
	public:
		Connection(asio::ip::tcp::socket&& socket);

		void Send(std::shared_ptr<Packet> packet);
		void Start();
		void Tick();

		ProtocolFormat GetFormat() const { return m_Format; }
		void SetFormat(ProtocolFormat format) { m_Format = format; }

		void HandlePacket(std::shared_ptr<Packet> pkt, PacketID id) { registry::HandlePacket(*this, pkt, id); }

		void WriteInt32(ByteBuffer& buffer, int32_t value) const;
		void WriteString(ByteBuffer& buffer, const std::string& str) const;

		ProtocolPhase GetPhase() const { return m_Phase; }
		ProtocolSide GetSide() const { return m_Side; }

		bool IsConnected() const;
		void Disconnect();
	private:
		void ReadHeader();
		void ReadBody(int32_t length);

		template<typename CompletionCondition>
		void ReadHeaderWith(CompletionCondition condition);

		void DoSend();

		static ByteBuffer ExtractBuffer(asio::streambuf& buffer, size_t length);
		DeserializedPacket ExtractPacket(ByteBuffer& buffer) const;

		int32_t ReadVarIntFromStream();
		int32_t ReadInt32FromStream();
	private:
		asio::ip::tcp::socket m_Socket;
		asio::streambuf m_RecvBuffer;
		ByteBuffer m_ReadBuffer;

		ProtocolFormat m_Format = ProtocolFormat::Legacy;
		ProtocolPhase m_Phase = ProtocolPhase::Handshake;
		ProtocolSide m_Side = ProtocolSide::Clientbound;

		std::string m_PlayerName;
		util::UUID m_PlayerUUID;

		std::deque<std::vector<uint8_t>> m_SendQueue;
		bool m_IsSending = false;

		bool m_IsDisconnected = false;
	};

}
