#ifndef DAEMON_MOCKS_MOCKMEMORYMANAGER_HPP
#define DAEMON_MOCKS_MOCKMEMORYMANAGER_HPP

#include <gmock/gmock.h>

#include "ksp/IMemoryManager.hpp"

namespace svc
{
namespace crypto
{
namespace keystore
{

using namespace ::testing;
using namespace svc::crypto;

class MockIMemoryManager : public keystore::IMemoryManager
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

} // namespace keystore
} // namespace crypto
} // namespace svc

#endif // end of DAEMON_MOCKS_MOCKMEMORYMANAGER_HPP
