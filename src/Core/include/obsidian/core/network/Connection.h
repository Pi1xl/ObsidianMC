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

		template<PacketConcept T>
		void Send(const T& packet)
		{
			ByteBuffer content;
			content.Write(static_cast<PacketID>(packet.GetID()));
			packet.Serialize(content);
			EnqueueSend(content);
		}

		// Enqueue a packet for sending, automatically prepending the length, but not the ID.
		void EnqueueSend(const ByteBuffer& packet);

		void Start();
		void Tick();

		template<PacketConcept T>
		void HandlePacket(T& pkt)
		{
			ByteBuffer content;
			pkt.Deserialize(*this, content);
			registry::HandlePacket(*this, T::GetID(), content);
		}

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
