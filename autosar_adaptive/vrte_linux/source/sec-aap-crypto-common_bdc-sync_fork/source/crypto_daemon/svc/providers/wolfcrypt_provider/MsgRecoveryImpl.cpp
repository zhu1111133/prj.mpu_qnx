#include "MsgRecoveryImpl.hpp"

#include "providers/wolfcrypt_provider/util/Helpers.hpp"
#include "util/ksp/Helpers.hpp"
#include "wolfssl/wolfcrypt/rsa.h"

namespace svc
{
namespace crypto
{
namespace providers
{
namespace wolfcrypt_provider
{
MsgRecoveryImpl::MsgRecoveryImpl(keystore::IKeyStorageProvider& ksp): MsgRecovery(), mKsp{ksp}
{
}

MsgRecoveryImpl::~MsgRecoveryImpl()
{
    static_cast<void>(mKsp.DecrementRefCountCryptoObject(mKeyId));
}

ara::crypto::CryptoErrc MsgRecoveryImpl::SetKey(std::uint32_t id)
{
    auto contentProps = mKsp.GetCryptoObjectContentProps(id);
    if (!contentProps)
    {
        CLOG_ERROR("failed to get content props for %u: %s",
                   id,
                   contentProps.Error().Message().data());
        return static_cast<ara::crypto::CryptoErrc>(contentProps.Error().Value());
    }

    if (contentProps->mProvider != ara::crypto::ipc::crypto_providers::WOLFCRYPT_PROVIDER)
    {
        // RULECHECKER_comment(2, 2, check_underlying_signedness_conversion, "False positive: same type, see PWI #39591 #43427", false);
        // RULECHECKER_comment(1, 2, check_underlying_cvalue_conversion, "False positive: same type, see PWI #39591 #43427", false);
        CLOG_ERROR("key has incompatible crypto provider %hu",
                   static_cast<uint16_t>(contentProps->mProvider));
        return ara::crypto::CryptoErrc::kIncompatibleObject;
    }

    auto res = svc::crypto::util::ksp::ExtendKeyLifetime(mKsp, mKeyId, id);
    if (!res)
    {
        CLOG_ERROR("failed to extend lifetime for %u: %s", id, res.Error().Message().data());
        return static_cast<ara::crypto::CryptoErrc>(res.Error().Value());
    }
    mKeyId = id;
    return ara::crypto::CryptoErrc::kNoError;
}

ara::crypto::CryptoErrc MsgRecoveryImpl::DecodeAndVerify(const std::uint8_t* in,
                                                         size_t inSize,
                                                         std::uint8_t* out,
                                                         size_t& outSize)
{
    auto keyData = mKsp.GetCryptoObjectData(mKeyId);
    if (!keyData)
    {
        CLOG_ERROR("failed to get key: %s", keyData.Error().Message().data());
        return static_cast<ara::crypto::CryptoErrc>(keyData.Error().Value());
    }

    // Create RsaKey Structure
    RsaKey pub;
    int rc = wc_InitRsaKey(&pub, NULL);
    if (rc < 0)
    {
        LOG_WC_ERROR("wc_InitRsaKey", rc);
        return ara::crypto::CryptoErrc::kRuntimeFault;
    }
    DeferCleanup<RsaKey*> keyCleaner(wc_FreeRsaKey, &pub);

    // from RSA KEY in DER format to RSA KEY STRUCTURE
    word32 idx = 0U;
    rc = wc_RsaPublicKeyDecode(keyData->data(), &idx, &pub, static_cast<word32>(keyData->size()));
    if (rc < 0)
    {
        LOG_WC_ERROR("wc_RsaPublicKeyDecode", rc);
        return ara::crypto::CryptoErrc::kRuntimeFault;
    }

    CLOG_INFO("outSize = %zu", outSize);
    CLOG_INFO("inSize = %zu", inSize);

    // verify signature
    rc = wc_RsaSSL_Verify(in, static_cast<word32>(inSize), out, static_cast<word32>(outSize), &pub);
    if (rc < 0)
    {
        LOG_WC_ERROR("wc_RsaSSL_Verify", rc);
        return ara::crypto::CryptoErrc::kAuthTagNotValid;
    }

    outSize = static_cast<size_t>(rc);
    return ara::crypto::CryptoErrc::kNoError;
}

} // namespace wolfcrypt_provider
} // namespace providers
} // namespace crypto
} // namespace svc
