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

		std::error_code ec;
		auto endpoint = m_Socket.remote_endpoint(ec);
		m_Peer = ec ? "<unknown>"
					: fmt::format("{}:{}", endpoint.address().to_string(), endpoint.port());
	}

	Connection::~Connection()
	{
		Disconnect();
	}

	void Connection::EnqueueSend(const ByteBuffer& buffer)
	{
		// Add length prefix
		ByteBuffer full;
		full.Write(static_cast<int32_t>(buffer.Size()));
		full.Append(buffer);

		// Queue for send
		bool wasEmpty = m_SendQueue.empty();
		m_SendQueue.emplace_back(full.Data());

		if (wasEmpty && !m_IsSending)
			DoSend();
	}

	void Connection::Start()
	{
		ReadHeader();
	}

	void Connection::Tick()
	{
		if (!IsConnected())
			Disconnect();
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
				Logger::Network::Error("Error during disconnect: {}", ec.message());
			else
				Logger::Network::Info("Connection closed gracefully.");
		}
	}

	std::string Connection::GetRemoteAddress() const
	{
		return m_Peer;
	}

	void Connection::ReadHeader()
	{
		asio::async_read(m_Socket, m_RecvBuffer,
			asio::transfer_exactly(4),
			[self = shared_from_this()](std::error_code ec, size_t length)
			{
				if (!ec)
				{
					int32_t packetLength = self->ReadInt32FromStream();
					self->ReadBody(packetLength);
				}
				else
				{
					Logger::Network::Error("Error reading header: {}", ec.message());
					self->m_Socket.close();
				}
			});
	}

	void Connection::ReadBody(int32_t length)
	{
		asio::async_read(m_Socket, m_RecvBuffer,
			asio::transfer_exactly(length),
			[self = shared_from_this()](std::error_code ec, size_t length)
			{
				if (!ec)
				{
					ByteBuffer packetData = ExtractBuffer(self->m_RecvBuffer, length);
					PacketID packetID = packetData.Read<PacketID>();
					registry::HandlePacket(*self, packetID, packetData);
					self->ReadHeader();
				}
				else {
					// Handle error (e.g., log it, close connection, etc.)
					Logger::Network::Error("Error reading body: {}", ec.message());
					self->m_Socket.close();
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

		asio::async_write(m_Socket,
			asio::buffer(data),
			[self = shared_from_this()](std::error_code ec, size_t)
			{
				if (!ec)
				{
					self->m_SendQueue.pop_front();
					if (!self->m_SendQueue.empty())
						self->DoSend();
					else
						self->m_IsSending = false;
				}
				else
				{
					Logger::Network::Error("Error sending data: {}", ec.message());
					self->m_Socket.close();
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

	int32_t Connection::ReadInt32FromStream()
	{
		const auto* data = asio::buffer_cast<const uint8_t*>(m_RecvBuffer.data());
		if (m_RecvBuffer.size() < sizeof(int32_t))
		{
			Logger::Network::Error("Error reading int32 from stream: insufficient data");
			throw std::runtime_error("Insufficient data for int32");
		}

		int32_t value = 0;
		std::memcpy(&value, data, sizeof(int32_t));
		m_RecvBuffer.consume(sizeof(int32_t));
		return value;
	}

}
