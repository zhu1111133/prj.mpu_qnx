#ifndef MOCKMEMORYMANAGERHEAP_HPP
#define MOCKMEMORYMANAGERHEAP_HPP

#include "ksp/MemoryManagerHeap.hpp"

#include <gmock/gmock.h>

namespace svc
{
namespace crypto
{
namespace keystore
{
namespace test
{
using namespace ::testing;
using namespace svc::crypto;

class MockMemoryManagerHeap : public keystore::MemoryManagerHeap
{
public:
    using MemoryHandleType = void*;

    MockMemoryManagerHeap() = default;
    ~MockMemoryManagerHeap() = default;

    MOCK_METHOD(MemoryHandleType, allocateMemory, (size_t requiredSize));
    MOCK_METHOD(void, freeMemory, (MemoryHandleType target));
    MOCK_METHOD(size_t, getSizeOfMemHandle, (MemoryHandleType target), (const));
};

} // namespace test
} // namespace keystore
} // namespace crypto
} // namespace svc
#endif