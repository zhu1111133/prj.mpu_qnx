#include <gtest/gtest.h>

#include "AlgId.hpp"
#include "AlgIdMapping.hpp"
#include "CryptoPrimitiveIdImpl.hpp"

namespace ara
{
namespace crypto
{
namespace cryp
{
namespace ut
{

TEST(CryptoPrimitiveId, Getters)
{
    const auto expectedId = KeyAlgId::kAes128;
    CryptoPrimitiveIdImpl c{expectedId};
    ASSERT_EQ(c.GetPrimitiveId(), expectedId);
    ASSERT_EQ(c.GetPrimitiveName(), AlgNameFromId(expectedId));
}

TEST(CryptoPrimitiveId, AlgIdMappingAlgNameFromId)
{
    ASSERT_TRUE(AlgNameFromId(kAlgIdUndefined).empty())
        << "expected empty, have: " << AlgNameFromId(kAlgIdUndefined).data();

    const core::StringView expected{"AES-128"};
    ASSERT_TRUE(AlgNameFromId(KeyAlgId::kAes128) == expected)
        << "expected=" << expected << ", have=" << AlgNameFromId(kAlgIdUndefined).data();
}

TEST(CryptoPrimitiveId, AlgIdMappingAlgIdFromName)
{
    ASSERT_EQ(AlgIdFromName("AES-128"), KeyAlgId::kAes128);
    ASSERT_EQ(AlgIdFromName("dummy alalal"), kAlgIdUndefined);
}

} // namespace ut
} // namespace cryp
} // namespace crypto
} // namespace ara
