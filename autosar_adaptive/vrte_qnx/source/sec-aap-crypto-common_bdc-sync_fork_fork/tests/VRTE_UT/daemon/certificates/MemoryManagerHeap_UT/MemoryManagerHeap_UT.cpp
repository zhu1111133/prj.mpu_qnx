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

#include <memory>
#include <thread>

#include "MockCstdlib.hpp"
#include "ara/crypto/common/crypto_error_domain.h"
#include "certificates/certstore/MemoryManagerHeap.hpp"
#include "gtest/gtest.h"

MockCstdlib* MCstdlib = nullptr;
std::vector<svc::crypto::certstore::IMemoryManager::MemoryHandleType> AddrList;

namespace svc
{
namespace crypto
{
namespace certstore
{
namespace test
{
TEST(ksp, MemoryManagerHeapBasic)
{
    MemoryManagerHeap mem;
    MCstdlib = new MockCstdlib;

    // basic test: allocation and free
    IMemoryManager::MemoryHandleType elem1 = mem.allocateMemory(10);
    AddrList.push_back(elem1);
    ASSERT_NE(elem1, nullptr) << "basic test - allocation failed with NULL";
    ASSERT_EQ(mem.getSizeOfMemHandle(elem1), 10) << "basic test - allocation failed";
    EXPECT_CALL(*MCstdlib, Free(elem1));
    mem.freeMemory(elem1);
    ASSERT_EQ(mem.getSizeOfMemHandle(elem1), 0) << "basic test - free failed";

    // readwrite: check if allocated memory can be written and read back
    char* elemRW = static_cast<char*>(mem.allocateMemory(1));
    elemRW[0] = 'R';
    ASSERT_EQ(elemRW[0], 'R') << "readwrite - allocated memory cant be written or read";
    mem.freeMemory(elemRW);

    // negative test - invalid handle
    void* invalidHandle = new uint8_t();
    mem.freeMemory(invalidHandle);
    ASSERT_EQ(mem.getSizeOfMemHandle(invalidHandle), 0)
        << "negative test - get size of invalid address";

    // destructor test
    auto elemDestr = mem.allocateMemory(1);
    AddrList.push_back(elemDestr);
    EXPECT_CALL(*MCstdlib, Free(elemDestr));
    mem.~MemoryManagerHeap();

    delete MCstdlib;
}

} // namespace test
} // namespace certstore
} // namespace crypto
} // namespace svc
