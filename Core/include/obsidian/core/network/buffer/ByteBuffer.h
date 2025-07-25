#pragma once

#include <cstdint>
#include <string>
#include <vector>

namespace mcx::net {

	class ByteBuffer
	{
	public:
		// TODO: Make templates for read/write operations, with specializers

		void WriteRawInt32(int32_t value);
		void WriteVarInt(int32_t value);
		void WriteRawString(const std::string& value);
		void WriteVarString(const std::string& value);

		int32_t ReadRawInt32();
		int32_t ReadVarInt();
		std::string ReadRawString();
		std::string ReadVarString();

		void WriteByte(uint8_t value) { m_Buffer.emplace_back(value);}

		void WriteBytes(const uint8_t* data, size_t length);

		[[nodiscard]]
		const std::vector<uint8_t>& Data() const { return m_Buffer; }

		void Clear() { m_Buffer.clear(); m_ReadPos = 0; }
		void Reset() { m_ReadPos = 0; }
	private:
		std::vector<uint8_t> m_Buffer;
		size_t m_ReadPos = 0;

		void EnsureReadable(size_t length) const;
	};

}
