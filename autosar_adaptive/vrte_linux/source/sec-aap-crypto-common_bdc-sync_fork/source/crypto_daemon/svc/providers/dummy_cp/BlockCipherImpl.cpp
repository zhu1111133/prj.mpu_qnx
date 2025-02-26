#include "BlockCipherImpl.hpp"

#include "CryptoLog.hpp"
#include "util/ksp/Helpers.hpp"

namespace svc
{
namespace crypto
{
namespace providers
{
namespace dummy_cp
{
BlockCipherImpl::BlockCipherImpl(keystore::IKeyStorageProvider& ksp): BlockCipher(), mKsp{ksp}
{
}

BlockCipherImpl::~BlockCipherImpl()
{
    static_cast<void>(mKsp.DecrementRefCountCryptoObject(mActiveKeyId));
}

ara::crypto::CryptoErrc BlockCipherImpl::SetKey(std::uint32_t keyId,
                                                ara::crypto::CryptoTransform transform)
{
    static_cast<void>(transform); // static_cast added to avoid SCA warnings (unused_parameter)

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

ara::crypto::CryptoErrc BlockCipherImpl::SetKey(const std::uint8_t* key,
                                                const std::size_t keySize,
                                                const std::uint8_t* iv,
                                                const bool direction)
{
    static_cast<void>(key);
    static_cast<void>(keySize);
    static_cast<void>(iv);
    static_cast<void>(direction);

    return ara::crypto::CryptoErrc::kNoError;
}

ara::crypto::CryptoErrc BlockCipherImpl::ProcessBlock(const std::uint8_t* in, std::uint8_t* out)
{
    static_cast<void>(in);
    static_cast<void>(out);
    return ara::crypto::CryptoErrc::kUnsupported;
}

ara::crypto::CryptoErrc BlockCipherImpl::ProcessBlocks(const std::uint8_t* in,
                                                       const std::size_t inSize,
                                                       std::uint8_t* out,
                                                       const std::size_t outSize)
{
    static_cast<void>(in);
    static_cast<void>(inSize);
    static_cast<void>(out);
    static_cast<void>(outSize);

    return ara::crypto::CryptoErrc::kUnsupported;
}

} // namespace dummy_cp
} // namespace providers
} // namespace crypto
} // namespace svc
