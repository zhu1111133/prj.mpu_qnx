// @copyright 2024 DENSO CORPORATION.All rights reserved.

#include "ActualInstanceSpecifier.hpp"

#include "ara/crypto/common/crypto_error_domain.h"

namespace ara
{
namespace crypto
{

core::Result<PmrString> CreateActualInstanceSpecifier(const core::InstanceSpecifier& ispec)
{
    if (ispec == "fail")
    {
        return core::Result<PmrString>::FromError(CryptoErrc::kInvalidArgument);
    }
    PmrString v{"foo"};
    return v;
}

} // namespace crypto
} // namespace ara
