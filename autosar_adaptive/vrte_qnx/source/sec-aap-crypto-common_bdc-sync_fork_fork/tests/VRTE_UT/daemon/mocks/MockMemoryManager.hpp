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

#ifndef DAEMON_MOCKS_MOCKMEMORYMANAGER_HPP
#define DAEMON_MOCKS_MOCKMEMORYMANAGER_HPP

#include <gmock/gmock.h>

#include "certificates/certstore/IMemoryManager.hpp"

namespace svc
{
namespace crypto
{
namespace certstore
{

using namespace ::testing;
using namespace svc::crypto;

class MockIMemoryManager : public IMemoryManager
{
public:
    using MemoryHandleType = void*;

    uint8_t* var{nullptr};

    MockIMemoryManager()
    {
        var = new uint8_t();
        // set default return values
        ON_CALL(*this, allocateMemory).WillByDefault(Return(var));
        ON_CALL(*this, freeMemory).WillByDefault(Return());
        ON_CALL(*this, getSizeOfMemHandle).WillByDefault(Return(12));
    }

    ~MockIMemoryManager()
    {
        delete var;
    }

    MOCK_METHOD(MemoryHandleType, allocateMemory, (size_t requiredSize));
    MOCK_METHOD(void, freeMemory, (MemoryHandleType target));
    MOCK_METHOD(size_t, getSizeOfMemHandle, (MemoryHandleType target), (const));
};

} // namespace certstore
} // namespace crypto
} // namespace svc

#endif // end of DAEMON_MOCKS_MOCKMEMORYMANAGER_HPP
