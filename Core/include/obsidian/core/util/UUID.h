#pragma once

#include <cstdint>

namespace mcx::util {

    class UUID
    {
    public:
        UUID(uint64_t high = 0, uint64_t low = 0)
			: m_High(high), m_Low(low) {}
    private:
        uint64_t m_High;
        uint64_t m_Low;
    };

}
