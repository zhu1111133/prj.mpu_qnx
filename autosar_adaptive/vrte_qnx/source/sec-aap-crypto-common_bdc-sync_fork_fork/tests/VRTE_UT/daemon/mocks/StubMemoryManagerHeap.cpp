//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// @copyright (c) 2022 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

#include "certificates/certstore/MemoryManagerHeap.hpp"

#include "CryptoLog.hpp"

namespace svc
{
namespace crypto
{
namespace certstore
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

} // namespace certstore
} // namespace crypto
} // namespace svc
