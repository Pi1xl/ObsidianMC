#include "obsidian/core/network/Connection.h"

#include <asio/read.hpp>
#include <asio/write.hpp>
#include <utility>

#include "obsidian/core/Log.h"

namespace mcx::net {

	Connection::Connection(asio::ip::tcp::socket&& socket)
		: m_Socket(std::move(socket))
	{
		m_ReadBuffer.Clear();
	}

	void Connection::Send(Ref<Packet> packet)
	{
		ByteBuffer buffer;
		packet->Serialize(*this, buffer);
		auto data = buffer.Data();

		m_SendQueue.emplace_back(std::move(data));

		if (!m_IsSending)
			DoSend();
	}

	void Connection::Start()
	{
		ReadHeader();
	}

	void Connection::Tick()
	{
		// TODO
	}

	void Connection::HandlePacket(Ref<Packet> pkt)
	{
		m_PacketHandlers.Handle(pkt, *this);
	}

	void Connection::WriteInt32(ByteBuffer& buffer, int32_t value)
	{
		// TODO
	}

	void Connection::WriteString(ByteBuffer& buffer, const std::string& str)
	{
		// TODO
	}

	void Connection::ReadHeader()
	{
		auto self = shared_from_this();
		asio::async_read(m_Socket, m_RecvBuffer,
			asio::transfer_exactly(1),
			[this, self](std::error_code ec, size_t length)
			{
				if (!ec)
				{
					int32_t packetLength = ReadVarIntFromStream();
					ReadBody(packetLength);
				}
				else
				{
					// Handle error (e.g., log it, close connection, etc.)
					MCX_CORE_ERROR("[NET] Error reading header: {}", ec.message());
					m_Socket.close();
				}
			});
	}

	void Connection::ReadBody(int32_t length)
	{
		auto self = shared_from_this();
		asio::async_read(m_Socket, m_RecvBuffer,
			asio::transfer_exactly(length),
			[this, self](std::error_code ec, size_t length)
			{
				if (!ec)
				{
					ByteBuffer packetData = ExtractBuffer(m_RecvBuffer, length);
					Ref<Packet> packet = DeserializePacket(packetData);
					HandlePacket(packet);
					ReadHeader();
				}
				else {
					// Handle error (e.g., log it, close connection, etc.)
					MCX_CORE_ERROR("[NET] Error reading body: {}", ec.message());
					m_Socket.close();
				}
			});
	}

	void Connection::DoSend()
	{
		m_IsSending = true;
		auto& data = m_SendQueue.front();

		auto self = shared_from_this();
		asio::async_write(m_Socket,
			asio::buffer(data),
			[this, self](std::error_code ec, size_t)
			{
				if (!ec)
				{
					m_SendQueue.pop_front();
					if (!m_SendQueue.empty())
						DoSend();
					else
						m_IsSending = false;
				}
				else
				{
					MCX_CORE_ERROR("[NET] Error sending data: {}", ec.message());
					m_Socket.close();
				}
			});
	}

	ByteBuffer Connection::ExtractBuffer(const asio::streambuf& buffer, size_t length)
	{
		// TODO
		return ByteBuffer();
	}

	Ref<Packet> Connection::ExtractPacket(ByteBuffer& buffer)
	{
		// TODO
		return nullptr;
	}

	int32_t Connection::ReadVarIntFromStream()
	{
		// TODO
		return 0;
	}

}
