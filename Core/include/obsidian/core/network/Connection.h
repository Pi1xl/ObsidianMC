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

	class Connection : public std::enable_shared_from_this<Connection>
	{
	public:
		explicit Connection(asio::ip::tcp::socket&& socket);
		~Connection();

		void Send(const std::shared_ptr<Packet>& packet);
		void Start();
		void Tick();

		void HandlePacket(std::shared_ptr<Packet> pkt) { registry::HandlePacket(*this, pkt); }

		ProtocolPhase GetPhase() const { return m_Phase; }
		void SetPhase(ProtocolPhase phase) { m_Phase = phase; }

		ProtocolSide GetSide() const { return m_Side; }
		void SetSide(ProtocolSide side) { m_Side = side; }

		bool IsConnected() const;
		void Disconnect();

		std::string GetRemoteAddress() const;
	private:
		void ReadHeader();
		void ReadBody(int32_t length);

		void DoSend();

		static ByteBuffer ExtractBuffer(asio::streambuf& buffer, size_t length);
		std::shared_ptr<Packet> ExtractPacket(ByteBuffer& buffer) const;

		int32_t ReadInt32FromStream();
	private:
		asio::ip::tcp::socket m_Socket;
		asio::streambuf m_RecvBuffer;
		ByteBuffer m_ReadBuffer;

		ProtocolPhase m_Phase = ProtocolPhase::Handshake;
		ProtocolSide m_Side = ProtocolSide::Clientbound;

		std::string m_PlayerName;
		util::UUID m_PlayerUUID;

		std::deque<std::vector<uint8_t>> m_SendQueue;
		bool m_IsSending = false;

		bool m_IsDisconnected = false;
	};

}
