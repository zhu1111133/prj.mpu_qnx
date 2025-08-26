/// @copyright 2022 DENSO CORPORATION. All rights reserved.

#include "QT_Utils.hpp"
#include "ara/crypto/common/entry_point.h"
#include "ara/crypto/cryp/crypto_provider.h"
#include "util/AdaptiveCryptoUtils.hpp"
#include "util/BytesUtil.hpp"
#include "gtest/gtest.h"

// C1
const std::uint64_t kC1 = 0x01;

// C2
const std::uint64_t kC2 = 0x02;

// C3
const std::string kMessage = "Crypto";

// C4
const ara::crypto::CryptoErrc kError = ara::crypto::CryptoErrc::kUsageViolation;

namespace ara
{
namespace crypto
{
namespace qt
{

TEST(CryptoObjectUid, QT_1)
{
    // Test Step 1
    ara::crypto::Uuid uid;
    uid.mQwordLs = kC1;
    uid.mQwordMs = kC1;

    // Test Step 2
    ara::crypto::CryptoObjectUid cryptoObject;

    // Test Step 3
    ASSERT_TRUE(cryptoObject.IsNil());

    // Test Step 4
    ASSERT_TRUE(cryptoObject.SourceIsNil());

    // Test Step 5
    cryptoObject.mVersionStamp = kC1;
    cryptoObject.mGeneratorUid = uid;

    // Test Step 6
    ASSERT_FALSE(cryptoObject.IsNil());

    // Test Step 7
    ASSERT_FALSE(cryptoObject.SourceIsNil());

    // Test Step 8
    ara::crypto::Uuid anotherUid;
    anotherUid.mQwordLs = kC2;
    anotherUid.mQwordMs = kC2;

    // Test Step 9
    ara::crypto::CryptoObjectUid anotherCryptoObject;
    anotherCryptoObject.mVersionStamp = kC2;
    anotherCryptoObject.mGeneratorUid = anotherUid;

    // Test Step 10
    ASSERT_FALSE(cryptoObject.HasSameSourceAs(anotherCryptoObject));

    // Test Step 11
    ara::crypto::CryptoObjectUid sameSourceCryptoObject;
    sameSourceCryptoObject.mVersionStamp = kC2;
    sameSourceCryptoObject.mGeneratorUid = uid;

    // Test Step 12
    ASSERT_TRUE(cryptoObject.HasSameSourceAs(sameSourceCryptoObject));

    // Test Step 13
    ASSERT_TRUE(cryptoObject.HasEarlierVersionThan(sameSourceCryptoObject));

    // Test Step 14
    ASSERT_FALSE(cryptoObject.HasLaterVersionThan(sameSourceCryptoObject));

    // Test Step 15
    ASSERT_FALSE(cryptoObject == sameSourceCryptoObject);
    // Test Step 16
    ASSERT_TRUE(cryptoObject < sameSourceCryptoObject);
    // Test Step 17
    ASSERT_FALSE(cryptoObject > sameSourceCryptoObject);
    // Test Step 18
    ASSERT_TRUE(cryptoObject != sameSourceCryptoObject);
    // Test Step 19
    ASSERT_TRUE(cryptoObject <= sameSourceCryptoObject);
    // Test Step 20
    ASSERT_FALSE(cryptoObject >= sameSourceCryptoObject);

    // Test Step 21
    ara::crypto::CryptoErrorDomain obj;
    auto msg = obj.Name();
    ASSERT_EQ(msg, kMessage);

    // Test Step 22
    EXPECT_THROW(obj.ThrowAsException(kError), CryptoException);

    // Test Step 23
    CryptoException exp{kError};
    ASSERT_EQ(exp.Error(), kError);
}
} // namespace qt
} // namespace crypto
} // namespace ara
