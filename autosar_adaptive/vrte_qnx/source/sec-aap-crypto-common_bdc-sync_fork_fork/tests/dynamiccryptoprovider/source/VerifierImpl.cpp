#include "VerifierImpl.hpp"
#include "util/CryptoLog.hpp"

#include "datastore/DataStore.hpp"

namespace svc
{
namespace crypto
{
namespace providers
{
namespace plugin_brnd
{
using namespace ara::crypto;

VerifierImpl::VerifierImpl(ksp::IKeyStorageProvider& ksp, CryptoAlgId algId):
    mKsp{ksp},
    mAlgId{algId}
{
}

VerifierImpl::~VerifierImpl()
{
}

CryptoErrc VerifierImpl::SetKey(std::uint32_t id)
{
    static_cast<void>(id);
    LOG_INFO << "VerifierImpl::SetKey reached.";
    return CryptoErrc::kUnsupported;
}

CryptoErrc VerifierImpl::Verify(ReadOnlyMemRegion value,
                                ReadOnlyMemRegion signature,
                                ReadOnlyMemRegion context,
                                bool& result) const noexcept
{
    static_cast<void>(value);
    static_cast<void>(signature);
    static_cast<void>(context);
    result = false;
    LOG_INFO << "VerifierImpl::Verify reached.";
    return CryptoErrc::kUnsupported;

}

CryptoErrc VerifierImpl::VerifyPrehashed(CryptoAlgId hashAlgId,
                                         ReadOnlyMemRegion hashValue,
                                         std::uint32_t signatureId,
                                         ReadOnlyMemRegion context,
                                         bool& result) const noexcept
{
    static_cast<void>(hashAlgId);
    static_cast<void>(hashValue);
    static_cast<void>(signatureId);
    static_cast<void>(context);
    result = false;
    LOG_INFO << "VerifierImpl::VerifyPrehashed reached.";
    return CryptoErrc::kUnsupported;

}

CryptoErrc VerifierImpl::VerifyPrehashed(std::uint64_t hashFuncId,
                                         std::uint32_t signatureId,
                                         ReadOnlyMemRegion context,
                                         bool& result) const noexcept
{
    static_cast<void>(hashFuncId);
    static_cast<void>(signatureId);
    static_cast<void>(context);
    result = false;
    LOG_INFO << "VerifierImpl::VerifyPrehashed reached.";
    return CryptoErrc::kUnsupported;
}

CryptoErrc VerifierImpl::VerifyPrehashed(std::uint64_t hashFuncId,
                                         ReadOnlyMemRegion signature,
                                         ReadOnlyMemRegion context,
                                         bool& result) const noexcept
{
    static_cast<void>(hashFuncId);
    static_cast<void>(signature);
    static_cast<void>(context);
    result = false;
    LOG_INFO << "VerifierImpl::VerifyPrehashed reached.";
    return CryptoErrc::kUnsupported;
}

} // namespace plugin_brnd
} // namespace providers
} // namespace crypto
} // namespace svc
