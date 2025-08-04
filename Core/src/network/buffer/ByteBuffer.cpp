#include "obsidian/core/network/buffer/ByteBuffer.h"

#include <stdexcept>

#include "glm/ext/quaternion_geometric.hpp"
#include "spdlog/fmt/bundled/format.h"

namespace mcx::net {

	uint8_t ByteBuffer::ReadUInt8()
	{
		EnsureReadable(1);
		return static_cast<uint8_t>(m_Buffer[m_ReadPos++]);
	}

	void ByteBuffer::WriteUInt16(uint16_t value)
	{
		for (int i = 0; i < 2; ++i)
			WriteByte(static_cast<uint8_t>(value >> (i * 8) & 0xFF));
	}

	uint16_t ByteBuffer::ReadUInt16()
	{
		EnsureReadable(2);
		int16_t value = 0;

		for (int i = 0; i < 2; ++i)
		{
			value |= static_cast<uint16_t>(m_Buffer[m_ReadPos]) << (i * 8);
			++m_ReadPos;
		}

		return value;
	}

	void ByteBuffer::WriteInt32(int32_t value)
	{
		for (int i = 0; i < 4; ++i)
			WriteByte(static_cast<uint8_t>(value >> (i * 8) & 0xFF));
	}

	int32_t ByteBuffer::ReadInt32()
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

	void ByteBuffer::WriteInt64(int64_t value)
	{
		for (int i = 0; i < 8; ++i)
			WriteByte(static_cast<uint8_t>(value >> (i * 8) & 0xFF));
	}

	int64_t ByteBuffer::ReadInt64()
	{
		EnsureReadable(8);
		int32_t value = 0;

		for (int i = 0; i < 8; ++i)
		{
			value |= static_cast<int32_t>(m_Buffer[m_ReadPos]) << (i * 8);
			++m_ReadPos;
		}

		return value;
	}

	void ByteBuffer::WriteString(const std::string& value) {
		WriteInt32(static_cast<int32_t>(value.size()));
		WriteBytes(reinterpret_cast<const uint8_t*>(value.data()), value.size());
	}

	std::string ByteBuffer::ReadString()
	{
		int32_t length = ReadInt32();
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
