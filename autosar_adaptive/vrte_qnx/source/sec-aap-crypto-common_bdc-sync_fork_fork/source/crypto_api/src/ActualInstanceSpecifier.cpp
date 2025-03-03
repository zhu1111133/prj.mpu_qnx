// @copyright 2024 DENSO CORPORATION.All rights reserved.

#include "ActualInstanceSpecifier.hpp"

#include "CryptoGlobalMemoryPool.hpp"
#include "CryptoLog.hpp"
#include "ara/core/string.h"
#include "ara/crypto/common/crypto_error_domain.h"
#include "bosch/vrte/exm/ExecutionClientExt.hpp"

namespace ara
{
namespace crypto
{

core::Result<PmrString> CreateActualInstanceSpecifier(const core::InstanceSpecifier& ispec)
{
    // special case for the default InstanceSpecifier
    // no PROCESSIDENTIFIER added for this
    if (ispec == "default")
    {
        PmrString newIspec{GlobalMemoryPool::get().get_memory_resource()};
        newIspec = ispec.ToString();
        return newIspec;
    }

    const char* proccessIdentifier = bosch::vrte::exm::ExecutionClientExt().GetProcessIdentifier();
    if (proccessIdentifier == nullptr || strlen(proccessIdentifier) == 0U)
    {
        LOG_ERROR << "GetProcessIdentifier failed: probably PROCESSIDENTIFIER env var is empty or "
                     "not defined";
        return core::Result<PmrString>::FromError(CryptoErrc::kRuntimeFault);
    }

    PmrString newIspec{GlobalMemoryPool::get().get_memory_resource()};
    newIspec += proccessIdentifier;
    newIspec += '/';
    newIspec += ispec.ToString();

    return newIspec;
}

} // namespace crypto
} // namespace ara
