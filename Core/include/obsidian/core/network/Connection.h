#pragma once

#include <deque>
#include <memory>

#include "asio/ip/tcp.hpp"
#include "asio/streambuf.hpp"

#include "obsidian/core/Base.h"
#include "obsidian/core/network/Packet.h"
#include "obsidian/core/network/PacketHandler.h"
#include "obsidian/core/network/buffer/ByteBuffer.h"
#include "obsidian/core/network/protocol/Protocol.h"
#include "obsidian/core/util/UUID.h"

namespace mcx::net {

	class Connection : public std::enable_shared_from_this<Connection>
	{
	public:
		Connection(asio::ip::tcp::socket&& socket);

		void Send(Ref<Packet> packet);
		void Start();
		void Tick();

		ProtocolFormat GetFormat() const { return m_Format; }
		void SetFormat(ProtocolFormat format) { m_Format = format; }

		template<Packet_t PacketType>
		void RegisterHandler(PacketHandlerFn<PacketType> handler)
		{
			m_PacketHandlers.Register<PacketType>(handler);
		}

		void HandlePacket(Ref<Packet> pkt);

		void WriteInt32(ByteBuffer& buffer, int32_t value);
		void WriteString(ByteBuffer& buffer, const std::string& str);
	private:
		void ReadHeader();
		void ReadBody(int32_t length);

		void DoSend();

		ByteBuffer ExtractBuffer(const asio::streambuf& buffer, size_t length);
		Ref<Packet> ExtractPacket(ByteBuffer& buffer);
		int32_t ReadVarIntFromStream();
	private:
		asio::ip::tcp::socket m_Socket;
		asio::streambuf m_RecvBuffer;
		ByteBuffer m_ReadBuffer;

		ProtocolFormat m_Format = ProtocolFormat::Legacy;
		ProtocolPhase m_Phase = ProtocolPhase::Handshake;
		ProtocolSide m_Side = ProtocolSide::Clientbound;

		std::string m_PlayerName;
		util::UUID m_PlayerUUID;
		PacketHandlerRegistry m_PacketHandlers;

		std::deque<std::vector<uint8_t>> m_SendQueue;
		bool m_IsSending = false;
	};

}
