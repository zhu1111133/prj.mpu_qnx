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

#ifndef MOCKMEMORYMANAGERHEAP_HPP
#define MOCKMEMORYMANAGERHEAP_HPP

#include "certificates/certstore/MemoryManagerHeap.hpp"

#include <gmock/gmock.h>

namespace svc
{
namespace crypto
{
namespace ksp
{
namespace test
{
using namespace ::testing;
using namespace svc::crypto;

class MockMemoryManagerHeap : public ksp::MemoryManagerHeap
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
} // namespace ksp
} // namespace crypto
} // namespace svc
#endif
