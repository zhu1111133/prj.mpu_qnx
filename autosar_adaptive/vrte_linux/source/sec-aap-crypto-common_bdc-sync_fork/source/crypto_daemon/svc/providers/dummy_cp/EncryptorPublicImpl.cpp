#include "EncryptorPublicImpl.hpp"

#include "util/CryptoLog.hpp"

namespace svc
{
namespace crypto
{
namespace providers
{
namespace dummy_cp
{
EncryptorPublicImpl::EncryptorPublicImpl(keystore::IKeyStorageProvider& ksp):
    EncryptorPublic(),
    mKsp{ksp}
{
}

EncryptorPublicImpl::~EncryptorPublicImpl()
{
    static_cast<void>(mKsp.DecrementRefCountCryptoObject(mKeyId));
}

ara::crypto::CryptoErrc EncryptorPublicImpl::SetKey(std::uint32_t keyId)
{
    auto contentProps = mKsp.GetCryptoObjectContentProps(keyId);
    if (!contentProps)
    {
        CLOG_ERROR("failed to get content props for %u: %s",
                   keyId,
                   contentProps.Error().Message().data());
        return static_cast<ara::crypto::CryptoErrc>(contentProps.Error().Value());
    }

    if (contentProps->mProvider != ara::crypto::ipc::crypto_providers::DUMMY_CP)
    {
        // RULECHECKER_comment(2, 2, check_underlying_signedness_conversion, "False positive: same type, see PWI #39591 #43427", false);
        // RULECHECKER_comment(1, 2, check_underlying_cvalue_conversion, "False positive: same type, see PWI #39591 #43427", false);
        CLOG_ERROR("key has incompatible crypto provider %hu",
                   static_cast<uint16_t>(contentProps->mProvider));
        return ara::crypto::CryptoErrc::kIncompatibleObject;
    }

    return ara::crypto::CryptoErrc::kNoError;
}

ara::crypto::CryptoErrc EncryptorPublicImpl::ProcessBlock(const std::uint8_t* in,
                                                          size_t inSize,
                                                          std::uint8_t* out,
                                                          size_t& outSize)

{
    static_cast<void>(in);
    static_cast<void>(inSize);
    static_cast<void>(out);
    static_cast<void>(outSize);

    return ara::crypto::CryptoErrc::kNoError;
}

ara::crypto::CryptoErrc EncryptorPublicImpl::ProcessBlockWithoutPadding(const std::uint8_t* in,
                                                                        size_t inSize,
                                                                        std::uint8_t* out,
                                                                        size_t& outSize)
{
    static_cast<void>(in);
    static_cast<void>(inSize);
    static_cast<void>(out);
    static_cast<void>(outSize);

    return ara::crypto::CryptoErrc::kNoError;
}

ara::crypto::CryptoErrc EncryptorPublicImpl::GetKey(RsaKey* key)
{
    static_cast<void>(key);
    return ara::crypto::CryptoErrc::kNoError;
}

} // namespace dummy_cp
} // namespace providers
} // namespace crypto
} // namespace svc
