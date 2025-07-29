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

#ifndef I_MEMORYMANAGER_HPP
#define I_MEMORYMANAGER_HPP

#include <cstddef>

namespace svc
{
namespace crypto
{
namespace certstore
{

class IMemoryManager
{
public:
    using MemoryHandleType = void*;

    virtual ~IMemoryManager() = default;

    virtual MemoryHandleType allocateMemory(size_t requiredSize) = 0;
    virtual void freeMemory(MemoryHandleType target) = 0;
    // TODO: This shall idelly be removed and instead, the capacity shall be stored in the container
    virtual size_t getSizeOfMemHandle(MemoryHandleType target) const = 0;
};

} // namespace certstore
} // namespace crypto
} // namespace svc

#endif
