#include "obsidian/core/network/buffer/ByteBuffer.h"

#include <stdexcept>

#include "spdlog/fmt/bundled/format.h"

namespace mcx::net {

	void ByteBuffer::WriteString(const std::string& value) {
		Write(static_cast<int32_t>(value.size()));
		WriteBytes(reinterpret_cast<const uint8_t*>(value.data()), value.size());
	}

	std::string ByteBuffer::ReadString()
	{
		int32_t length = Read<int32_t>();
		EnsureReadable(length);
		std::string value(reinterpret_cast<const char*>(&m_Buffer[m_ReadPos]), length);
		m_ReadPos += length;
		return value;
	}

	void ByteBuffer::WriteBytes(const uint8_t* data, size_t length)
	{
		m_Buffer.insert(m_Buffer.end(), data, data + length);
	}

	void ByteBuffer::Append(const ByteBuffer& other)
	{
		m_Buffer.insert(m_Buffer.end(), other.m_Buffer.begin(), other.m_Buffer.end());
	}

	void ByteBuffer::EnsureReadable(size_t length) const
	{
		if (m_ReadPos + length > m_Buffer.size())
			throw std::out_of_range("Attempted to read beyond the end of the buffer");
	}

}
