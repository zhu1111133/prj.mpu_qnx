#include "ksp/MemoryManagerHeap.hpp"

#include "CryptoLog.hpp"

namespace svc
{
namespace crypto
{
namespace keystore
{
MemoryManagerHeap::~MemoryManagerHeap()
{
}

auto MemoryManagerHeap::allocateMemory(size_t requiredSize) -> MemoryHandleType
{
    return MemoryHandleType{};
}

void MemoryManagerHeap::freeMemory(MemoryHandleType target)
{
}

size_t MemoryManagerHeap::getSizeOfMemHandle(MemoryHandleType target) const
{
    return 0;
}

} // namespace keystore
} // namespace crypto
} // namespace svc
