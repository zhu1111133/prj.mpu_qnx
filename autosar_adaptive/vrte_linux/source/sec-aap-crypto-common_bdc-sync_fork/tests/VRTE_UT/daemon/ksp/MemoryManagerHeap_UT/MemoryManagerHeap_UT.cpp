#include <memory>
#include <thread>

#include "MockCstdlib.hpp"
#include "ara/crypto/common/crypto_error_domain.h"
#include "ksp/MemoryManagerHeap.hpp"
#include "gtest/gtest.h"

MockCstdlib* MCstdlib = nullptr;
std::vector<svc::crypto::keystore::IMemoryManager::MemoryHandleType> AddrList;

namespace svc
{
namespace crypto
{
namespace keystore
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
} // namespace keystore
} // namespace crypto
} // namespace svc
