#pragma once

#include <cstdint>
#include <string>
#include <vector>

namespace mcx::net {

	class ByteBuffer
	{
	public:
		ByteBuffer() = default;

		// TODO: Make templates for read/write operations, with specializers

		void WriteUInt8(uint8_t value) { m_Buffer.emplace_back(value); }
		uint8_t ReadUInt8();

		void WriteUInt16(uint16_t value);
		uint16_t ReadUInt16();

		void WriteInt32(int32_t value);
		int32_t ReadInt32();

		void WriteInt64(int64_t value);
		int64_t ReadInt64();

		void WriteString(const std::string& value);
		std::string ReadString();

		void WriteByte(uint8_t value) { m_Buffer.emplace_back(value);}

		void WriteBytes(const uint8_t* data, size_t length);

		void Append(const ByteBuffer& other);

		void Clear() { m_Buffer.clear(); m_ReadPos = 0; }
		void Reset() { m_ReadPos = 0; }

		[[nodiscard]]
		const std::vector<uint8_t>& Data() const { return m_Buffer; }

		[[nodiscard]]
		size_t Size() const { return m_Buffer.size(); }
	private:
		std::vector<uint8_t> m_Buffer;
		size_t m_ReadPos = 0;

		void EnsureReadable(size_t length) const;
	};

}
