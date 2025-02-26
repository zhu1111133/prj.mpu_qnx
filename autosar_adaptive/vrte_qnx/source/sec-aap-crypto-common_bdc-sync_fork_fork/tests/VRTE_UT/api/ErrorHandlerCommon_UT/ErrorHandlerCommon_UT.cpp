/// @copyright 2022 DENSO CORPORATION. All rights reserved.

#include <gtest/gtest.h>

#include "AlgId.hpp"
#include "ErrorHandlerCommon.hpp"

namespace ara
{
namespace crypto
{
namespace cryp
{
namespace ut
{

TEST(ErrorHandlerCommon_UT, ValidateSetKeyUsage)
{
    ErrorHandlerCommon e{KeyAlgId::kAes128};

    ASSERT_TRUE(e.ValidateSetKeyUsage(kAllowDataEncryption, kAllowDataEncryption));
    ASSERT_FALSE(e.ValidateSetKeyUsage(kAllowDataEncryption, kAllowDataDecryption));
}

} // namespace ut
} // namespace cryp
} // namespace crypto
} // namespace ara
