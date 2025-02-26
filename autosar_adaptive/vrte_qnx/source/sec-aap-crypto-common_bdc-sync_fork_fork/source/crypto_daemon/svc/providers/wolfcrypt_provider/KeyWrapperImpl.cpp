/// @copyright  2017-2023 DENSO CORPORATION. All rights reserved.

#include "KeyWrapperImpl.hpp"

#include "AlgIdFuncs.hpp"
#include "crypto_error_domain.h"
#include "providers/wolfcrypt_provider/Globals.hpp"
#include "providers/wolfcrypt_provider/util/Conversions.hpp"
#include "providers/wolfcrypt_provider/util/Helpers.hpp"
#include "util/AdaptiveCryptoUtils.hpp"
#include "util/BytesUtil.hpp"
#include "util/ksp/Helpers.hpp"
#include "wolfssl/wolfcrypt/aes.h"
#include "wolfssl/wolfcrypt/asn_public.h"
#include "wolfssl/wolfcrypt/rsa.h"

namespace svc
{
namespace crypto
{
namespace providers
{
namespace wolfcrypt_provider
{

KeyWrapperImpl::KeyWrapperImpl(const datastore::keywrapper::DataWrapper::Sptr& dataWrapper,
                               ksp::IKeyStorageProvider& ksp):
    KeyWrapper(),
    mKsp{ksp},
    mDataWrapper{dataWrapper}
{
    std::uint32_t keyId{mDataWrapper->Get().KeyId};
    if (keyId != 0U)
    {
        static_cast<void>(svc::crypto::util::ksp::ExtendKeyLifetime(mKsp, 0U, keyId));
    }
}

KeyWrapperImpl::~KeyWrapperImpl()
{
    static_cast<void>(mKsp.DecrementRefCountCryptoObject(mDataWrapper->Get().KeyId));
}

ara::crypto::CryptoErrc KeyWrapperImpl::SetKey(std::uint32_t keyId)
{
    const auto contentProps = mKsp.GetCryptoObjectContentProps(keyId);
    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    if (!contentProps)
    {
        LOG_ERROR << "failed to get content props:" << keyId << contentProps.Error().Message();
        return static_cast<ara::crypto::CryptoErrc>(contentProps.Error().Value());
    }
    if (contentProps->ContainerProps.TargetProvider !=
        ara::crypto::ipc::crypto_providers::WOLFCRYPT_PROVIDER)
    {
        LOG_ERROR << "key has incompatible crypto provider"
                  << contentProps->ContainerProps.TargetProvider;
        return ara::crypto::CryptoErrc::kIncompatibleObject;
    }

    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    const auto res =
        svc::crypto::util::ksp::ExtendKeyLifetime(mKsp, mDataWrapper->Get().KeyId, keyId);
    if (!res)
    {
        LOG_ERROR << "failed to extend lifetime:" << keyId << res.Error().Message();
        return static_cast<ara::crypto::CryptoErrc>(res.Error().Value());
    }

    mDataWrapper->SetKey(keyId);

    return ara::crypto::CryptoErrc::kNoError;
}

ara::crypto::CryptoErrc
KeyWrapperImpl::WrapKeyMaterial(std::uint32_t keyId, std::uint8_t* out, size_t& outSize)
{
    const auto key = mKsp.GetCryptoObjectData(keyId);
    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    if (!key)
    {
        LOG_ERROR << "invalid key id";
        return ara::crypto::CryptoErrc::kRuntimeFault;
    }

    return WrapData(*key, out, outSize);
}

// clang-format off
// RULECHECKER_comment(3, 6, check_max_parameters, "Cannot reduce the number of parameters. Inherited from autosar interface", true);
// clang-format on
ara::crypto::CryptoErrc
KeyWrapperImpl::UnwrapSeed(const ara::crypto::ReadOnlyMemRegion in,
                           const ara::crypto::CryptoAlgId algId,
                           const ara::crypto::AllowedUsageFlags allowedUsage,
                           ara::crypto::CryptoObjectUid& couid,
                           std::uint32_t& seedId,
                           std::size_t& seedSize)
{
    // Set initial size for seedSize
    seedSize = in.size();
    LOG_DEBUG << "seedSize:" << seedSize;

    std::vector<uint8_t> unwrapedSeed;
    unwrapedSeed.resize(seedSize);

    const auto err = UnwrapData(in, unwrapedSeed.data(), seedSize);
    if (err != ara::crypto::CryptoErrc::kNoError)
    {
        return err;
    }

    unwrapedSeed.resize(seedSize);

    couid = Globals::Get().NextCOUID();

    ksp::IKeyStorageProvider::CryptoMaterialContentPropertiesType contentProps{};
    contentProps.mObjectUid = couid;
    contentProps.mAlgId = algId;
    contentProps.mObjectSize = unwrapedSeed.size();
    contentProps.mContentAllowedUsage = allowedUsage;
    contentProps.mObjectType = ara::crypto::CryptoObjectType::kSecretSeed;
    contentProps.mIsSession = true;
    contentProps.mIsExportable = false;
    contentProps.ContainerProps.TargetProvider =
        ara::crypto::ipc::crypto_providers::WOLFCRYPT_PROVIDER;

    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    const auto id = mKsp.InsertCryptoObject(contentProps, unwrapedSeed.data(), unwrapedSeed.size());
    if (!id)
    {
        LOG_ERROR << "insert failed:", id.Error().Message();
        return static_cast<ara::crypto::CryptoErrc>(id.Error().Value());
    }

    seedId = *id;

    return ara::crypto::CryptoErrc::kNoError;
}

// clang-format off
// RULECHECKER_comment(2, 6, check_max_parameters, "Cannot reduce the number of parameters. Inherited from autosar interface", true);
// clang-format on
ara::crypto::CryptoErrc KeyWrapperImpl::UnwrapKey(const ara::crypto::ReadOnlyMemRegion in,
                                                  const ara::crypto::CryptoAlgId algId,
                                                  const ara::crypto::AllowedUsageFlags allowedUsage,
                                                  ara::crypto::CryptoObjectUid& couid,
                                                  std::uint32_t& keyId,
                                                  std::size_t& keySize)
{
    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    const auto objTypeFromAlg = ara::crypto::CryptoObjectTypeFromAlgId(algId);
    if (objTypeFromAlg == ara::crypto::CryptoObjectType::kUndefined)
    {
        LOG_ERROR << "cannot determine obj type from alg id" << algId;
        return ara::crypto::CryptoErrc::kUnsupported;
    }

    // Set initial size for keySize
    keySize = in.size();
    LOG_DEBUG << "keySize:" << keySize;

    std::vector<uint8_t> unwrapedKey;
    unwrapedKey.resize(keySize);

    const auto err = UnwrapData(in, unwrapedKey.data(), keySize);
    if (err != ara::crypto::CryptoErrc::kNoError)
    {
        return err;
    }

    unwrapedKey.resize(keySize);

    couid = Globals::Get().NextCOUID();

    ksp::IKeyStorageProvider::CryptoMaterialContentPropertiesType contentProps{};
    contentProps.mObjectUid = couid;
    contentProps.mAlgId = algId;
    contentProps.mObjectSize = unwrapedKey.size();
    contentProps.mContentAllowedUsage = allowedUsage;
    contentProps.mObjectType = objTypeFromAlg;
    contentProps.mIsSession = true;
    contentProps.mIsExportable = false;
    contentProps.ContainerProps.TargetProvider =
        ara::crypto::ipc::crypto_providers::WOLFCRYPT_PROVIDER;

    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    const auto id = mKsp.InsertCryptoObject(contentProps, unwrapedKey.data(), unwrapedKey.size());
    if (!id)
    {
        LOG_ERROR << "insert failed:" << id.Error().Message();
        return static_cast<ara::crypto::CryptoErrc>(id.Error().Value());
    }

    keyId = *id;

    return ara::crypto::CryptoErrc::kNoError;
}

ara::crypto::CryptoErrc KeyWrapperImpl::UnwrapData(const ara::crypto::ReadOnlyMemRegion in,
                                                   std::uint8_t* out,
                                                   size_t& outSize)
{
    if (in.size() % api::utils::AES_KEYWRAP_BLOCK_SIZE != 0U)
    {
        LOG_ERROR << "input is not aligned to block size:" << in.size();
        return ara::crypto::CryptoErrc::kInvalidInputSize;
    }

    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    const auto sharedData = mDataWrapper->Get();

    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    const auto kek = mKsp.GetCryptoObjectData(sharedData.KeyId);
    if (!kek)
    {
        LOG_ERROR << "invalid key id:" << kek.Error().Message();
        return static_cast<ara::crypto::CryptoErrc>(kek.Error().Value());
    }

    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    const auto rc = wc_AesKeyUnWrap(
        kek->data(),
        // coverity[autosar_cpp14_a4_7_1_violation] -> buffer size cannot be > word32
        static_cast<word32>(kek->size()),
        in.data(),
        // coverity[autosar_cpp14_a4_7_1_violation] -> buffer size cannot be > word32
        static_cast<word32>(in.size()),
        out,
        // coverity[autosar_cpp14_a4_7_1_violation] -> buffer size cannot be > word32
        static_cast<word32>(outSize),
        nullptr);
    if (rc < 0)
    {
        LOG_WC_ERROR("wc_AesKeyUnWrap", rc);
        return ara::crypto::CryptoErrc::kRuntimeFault;
    }

    outSize = static_cast<size_t>(rc);

    return ara::crypto::CryptoErrc::kNoError;
}

ara::crypto::CryptoErrc KeyWrapperImpl::WrapData(const ara::crypto::ReadOnlyMemRegion in,
                                                 std::uint8_t* out,
                                                 size_t& outSize)
{
    if (in.size() % api::utils::AES_KEYWRAP_BLOCK_SIZE != 0U)
    {
        LOG_ERROR << "input is not aligned to block size:" << in.size();
        return ara::crypto::CryptoErrc::kInvalidInputSize;
    }

    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    const auto sharedData = mDataWrapper->Get();

    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    const auto kek = mKsp.GetCryptoObjectData(sharedData.KeyId);
    if (!kek)
    {
        LOG_ERROR << "invalid key id:" << kek.Error().Message();
        return static_cast<ara::crypto::CryptoErrc>(kek.Error().Value());
    }

    LOG_DEBUG << "kek, in, out:" << kek->size() << in.size() << outSize;

    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    const auto rc =
        wc_AesKeyWrap(kek->data(),
                      // coverity[autosar_cpp14_a4_7_1_violation] -> buffer size cannot be > word32
                      static_cast<word32>(kek->size()),
                      in.data(),
                      // coverity[autosar_cpp14_a4_7_1_violation] -> buffer size cannot be > word32
                      static_cast<word32>(in.size()),
                      out,
                      // coverity[autosar_cpp14_a4_7_1_violation] -> buffer size cannot be > word32
                      static_cast<word32>(outSize),
                      nullptr);
    if (rc < 0)
    {
        LOG_WC_ERROR("wc_AesKeyWrap", rc);
        return ara::crypto::CryptoErrc::kRuntimeFault;
    }

    outSize = static_cast<size_t>(rc);

    return ara::crypto::CryptoErrc::kNoError;
}

} // namespace wolfcrypt_provider
} // namespace providers
} // namespace crypto
} // namespace svc
