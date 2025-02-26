//==============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
/// @copyright (c) 2022 by Robert Bosch GmbH. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//==============================================================================

#ifndef MOCKSHAREDMEMORY_HPP_INCLUDED
#define MOCKSHAREDMEMORY_HPP_INCLUDED

#include "ara/core/string.h"
#include "bosch/vrte/saf/ipc/Ipc_SharedMemory.hpp"
#include "gmock/gmock.h"

namespace bosch
{
namespace vrte
{
namespace saf
{
namespace ipc
{

// Container type which stores the member values of an base class object
struct MockSharedMemoryInstanceData
{
    ara::core::String k_sharedMemoryPath;
};

// Pointer to the currently used container which stores the member values of the base class object
MockSharedMemoryInstanceData* s_mockSharedMemoryInstanceData_p = nullptr;

class MockSharedMemory : public SharedMemory
{
public:
    MockSharedMemory(void) : SharedMemory("somePath", 10)
    {
    }
    MOCK_METHOD0(create, bool(void));
    MOCK_METHOD0(destroy, bool(void));
    MOCK_METHOD0(connectReadWrite, bool(void));
    MOCK_METHOD1(resizeReadWrite, bool(const uint32_t f_sharedMemorySize));
    MOCK_METHOD0(getPointer, void*(void));
    MOCK_METHOD0(getPath, const char*(void));
};

static MockSharedMemory* s_mockSharedMemory_p = new MockSharedMemory;

SharedMemory::SharedMemory(const char* const f_sharedMemoryPath_p, const uint32_t f_sharedMemorySize) noexcept(false):
    k_sharedMemoryAccessRights(0644),
    k_sharedMemoryPath(f_sharedMemoryPath_p),
    sharedMemoryFileDescriptor(-1),
    sharedMemory_p(nullptr),
    sharedMemorySize(f_sharedMemorySize)
{
    if (s_mockSharedMemoryInstanceData_p != nullptr)
    {
        s_mockSharedMemoryInstanceData_p->k_sharedMemoryPath = f_sharedMemoryPath_p;
    }
}

SharedMemory::SharedMemory(SharedMemory&& f_other) noexcept(false) :
    k_sharedMemoryAccessRights(f_other.k_sharedMemoryAccessRights), k_sharedMemoryPath(f_other.k_sharedMemoryPath)
{
}

SharedMemory::~SharedMemory(void) noexcept(true)
{
}

bool SharedMemory::create(void) noexcept(true)
{
    return s_mockSharedMemory_p->create();
}

bool SharedMemory::destroy(void) noexcept(true)
{
    return s_mockSharedMemory_p->destroy();
}

bool SharedMemory::connectReadWrite(void) noexcept(true)
{
    return s_mockSharedMemory_p->connectReadWrite();
}

bool SharedMemory::resizeReadWrite(const uint32_t f_sharedMemorySize) noexcept(true)
{
    return s_mockSharedMemory_p->resizeReadWrite(f_sharedMemorySize);
}

void* SharedMemory::getPointer(void) const noexcept(true)
{
    return s_mockSharedMemory_p->getPointer();
}

const char* SharedMemory::getPath(void) const noexcept(true)
{
    return s_mockSharedMemory_p->getPath();
}

bool SharedMemory::mapReadWrite(void) noexcept(true)
{
    return s_mockSharedMemory_p->mapReadWrite();
}

}  // namespace ipc
}  // namespace saf
}  // namespace vrte
}  // namespace bosch

#endif
