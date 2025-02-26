/// @copyright 2021 DENSO CORPORATION. All rights reserved.

#include "ConnectionId.hpp"

#include <limits>

namespace ara
{
namespace crypto
{
namespace ipc
{
namespace udsshm
{
namespace connection_id
{
namespace
{
uint64_t counter{0UL};

} // namespace

std::uint64_t Next()
{
    const uint64_t current{counter};
    if (current == std::numeric_limits<std::uint64_t>::max())
    {
        counter = 0U;
    }
    else
    {
        ++counter;
    }
    return current;
}

void Decrement()
{
    if (counter == std::numeric_limits<std::uint64_t>::min())
    {
        return;
    }

    --counter;
}

void Set(std::uint64_t value)
{
    counter = value;
}

} // namespace connection_id
} // namespace udsshm
} // namespace ipc
} // namespace crypto
} // namespace ara
