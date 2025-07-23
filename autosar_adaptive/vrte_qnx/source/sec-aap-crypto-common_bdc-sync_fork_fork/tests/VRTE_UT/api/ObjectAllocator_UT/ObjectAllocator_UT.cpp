/// @copyright 2024 DENSO CORPORATION. All rights reserved.

#include <gtest/gtest.h>

#include "ObjectAllocator.hpp"
#include "ObjectLimits.hpp"
#include "SlotAllocator.hpp"

namespace ara
{
namespace crypto
{
namespace ut
{
class ObjectAllocator_UT : public testing::Test
{
protected:
    void* mMem{nullptr};

    void SetUp() override
    {
        mMem = malloc(GetObjectAllocator().GetNeededSize());
        GetObjectAllocator().Init(mMem, GetObjectAllocator().GetNeededSize());
    }

    void TearDown() override
    {
        free(mMem);
    }
};

TEST_F(ObjectAllocator_UT, InitFails)
{
    ASSERT_FALSE(GetObjectAllocator().Init(nullptr, 0));

    int i = 42;
    ASSERT_FALSE(GetObjectAllocator().Init(&i, 0));
}

TEST_F(ObjectAllocator_UT, GetNeededSize)
{
    ASSERT_NE(GetObjectAllocator().GetNeededSize(), 0);
}

TEST_F(ObjectAllocator_UT, AllocFreeCryptoProvider)
{
    auto* ptr = GetObjectAllocator().AllocCryptoProvider(1);
    ASSERT_TRUE(ptr != nullptr);
    GetObjectAllocator().FreeCryptoProvider(ptr);
}

TEST_F(ObjectAllocator_UT, AllocFreeCryptoContext)
{
    auto* ptr = GetObjectAllocator().AllocCryptoContext(1);
    ASSERT_TRUE(ptr != nullptr);
    GetObjectAllocator().FreeCryptoContext(ptr);
}

TEST_F(ObjectAllocator_UT, AllocFreeCryptoPrimitiveId)
{
    auto* ptr = GetObjectAllocator().AllocCryptoPrimitiveId(1);
    ASSERT_TRUE(ptr != nullptr);
    GetObjectAllocator().FreeCryptoPrimitiveId(ptr);
}

TEST_F(ObjectAllocator_UT, AllocFreeCryptoService)
{
    auto* ptr = GetObjectAllocator().AllocCryptoService(1);
    ASSERT_TRUE(ptr != nullptr);
    GetObjectAllocator().FreeCryptoService(ptr);
}

TEST_F(ObjectAllocator_UT, AllocFreeCryptoObject)
{
    auto* ptr = GetObjectAllocator().AllocCryptoObject(1);
    ASSERT_TRUE(ptr != nullptr);
    GetObjectAllocator().FreeCryptoObject(ptr);
}

TEST_F(ObjectAllocator_UT, AllocFreeConnectionClient)
{
    auto* ptr = GetObjectAllocator().AllocConnectionClient(1);
    ASSERT_TRUE(ptr != nullptr);
    GetObjectAllocator().FreeConnectionClient(ptr);
}

TEST_F(ObjectAllocator_UT, AllocFreeIOInterface)
{
    auto* ptr = GetObjectAllocator().AllocIOInterface(1);
    ASSERT_TRUE(ptr != nullptr);
    GetObjectAllocator().FreeIOInterface(ptr);
}

TEST_F(ObjectAllocator_UT, AllocFreeVolatileTrustedContainer)
{
    auto* ptr = GetObjectAllocator().AllocVolatileTrustedContainer(1);
    ASSERT_TRUE(ptr != nullptr);
    GetObjectAllocator().FreeVolatileTrustedContainer(ptr);
}

TEST_F(ObjectAllocator_UT, AllocFreeKeyStorageProvider)
{
    auto* ptr = GetObjectAllocator().AllocKeyStorageProvider(1);
    ASSERT_TRUE(ptr != nullptr);
    GetObjectAllocator().FreeKeyStorageProvider(ptr);
}

TEST_F(ObjectAllocator_UT, AllocFreeCryptoX509Impl)
{
    auto* ptr = GetObjectAllocator().AllocCryptoX509Impl(1);
    ASSERT_TRUE(ptr != nullptr);
    GetObjectAllocator().FreeCryptoX509Impl(ptr);
}

TEST_F(ObjectAllocator_UT, AllocFreeKeySlot)
{
    auto* ptr = GetObjectAllocator().AllocKeySlot(1);
    ASSERT_TRUE(ptr != nullptr);
    GetObjectAllocator().FreeKeySlot(ptr);
}

TEST_F(ObjectAllocator_UT, AllocCountTooBig)
{
    auto* ptr = GetObjectAllocator().AllocCryptoProvider(999999);
    ASSERT_TRUE(ptr == nullptr);
}

TEST_F(ObjectAllocator_UT, AllocNoFreeSlot)
{
    std::array<void*, kCryptoObjectsCount> ptrs{};
    for (size_t i = 0; i < kCryptoProvidersCount; i++)
    {
        ptrs[i] = GetObjectAllocator().AllocCryptoProvider(1);
        ASSERT_TRUE(ptrs[i] != nullptr);
    }
    ASSERT_TRUE(GetObjectAllocator().AllocCryptoProvider(1) == nullptr);
    for (auto* ptr: ptrs)
    {
        GetObjectAllocator().FreeCryptoProvider(ptr);
    }
}

TEST_F(ObjectAllocator_UT, FreeUnknownPtr)
{
    int i = 42;
    GetObjectAllocator().FreeCryptoProvider(&i);
}

TEST_F(ObjectAllocator_UT, SlotAllocatorInitFails)
{
    SlotAllocator<8, 8> sa;

    ASSERT_FALSE(sa.Init(nullptr, 0));

    int i = 0;
    ASSERT_FALSE(sa.Init(&i, 0));
}

} // namespace ut
} // namespace crypto
} // namespace ara
