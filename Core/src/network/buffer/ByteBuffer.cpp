#include "obsidian/core/network/buffer/ByteBuffer.h"

#include <stdexcept>

namespace mcx::net {

	void ByteBuffer::WriteRawInt32(int32_t value)
	{
		for (int i = 0; i < 4; ++i)
			WriteByte(static_cast<uint8_t>(value << (i * 8) & 0xFF));
	}

	void ByteBuffer::WriteVarInt(int32_t value)
	{
		do
		{
			uint8_t temp = value & 0x7F;
			value >>= 7;
			if (value != 0) temp |= 0x80;
			WriteByte(temp);
		} while (value != 0);
	}

	void ByteBuffer::WriteRawString(const std::string& value) {
		WriteRawInt32(static_cast<int32_t>(value.size()));
		WriteBytes(reinterpret_cast<const uint8_t*>(value.data()), value.size());
	}

	void ByteBuffer::WriteVarString(const std::string& value)
	{
		WriteVarInt(static_cast<int32_t>(value.size()));
		WriteBytes(reinterpret_cast<const uint8_t*>(value.data()), value.size());
	}

	int32_t ByteBuffer::ReadRawInt32()
	{
		EnsureReadable(4);
		int32_t value = 0;

		for (int i = 0; i < 4; ++i)
		{
			value |= static_cast<int32_t>(m_Buffer[m_ReadPos]) << (i * 8);
			++m_ReadPos;
		}

		return value;
	}

	int32_t ByteBuffer::ReadVarInt()
	{
		int32_t value = 0;
		int shift = 0;
		while (true)
		{
			EnsureReadable(1);
			uint8_t byte = m_Buffer[m_ReadPos];
			++m_ReadPos;
			value |= (byte & 0x7F) << shift;
			if ((byte & 0x80) == 0)
				break;
			shift += 7;
			if (shift >= 32)
				throw std::overflow_error("VarInt overflow");
		}
		return value;
	}

	std::string ByteBuffer::ReadRawString()
	{
		int32_t length = ReadRawInt32();
		EnsureReadable(length);
		std::string value(reinterpret_cast<const char*>(&m_Buffer[m_ReadPos]), length);
		m_ReadPos += length;
		return value;
	}

	std::string ByteBuffer::ReadVarString()
	{
		int32_t length = ReadVarInt();
		EnsureReadable(length);
		std::string value(reinterpret_cast<const char*>(&m_Buffer[m_ReadPos]), length);
		m_ReadPos += length;
		return value;
	}

	void ByteBuffer::WriteBytes(const uint8_t* data, size_t length)
	{
		m_Buffer.insert(m_Buffer.end(), data, data + length);
	}

	void ByteBuffer::EnsureReadable(size_t length) const
	{
		if (m_ReadPos + length > m_Buffer.size())
			throw std::out_of_range("Attempted to read beyond the end of the buffer");
	}

}
