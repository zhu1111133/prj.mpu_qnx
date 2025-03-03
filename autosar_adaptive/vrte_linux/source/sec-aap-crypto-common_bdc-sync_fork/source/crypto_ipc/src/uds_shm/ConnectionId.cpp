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
    const auto current = counter;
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

void Set(std::uint64_t value)
{
    counter = value;
}

} // namespace connection_id
} // namespace udsshm
} // namespace ipc
} // namespace crypto
} // namespace ara
