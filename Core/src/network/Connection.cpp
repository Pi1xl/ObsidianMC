#include "obsidian/core/network/Connection.h"

#include <regex>
#include <asio/read.hpp>
#include <asio/write.hpp>
#include <utility>

#include "obsidian/core/Log.h"
#include "obsidian/core/network/PacketRegistry.h"

namespace mcx::net {

	Connection::Connection(asio::ip::tcp::socket&& socket)
		: m_Socket(std::move(socket))
	{
		m_ReadBuffer.Clear();
	}

	Connection::~Connection()
	{
		Disconnect();
	}

	void Connection::Send(std::shared_ptr<Packet> packet)
	{
		// Serialize actual packet content
		ByteBuffer content;
		packet->Serialize(*this, content);

		// Create full packet buffer (with ID)
		ByteBuffer withID;
		withID.WriteInt32(packet->GetID());
		withID.Append(content);

		// Add length prefix
		ByteBuffer full;
		full.WriteInt32(static_cast<int32_t>(withID.Size()));
		full.Append(withID);

		// Queue for send
		bool wasEmpty = m_SendQueue.empty();
		m_SendQueue.emplace_back(std::move(full.Data()));

		if (wasEmpty && !m_IsSending)
			DoSend();
	}

	void Connection::Start()
	{
		ReadHeader();
	}

	void Connection::Tick()
	{
		if (!IsConnected()) {
			Disconnect();
			return;
		}

		DoSend();
	}

	bool Connection::IsConnected() const
	{
		return m_Socket.is_open();
	}

	void Connection::Disconnect()
	{
		if (m_IsDisconnected)
			return;

		m_IsDisconnected = true;

		if (IsConnected())
		{
			asio::error_code ec;
			m_Socket.shutdown(asio::ip::tcp::socket::shutdown_both, ec);
			m_Socket.close(ec);

			if (ec)
				MCX_CORE_ERROR("[NET] Error during disconnect: {}", ec.message());
			else
				MCX_CORE_INFO("[NET] Connection closed gracefully.");
		}
	}

	std::string Connection::GetRemoteAddress() const
	{
		return m_Socket.remote_endpoint().address().to_string() + ":" +
			std::to_string(m_Socket.remote_endpoint().port());
	}

	void Connection::ReadHeader()
	{
		auto self = shared_from_this();
		asio::async_read(m_Socket, m_RecvBuffer,
			asio::transfer_exactly(4),
			[this, self](std::error_code ec, size_t length)
			{
				if (!ec)
				{
					int32_t packetLength = ReadInt32FromStream();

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
					auto [ID, Packet] = ExtractPacket(packetData);
					HandlePacket(Packet, ID);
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
		if (m_SendQueue.empty()) {
			m_IsSending = false;
			return;
		}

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

	ByteBuffer Connection::ExtractBuffer(asio::streambuf& buffer, size_t length)
	{
		ByteBuffer result;
		auto data = asio::buffer_cast<const uint8_t*>(buffer.data());

		result.WriteBytes(data, length);
		buffer.consume(length);

		return result;
	}

	DeserializedPacket Connection::ExtractPacket(ByteBuffer& buffer) const
	{
		PacketID id = buffer.ReadInt32();

		auto packet = registry::CreatePacket(m_Phase, m_Side, id);

		if (!packet)
		{
			MCX_CORE_WARN("[NET] Received unknown packet ID: 0x{:X}, phase: {}, side: {}",
				id, static_cast<int>(m_Phase), static_cast<int>(m_Side));
			return { PACKET_ID_NONE, nullptr };
		}

		packet->Deserialize(*this, buffer);
		return { id, packet };
	}

	int32_t Connection::ReadInt32FromStream()
	{
		const auto* data = asio::buffer_cast<const uint8_t*>(m_RecvBuffer.data());
		if (m_RecvBuffer.size() < sizeof(int32_t))
		{
			MCX_CORE_ERROR("[NET] Error reading int32 from stream: insufficient data");
			throw std::runtime_error("Insufficient data for int32");
		}

		int32_t value = 0;
		std::memcpy(&value, data, sizeof(int32_t));
		m_RecvBuffer.consume(sizeof(int32_t));
		return value;
	}

}
