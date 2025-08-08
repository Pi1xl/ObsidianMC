#pragma once

#include <cstdint>
#include <string>
#include <vector>
#include <concepts>

namespace mcx::net {

	class ByteBuffer
	{
	public:
		ByteBuffer() = default;

		template<std::integral T>
		void Write(T value)
		{
			for (size_t i = 0; i < sizeof(T); ++i)
				WriteByte(static_cast<uint8_t>(value >> (i * 8) & 0xFF));
		}

		template<std::integral T>
		[[nodiscard]] T Read()
		{
			EnsureReadable(sizeof(T));
			T value = 0;

			for (int i = 0; i < sizeof(T); ++i)
			{
				value |= static_cast<T>(m_Buffer[m_ReadPos]) << (i * 8);
				++m_ReadPos;
			}

			return value;
		}

		void WriteString(const std::string& value);
		std::string ReadString();

		void WriteByte(uint8_t value) { m_Buffer.emplace_back(value);}

		void WriteBytes(const uint8_t* data, size_t length);

		void Append(const ByteBuffer& other);

		void Clear() { m_Buffer.clear(); m_ReadPos = 0; }
		void Reset() { m_ReadPos = 0; }

		[[nodiscard]] const std::vector<uint8_t>& Data() const { return m_Buffer; }

		[[nodiscard]] size_t Size() const { return m_Buffer.size(); }
	private:
		std::vector<uint8_t> m_Buffer;
		size_t m_ReadPos = 0;

		void EnsureReadable(size_t length) const;
	};

}
