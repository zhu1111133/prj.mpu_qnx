/// @copyright 2022 DENSO CORPORATION. All rights reserved.

#include <gtest/gtest.h>

#include "AlgId.hpp"
#include "AlgIdMapping.hpp"
#include "CryptoPrimitiveIdImpl.hpp"
#include "ObjectAllocator.hpp"

namespace ara
{
namespace crypto
{
namespace cryp
{
namespace ut
{
class CryptoPrimitiveId_UT : public testing::Test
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

TEST_F(CryptoPrimitiveId_UT, Getters)
{
    const auto expectedId = KeyAlgId::kAes128;
    CryptoPrimitiveIdImpl c{expectedId};
    ASSERT_EQ(c.GetPrimitiveId(), expectedId);
    ASSERT_EQ(c.GetPrimitiveName(), AlgNameFromId(expectedId));
}

TEST_F(CryptoPrimitiveId_UT, AlgIdMappingAlgNameFromId)
{
    ASSERT_TRUE(AlgNameFromId(kAlgIdUndefined).empty())
        << "expected empty, have: " << AlgNameFromId(kAlgIdUndefined).data();

    const core::StringView expected{"AES-128"};
    ASSERT_TRUE(AlgNameFromId(KeyAlgId::kAes128) == expected)
        << "expected=" << expected << ", have=" << AlgNameFromId(kAlgIdUndefined).data();
}

TEST_F(CryptoPrimitiveId_UT, AlgIdMappingAlgIdFromName)
{
    ASSERT_EQ(AlgIdFromName("AES-128"), KeyAlgId::kAes128);
    ASSERT_EQ(AlgIdFromName("dummy alalal"), kAlgIdUndefined);
}

TEST_F(CryptoPrimitiveId_UT, OperatorNewDelete)
{
    const auto expectedId = KeyAlgId::kAes128;
    auto c = new CryptoPrimitiveIdImpl{expectedId};
    ASSERT_TRUE(c);
    delete c;
}

} // namespace ut
} // namespace cryp
} // namespace crypto
} // namespace ara
