/// @copyright  2017-2023 DENSO CORPORATION. All rights reserved.

#include "CryptoProviderImpl.hpp"

#include <cstring>
#include <memory>

#include "BytesUtil.hpp"
#include "SafeMemFunctions.hpp"
#include "ara/crypto/common/crypto_error_domain.h"
#include "datastore/DataStore.hpp"
#include "providers/wolfcrypt_provider/Globals.hpp"
#include "providers/wolfcrypt_provider/KeyDerivFuncImpl.hpp"
#include "providers/wolfcrypt_provider/KeyWrapperImpl.hpp"
#include "providers/wolfcrypt_provider/MacImpl.hpp"
#include "providers/wolfcrypt_provider/PublicKeyExporter.hpp"
#include "providers/wolfcrypt_provider/SHEImpl.hpp"
#include "providers/wolfcrypt_provider/SignatureExporter.hpp"
#include "providers/wolfcrypt_provider/StreamCipherImpl.hpp"
#include "providers/wolfcrypt_provider/util/Helpers.hpp"
#include "util/AdaptiveCryptoUtils.hpp"
#include "util/ksp/CryptoObjectCleanup.hpp"
#include "util/ksp/Helpers.hpp"

#include "wolfssl/wolfcrypt/aes.h"
#include "wolfssl/wolfcrypt/asn_public.h"
#include "wolfssl/wolfcrypt/curve25519.h"
#include "wolfssl/wolfcrypt/ecc.h"
#include "wolfssl/wolfcrypt/ed25519.h"
#include "wolfssl/wolfcrypt/random.h"
#include "wolfssl/wolfcrypt/rsa.h"

namespace svc
{
namespace crypto
{
namespace providers
{
namespace wolfcrypt_provider
{
CryptoProviderImpl::CryptoProviderImpl(ksp::IKeyStorageProvider& ksp):
    CryptoProvider(),
    mRng{ara::crypto::CtxAlgId::RNG_GLOBAL},
    mKsp{ksp}
{
}

// clang-format off
// RULECHECKER_comment(2, 7, check_max_parameters, "Cannot reduce the number of parameters. Inherited from autosar interface", true);
// clang-format on
ara::crypto::CryptoErrc CryptoProviderImpl::GenerateSymmetricKey(
    const size_t keySize,
    const ara::crypto::CryptoAlgId algId,
    const ara::crypto::AllowedUsageFlags allowedUsageFlags,
    const bool isSession,
    const bool isExportable,
    ara::crypto::cryp::CryptoObject::COIdentifier& coid) noexcept
{
    if ((algId != ara::crypto::KeyAlgId::kAes128) && (algId != ara::crypto::KeyAlgId::kAes192) &&
        (algId != ara::crypto::KeyAlgId::kAes256))
    {
        return ara::crypto::CryptoErrc::kUnsupported;
    }

    return aesGenerateSymmetricKey(keySize,
                                   algId,
                                   allowedUsageFlags,
                                   isSession,
                                   isExportable,
                                   coid);
}
// clang-format off
// RULECHECKER_comment(2, 7, check_max_parameters, "The method has similar signature as CryptoProvider::GenerateSymmetricKey, cannot reduce the number any further", true)
// clang-format on
ara::crypto::CryptoErrc CryptoProviderImpl::aesGenerateSymmetricKey(
    size_t keySize,
    ara::crypto::CryptoAlgId algId,
    ara::crypto::AllowedUsageFlags allowedUsageFlags,
    bool isSession,
    bool isExportable,
    ara::crypto::cryp::CryptoObject::COIdentifier& coid) noexcept
{
    std::vector<std::uint8_t> out{};
    out.resize(keySize);

    int rc{0};

    // minimize locking
    {
        std::unique_lock<std::mutex> l{RngImpl::mGlobalRngMutex};
        rc = wc_RNG_GenerateBlock(
            RngImpl::mGlobalRng.get(),
            out.data(),
            // coverity[autosar_cpp14_a4_7_1_violation] -> size cannot be > word32
            static_cast<word32>(keySize));
    }
    if (rc < 0)
    {
        LOG_WC_ERROR("wc_RNG_GenerateBlock", rc);
        return ara::crypto::CryptoErrc::kRuntimeFault;
    }

    coid.mCouid = providers::wolfcrypt_provider::Globals::Get().NextCOUID();
    coid.mCOType = ara::crypto::CryptoObjectType::kSymmetricKey;

    ksp::IKeyStorageProvider::CryptoMaterialContentPropertiesType contentProps{};
    contentProps.mObjectUid = coid.mCouid;
    contentProps.mAlgId = algId;
    contentProps.mObjectSize = keySize;
    contentProps.mContentAllowedUsage = allowedUsageFlags;
    contentProps.mObjectType = coid.mCOType;
    contentProps.mIsSession = isSession;
    contentProps.mIsExportable = isExportable;
    contentProps.ContainerProps.TargetProvider =
        ara::crypto::ipc::crypto_providers::WOLFCRYPT_PROVIDER;

    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    auto id = mKsp.InsertCryptoObject(contentProps, out.data(), keySize);
    if (!id)
    {
        LOG_ERROR << "insert failed:" << id.Error().Message();
        return static_cast<ara::crypto::CryptoErrc>(id.Error().Value());
    }

    coid.mHandleId = *id;

    LOG_INFO << "outId:" << coid.mHandleId;

    return ara::crypto::CryptoErrc::kNoError;
}

// clang-format off
// RULECHECKER_comment(2, 10, check_max_parameters, "Cannot reduce the number of parameters. Inherited from autosar interface", true);
// clang-format on
ara::crypto::CryptoErrc
CryptoProviderImpl::GeneratePrivateKey(const size_t keySize,
                                       const ara::crypto::CryptoAlgId algId,
                                       const ara::crypto::AllowedUsageFlags allowedUsageFlags,
                                       const bool isSession,
                                       const bool isExportable,
                                       std::uint32_t& privKeyId,
                                       std::uint32_t& pubKeyId,
                                       ara::crypto::CryptoObjectUid& couid,
                                       std::size_t& privKeySize,
                                       std::size_t& pubKeySize) noexcept
{
    ara::crypto::CryptoErrc returnErr{ara::crypto::CryptoErrc::kNoError};
    switch (algId)
    {
    case ara::crypto::KeyAlgId::kRsa2048:
    case ara::crypto::KeyAlgId::kRsa3072:
    case ara::crypto::KeyAlgId::kRsa4096:
    {
        returnErr = rsaGeneratePrivateKey(keySize,
                                          algId,
                                          allowedUsageFlags,
                                          isSession,
                                          isExportable,
                                          privKeyId,
                                          pubKeyId,
                                          couid,
                                          privKeySize,
                                          pubKeySize);
        break;
    }
    case ara::crypto::KeyAlgId::kCurve25519:
    {
        returnErr = curve25519GenerateKeyPair(keySize,
                                              algId,
                                              allowedUsageFlags,
                                              isSession,
                                              isExportable,
                                              privKeyId,
                                              pubKeyId,
                                              couid,
                                              privKeySize,
                                              pubKeySize);
        break;
    }
    case ara::crypto::KeyAlgId::kEd25519:
    {
        returnErr = ed25519GenerateKeyPair(keySize,
                                           algId,
                                           allowedUsageFlags,
                                           isSession,
                                           isExportable,
                                           privKeyId,
                                           pubKeyId,
                                           couid,
                                           privKeySize,
                                           pubKeySize);
        break;
    }
    case ara::crypto::KeyAlgId::kSecp256R1:
    {
        returnErr = ecdsaP256GenerateKeyPair(keySize,
                                             algId,
                                             allowedUsageFlags,
                                             isSession,
                                             isExportable,
                                             privKeyId,
                                             pubKeyId,
                                             couid,
                                             privKeySize,
                                             pubKeySize);
        break;
    }
    default:
    {
        returnErr = ara::crypto::CryptoErrc::kUnsupported;
        break;
    }
    }
    return returnErr;
}

// clang-format off
// RULECHECKER_comment(2, 10, check_max_parameters, "The method has similar signature as CryptoProvider::GeneratePrivateKey, cannot reduce the number any further", true)
// clang-format on
ara::crypto::CryptoErrc
CryptoProviderImpl::rsaGeneratePrivateKey(const std::size_t keySizeInBytes,
                                          const ara::crypto::CryptoAlgId algId,
                                          const ara::crypto::AllowedUsageFlags allowedUsageFlags,
                                          const bool isSession,
                                          const bool isExportable,
                                          std::uint32_t& privKeyId,
                                          std::uint32_t& pubKeyId,
                                          ara::crypto::CryptoObjectUid& couid,
                                          std::size_t& privKeySize,
                                          std::size_t& pubKeySize) noexcept
{
    RsaKey priv;
    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    auto rc = wc_InitRsaKey(&priv, nullptr);
    if (rc < 0)
    {
        LOG_WC_ERROR("wc_InitRsaKey", rc);
        return ara::crypto::CryptoErrc::kRuntimeFault;
    }
    std::unique_ptr<RsaKey, int (*)(RsaKey*)> keyCleaner{&priv, &wc_FreeRsaKey};

    // size comes from API in bytes not bits
    // coverity[autosar_cpp14_a4_7_1_violation] -> key size * 8  cannot be > size_t
    const std::size_t keySizeInBits{keySizeInBytes * 8U};

    {
        const long e{65537};
        std::unique_lock<std::mutex> l{RngImpl::mGlobalRngMutex};
        // coverity[autosar_cpp14_a4_7_1_violation] ->  size cannot be > int
        rc = wc_MakeRsaKey(&priv, static_cast<int>(keySizeInBits), e, RngImpl::mGlobalRng.get());
    }
    if (rc < 0)
    {
        LOG_WC_ERROR("wc_MakeRsaKey", rc);
        return ara::crypto::CryptoErrc::kRuntimeFault;
    }

    std::vector<uint8_t> privKeyBuf{};
    privKeyBuf.resize(keySizeInBits);

    // coverity[autosar_cpp14_a4_7_1_violation] -> size cannot be > word32
    rc = wc_RsaKeyToDer(&priv, privKeyBuf.data(), static_cast<word32>(privKeyBuf.size()));
    if (rc < 0)
    {
        LOG_WC_ERROR("wc_RsaKeyToDer", rc);
        return ara::crypto::CryptoErrc::kRuntimeFault;
    }
    privKeySize = static_cast<size_t>(rc);

    std::vector<uint8_t> pubKeyBuf{};
    pubKeyBuf.resize(keySizeInBits);

    // coverity[autosar_cpp14_a4_7_1_violation] -> size cannot be > word32
    rc = wc_RsaKeyToPublicDer_ex(&priv, pubKeyBuf.data(), static_cast<word32>(pubKeyBuf.size()), 0);
    if (rc < 0)
    {
        LOG_WC_ERROR("wc_RsaKeyToPublicDer", rc);
        return ara::crypto::CryptoErrc::kRuntimeFault;
    }
    pubKeySize = static_cast<size_t>(rc);

    LOG_DEBUG << privKeySize << pubKeySize << keySizeInBytes;

    privKeyBuf.resize(privKeySize);
    pubKeyBuf.resize(pubKeySize);

    couid = providers::wolfcrypt_provider::Globals::Get().NextCOUID();

    {
        ksp::IKeyStorageProvider::CryptoMaterialContentPropertiesType contentProps{};
        contentProps.mObjectUid = couid;
        contentProps.mAlgId = algId;
        contentProps.mObjectSize = privKeySize;
        contentProps.mContentAllowedUsage = allowedUsageFlags;
        contentProps.mObjectType = ara::crypto::CryptoObjectType::kPrivateKey;
        contentProps.mIsSession = isSession;
        contentProps.mIsExportable = isExportable;
        contentProps.ContainerProps.TargetProvider =
            ara::crypto::ipc::crypto_providers::WOLFCRYPT_PROVIDER;

        // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
        auto id = mKsp.InsertCryptoObject(contentProps, privKeyBuf.data(), privKeyBuf.size());
        if (!id)
        {
            LOG_ERROR << "private key insert failed:" << id.Error().Message();
            return static_cast<ara::crypto::CryptoErrc>(id.Error().Value());
        }
        privKeyId = *id;
    }
    {
        ksp::IKeyStorageProvider::CryptoMaterialContentPropertiesType contentProps{};
        contentProps.mObjectUid = couid;
        contentProps.mAlgId = algId;
        contentProps.mObjectSize = pubKeySize;
        contentProps.mContentAllowedUsage = allowedUsageFlags;
        contentProps.mObjectType = ara::crypto::CryptoObjectType::kPublicKey;
        contentProps.mIsSession = isSession;
        contentProps.mIsExportable = isExportable;
        contentProps.ContainerProps.TargetProvider =
            ara::crypto::ipc::crypto_providers::WOLFCRYPT_PROVIDER;

        // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
        auto id = mKsp.InsertCryptoObject(contentProps, pubKeyBuf.data(), pubKeyBuf.size());
        if (!id)
        {
            LOG_ERROR << "public key insert failed:" << id.Error().Message();
            return static_cast<ara::crypto::CryptoErrc>(id.Error().Value());
        }
        pubKeyId = *id;
    }

    return ara::crypto::CryptoErrc::kNoError;
}

// clang-format off
// RULECHECKER_comment(2, 11, check_max_parameters, "Cannot reduce the number any further", true)
// clang-format on
ara::crypto::CryptoErrc CryptoProviderImpl::curve25519GenerateKeyPair(
    const size_t keySize,
    const ara::crypto::CryptoAlgId algId,
    const ara::crypto::AllowedUsageFlags allowedUsageFlags,
    const bool isSession,
    const bool isExportable,
    std::uint32_t& privKeyId,
    std::uint32_t& pubKeyId,
    ara::crypto::CryptoObjectUid& couid,
    std::size_t& privKeySize,
    std::size_t& pubKeySize) noexcept
{
    std::vector<std::uint8_t> privKey{};
    privKey.resize(keySize);

    std::vector<std::uint8_t> pubKey{};
    pubKey.resize(keySize);

    curve25519_key key{};
    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    auto rc = wc_curve25519_init(&key);
    if (rc < 0)
    {
        LOG_WC_ERROR("wc_curve25519_init", rc);
        return ara::crypto::CryptoErrc::kRuntimeFault;
    }

    // coverity[autosar_cpp14_a18_5_8_violation:FALSE] -> False positive. No heap allocation - PWI
    // 51870
    std::unique_ptr<curve25519_key, void (*)(curve25519_key*)> keyCleaner{&key,
                                                                          &wc_curve25519_free};

    {
        std::unique_lock<std::mutex> l{RngImpl::mGlobalRngMutex};
        // coverity[autosar_cpp14_a4_7_1_violation] -> size cannot be > int
        rc = wc_curve25519_make_key(RngImpl::mGlobalRng.get(), static_cast<int>(keySize), &key);
    }
    if (rc < 0)
    {
        LOG_WC_ERROR("wc_curve25519_make_key", rc);
        return ara::crypto::CryptoErrc::kRuntimeFault;
    }

    // coverity[autosar_cpp14_a4_7_1_violation] -> size cannot be > word32
    // coverity[autosar_cpp14_a7_1_5_violation] a variable has the same type as return type of a function call
    auto privKeyLen = static_cast<word32>(keySize);
    rc = wc_curve25519_export_private_raw_ex(&key,
                                             privKey.data(),
                                             &privKeyLen,
                                             EC25519_LITTLE_ENDIAN);
    if (rc < 0)
    {
        LOG_WC_ERROR("wc_curve25519_export_private_raw", rc);
        return ara::crypto::CryptoErrc::kRuntimeFault;
    }

    // coverity[autosar_cpp14_a4_7_1_violation] -> size cannot be > word32
    // coverity[autosar_cpp14_a7_1_5_violation] a variable has the same type as return type of a function call
    auto pubKeyLen = static_cast<word32>(keySize);
    rc = wc_curve25519_export_public_ex(&key, pubKey.data(), &pubKeyLen, EC25519_LITTLE_ENDIAN);
    if (rc < 0)
    {
        LOG_WC_ERROR("wc_curve25519_export_public", rc);
        return ara::crypto::CryptoErrc::kRuntimeFault;
    }

    privKeySize = privKeyLen;
    pubKeySize = pubKeyLen;

    couid = providers::wolfcrypt_provider::Globals::Get().NextCOUID();

    {
        ksp::IKeyStorageProvider::CryptoMaterialContentPropertiesType contentProps{};
        contentProps.mObjectUid = couid;
        contentProps.mAlgId = algId;
        contentProps.mObjectSize = privKeySize;
        contentProps.mContentAllowedUsage = allowedUsageFlags;
        contentProps.mObjectType = ara::crypto::CryptoObjectType::kPrivateKey;
        contentProps.mIsSession = isSession;
        contentProps.mIsExportable = isExportable;
        contentProps.ContainerProps.TargetProvider =
            ara::crypto::ipc::crypto_providers::WOLFCRYPT_PROVIDER;

        // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
        auto id = mKsp.InsertCryptoObject(contentProps, privKey.data(), privKeySize);
        if (!id)
        {
            LOG_ERROR << "private key insert failed:" << id.Error().Message();
            return static_cast<ara::crypto::CryptoErrc>(id.Error().Value());
        }
        privKeyId = *id;
    }

    {
        ksp::IKeyStorageProvider::CryptoMaterialContentPropertiesType contentProps{};
        contentProps.mObjectUid = couid;
        contentProps.mAlgId = algId;
        contentProps.mObjectSize = pubKeySize;
        contentProps.mContentAllowedUsage = allowedUsageFlags;
        contentProps.mObjectType = ara::crypto::CryptoObjectType::kPublicKey;
        contentProps.mIsSession = isSession;
        contentProps.mIsExportable = isExportable;
        contentProps.ContainerProps.TargetProvider =
            ara::crypto::ipc::crypto_providers::WOLFCRYPT_PROVIDER;

        // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
        auto id = mKsp.InsertCryptoObject(contentProps, pubKey.data(), pubKeySize);
        if (!id)
        {
            LOG_ERROR << "public key insert failed:" << id.Error().Message();
            return static_cast<ara::crypto::CryptoErrc>(id.Error().Value());
        }
        pubKeyId = *id;
    }

    return ara::crypto::CryptoErrc::kNoError;
}
// clang-format off
// RULECHECKER_comment(2, 10, check_max_parameters, "Cannot reduce the number any further", true)
// clang-format on
ara::crypto::CryptoErrc
CryptoProviderImpl::ed25519GenerateKeyPair(const size_t keySize,
                                           const ara::crypto::CryptoAlgId algId,
                                           const ara::crypto::AllowedUsageFlags allowedUsageFlags,
                                           const bool isSession,
                                           const bool isExportable,
                                           std::uint32_t& privKeyId,
                                           std::uint32_t& pubKeyId,
                                           ara::crypto::CryptoObjectUid& couid,
                                           std::size_t& privKeySize,
                                           std::size_t& pubKeySize) noexcept
{
    ed25519_key key{};
    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    auto rc = wc_ed25519_init(&key);
    if (rc < 0)
    {
        LOG_WC_ERROR("wc_ed25519_init", rc);
        return ara::crypto::CryptoErrc::kRuntimeFault;
    }
    std::unique_ptr<ed25519_key, void (*)(ed25519_key*)> keyCleaner{&key, &wc_ed25519_free};

    {
        std::unique_lock<std::mutex> l{RngImpl::mGlobalRngMutex};
        // coverity[autosar_cpp14_a4_7_1_violation] -> size cannot be > int
        rc = wc_ed25519_make_key(RngImpl::mGlobalRng.get(), static_cast<int>(keySize), &key);
    }
    if (rc < 0)
    {
        LOG_WC_ERROR("wc_ed25519_make_key", rc);
        return ara::crypto::CryptoErrc::kRuntimeFault;
    }

    std::uint32_t aPrivKeySize{static_cast<std::uint32_t>(ED25519_PRV_KEY_SIZE)};

    std::vector<std::uint8_t> privKey{};
    privKey.resize(static_cast<std::size_t>(aPrivKeySize));

    rc = wc_ed25519_export_private(&key, privKey.data(), &aPrivKeySize);
    if (rc < 0)
    {
        LOG_WC_ERROR("wc_ed25519_export_private", rc);
        return ara::crypto::CryptoErrc::kRuntimeFault;
    }

    std::uint32_t aPubKeySize{static_cast<std::uint32_t>(ED25519_PRV_KEY_SIZE)};

    std::vector<std::uint8_t> pubKey{};
    pubKey.resize(static_cast<std::size_t>(aPubKeySize));

    rc = wc_ed25519_export_public(&key, pubKey.data(), &aPubKeySize);
    if (rc < 0)
    {
        LOG_WC_ERROR("wc_ed25519_export_public", rc);
        return ara::crypto::CryptoErrc::kRuntimeFault;
    }

    privKeySize = aPrivKeySize;
    pubKeySize = aPubKeySize;

    couid = providers::wolfcrypt_provider::Globals::Get().NextCOUID();

    {
        ksp::IKeyStorageProvider::CryptoMaterialContentPropertiesType contentProps{};
        contentProps.mObjectUid = couid;
        contentProps.mAlgId = algId;
        contentProps.mObjectSize = privKeySize;
        contentProps.mContentAllowedUsage = allowedUsageFlags;
        contentProps.mObjectType = ara::crypto::CryptoObjectType::kPrivateKey;
        contentProps.mIsSession = isSession;
        contentProps.mIsExportable = isExportable;
        contentProps.ContainerProps.TargetProvider =
            ara::crypto::ipc::crypto_providers::WOLFCRYPT_PROVIDER;

        // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
        auto id = mKsp.InsertCryptoObject(contentProps, privKey.data(), privKeySize);
        if (!id)
        {
            LOG_ERROR << "private key insert failed:" << id.Error().Message();
            return static_cast<ara::crypto::CryptoErrc>(id.Error().Value());
        }
        privKeyId = *id;
    }

    {
        ksp::IKeyStorageProvider::CryptoMaterialContentPropertiesType contentProps{};
        contentProps.mObjectUid = couid;
        contentProps.mAlgId = algId;
        contentProps.mObjectSize = pubKeySize;
        contentProps.mContentAllowedUsage = allowedUsageFlags;
        contentProps.mObjectType = ara::crypto::CryptoObjectType::kPublicKey;
        contentProps.mIsSession = isSession;
        contentProps.mIsExportable = isExportable;
        contentProps.ContainerProps.TargetProvider =
            ara::crypto::ipc::crypto_providers::WOLFCRYPT_PROVIDER;

        // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
        auto id = mKsp.InsertCryptoObject(contentProps, pubKey.data(), pubKeySize);
        if (!id)
        {
            LOG_ERROR << "public key insert failed:" << id.Error().Message();
            return static_cast<ara::crypto::CryptoErrc>(id.Error().Value());
        }
        pubKeyId = *id;
    }

    return ara::crypto::CryptoErrc::kNoError;
}

// clang-format off
// RULECHECKER_comment(2, 10, check_max_parameters, "Cannot reduce the number any further", true)
// clang-format on
ara::crypto::CryptoErrc
CryptoProviderImpl::ecdsaP256GenerateKeyPair(const size_t keySize,
                                             const ara::crypto::CryptoAlgId algId,
                                             const ara::crypto::AllowedUsageFlags allowedUsageFlags,
                                             const bool isSession,
                                             const bool isExportable,
                                             std::uint32_t& privKeyId,
                                             std::uint32_t& pubKeyId,
                                             ara::crypto::CryptoObjectUid& couid,
                                             std::size_t& privKeySize,
                                             std::size_t& pubKeySize) noexcept
{
    ecc_key key{};
    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    auto rc = wc_ecc_init(&key);
    if (rc < 0)
    {
        LOG_WC_ERROR("wc_ecc_init", rc);
        return ara::crypto::CryptoErrc::kRuntimeFault;
    }

    std::unique_ptr<ecc_key, int (*)(ecc_key*)> keyCleaner{&key, &wc_ecc_free};

    {
        std::unique_lock<std::mutex> l{RngImpl::mGlobalRngMutex};
        rc = wc_ecc_make_key_ex(RngImpl::mGlobalRng.get(),
                                // coverity[autosar_cpp14_a4_7_1_violation] -> size cannot be > int
                                static_cast<int>(keySize),
                                &key,
                                ECC_SECP256R1);
    }
    if (rc < 0)
    {
        LOG_WC_ERROR("wc_ecc_make_key", rc);
        return ara::crypto::CryptoErrc::kRuntimeFault;
    }

    rc = wc_ecc_check_key(&key);
    if (rc != 0)
    {
        LOG_WC_ERROR("wc_ecc_check_key", rc);
        return ara::crypto::CryptoErrc::kRuntimeFault;
    }

    const word32 kEcdsaP256CurveSize{32U};

    // pubKey = qx+qy
    // coverity[autosar_cpp14_a4_7_1_violation] -> Data loss not possible
    const std::size_t rawPubKeyLen{2U * kEcdsaP256CurveSize};
    std::array<byte, rawPubKeyLen> rawPubKey{};

    word32 qxLen{static_cast<word32>(kEcdsaP256CurveSize)};
    byte* qx{rawPubKey.data()};

    word32 qyLen{static_cast<word32>(kEcdsaP256CurveSize)};
    // coverity[autosar_cpp14_m5_0_15_violation:FALSE] -> False positive - Arithmetic on pointer
    // needed - PWI #62176
    byte* qy{rawPubKey.data() + kEcdsaP256CurveSize};

    // priv key = d
    const word32 rawPrivKeyLen{kEcdsaP256CurveSize};
    std::array<byte, rawPrivKeyLen> rawPrivKey{};
    word32 dLen{rawPrivKeyLen};
    byte* d{rawPrivKey.data()};

    rc = wc_ecc_export_private_raw(&key, qx, &qxLen, qy, &qyLen, d, &dLen);
    if (rc < 0)
    {
        LOG_WC_ERROR("wc_ecc_export_private_raw", rc);
        return ara::crypto::CryptoErrc::kRuntimeFault;
    }

    if ((qxLen != static_cast<word32>(kEcdsaP256CurveSize)) ||
        (qyLen != static_cast<word32>(kEcdsaP256CurveSize)) ||
        (dLen != static_cast<word32>(kEcdsaP256CurveSize)))
    {
        LOG_INFO << "keySize, qxLen, qyLen, dLen:" << keySize << qxLen << qyLen << dLen;
    }

    couid = providers::wolfcrypt_provider::Globals::Get().NextCOUID();

    privKeySize = rawPrivKeyLen;
    pubKeySize = rawPubKeyLen;

    {
        ksp::IKeyStorageProvider::CryptoMaterialContentPropertiesType contentProps{};
        contentProps.mObjectUid = couid;
        contentProps.mAlgId = algId;
        contentProps.mObjectSize = privKeySize;
        contentProps.mContentAllowedUsage = allowedUsageFlags;
        contentProps.mObjectType = ara::crypto::CryptoObjectType::kPrivateKey;
        contentProps.mIsSession = isSession;
        contentProps.mIsExportable = isExportable;
        contentProps.ContainerProps.TargetProvider =
            ara::crypto::ipc::crypto_providers::WOLFCRYPT_PROVIDER;

        // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
        auto id = mKsp.InsertCryptoObject(contentProps, rawPrivKey.data(), privKeySize);
        if (!id)
        {
            LOG_ERROR << "private key insert failed:" << id.Error().Message();
            return static_cast<ara::crypto::CryptoErrc>(id.Error().Value());
        }
        privKeyId = *id;
    }

    {
        ksp::IKeyStorageProvider::CryptoMaterialContentPropertiesType contentProps{};
        contentProps.mObjectUid = couid;
        contentProps.mAlgId = algId;
        contentProps.mObjectSize = pubKeySize;
        contentProps.mContentAllowedUsage = allowedUsageFlags;
        contentProps.mObjectType = ara::crypto::CryptoObjectType::kPublicKey;
        contentProps.mIsSession = isSession;
        contentProps.mIsExportable = isExportable;
        contentProps.ContainerProps.TargetProvider =
            ara::crypto::ipc::crypto_providers::WOLFCRYPT_PROVIDER;

        // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
        auto id = mKsp.InsertCryptoObject(contentProps, rawPubKey.data(), pubKeySize);
        if (!id)
        {
            LOG_ERROR << "public key insert failed:" << id.Error().Message();
            return static_cast<ara::crypto::CryptoErrc>(id.Error().Value());
        }
        pubKeyId = *id;
    }

    return ara::crypto::CryptoErrc::kNoError;
}
// clang-format off
// RULECHECKER_comment(2, 6, check_max_parameters, "Cannot reduce the number of parameters. Inherited from autosar interface", true);
// clang-format on
ara::crypto::CryptoErrc
CryptoProviderImpl::GenerateSeed(const size_t size,
                                 const ara::crypto::CryptoAlgId algId,
                                 const ara::crypto::AllowedUsageFlags allowedUsageFlags,
                                 const bool isSession,
                                 const bool isExportable,
                                 ara::crypto::cryp::CryptoObject::COIdentifier& coid) noexcept
{
    std::vector<std::uint8_t> out{};
    out.resize(size);

    int rc{0};

    {
        std::unique_lock<std::mutex> l{RngImpl::mGlobalRngMutex};
        // coverity[autosar_cpp14_a4_7_1_violation] -> size cannot be > word32
        rc = wc_RNG_GenerateBlock(RngImpl::mGlobalRng.get(), out.data(), static_cast<word32>(size));
    }
    if (rc < 0)
    {
        LOG_WC_ERROR("wc_RNG_GenerateBlock", rc);
        return ara::crypto::CryptoErrc::kRuntimeFault;
    }

    coid.mCouid = providers::wolfcrypt_provider::Globals::Get().NextCOUID();

    ksp::IKeyStorageProvider::CryptoMaterialContentPropertiesType contentProps{};
    contentProps.mObjectUid = coid.mCouid;
    contentProps.mAlgId = algId;
    contentProps.mObjectSize = size;
    contentProps.mContentAllowedUsage = allowedUsageFlags;
    contentProps.mObjectType = ara::crypto::CryptoObjectType::kSecretSeed;
    contentProps.mIsSession = isSession;
    contentProps.mIsExportable = isExportable;
    contentProps.ContainerProps.TargetProvider =
        ara::crypto::ipc::crypto_providers::WOLFCRYPT_PROVIDER;

    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    auto id = mKsp.InsertCryptoObject(contentProps, out.data(), size);
    if (!id)
    {
        LOG_ERROR << "insert failed:" << id.Error().Message();
        return static_cast<ara::crypto::CryptoErrc>(id.Error().Value());
    }

    coid.mHandleId = *id;

    LOG_INFO << "SeedID:" << coid.mHandleId;

    return ara::crypto::CryptoErrc::kNoError;
}

ara::crypto::CryptoErrc
CryptoProviderImpl::GenerateSignature(const ara::crypto::ReadOnlyMemRegion in,
                                      const ara::crypto::CryptoAlgId signAlg,
                                      std::uint32_t& outId) noexcept
{
    ksp::IKeyStorageProvider::CryptoMaterialContentPropertiesType contentProps{};
    contentProps.mObjectUid = providers::wolfcrypt_provider::Globals::Get().NextCOUID();
    contentProps.mAlgId = signAlg;
    contentProps.mObjectSize = in.size();
    contentProps.mContentAllowedUsage = ara::crypto::kAllowPrototypedOnly;
    contentProps.mObjectType = ara::crypto::CryptoObjectType::kSignature;
    contentProps.mIsSession = true;
    contentProps.mIsExportable = true;
    contentProps.ContainerProps.TargetProvider =
        ara::crypto::ipc::crypto_providers::WOLFCRYPT_PROVIDER;

    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    auto id = mKsp.InsertCryptoObject(contentProps, in.data(), in.size());
    if (!id)
    {
        LOG_ERROR << "insert failed:" << id.Error().Message();
        return static_cast<ara::crypto::CryptoErrc>(id.Error().Value());
    }

    outId = *id;

    return ara::crypto::CryptoErrc::kNoError;
}

ara::crypto::CryptoErrc
CryptoProviderImpl::CreateHashDigest(const ara::crypto::CryptoAlgId algId,
                                     const ara::crypto::ReadOnlyMemRegion value,
                                     ara::crypto::cryp::CryptoObject::COIdentifier& coid) noexcept
{
    coid.mCouid = providers::wolfcrypt_provider::Globals::Get().NextCOUID();

    ksp::IKeyStorageProvider::CryptoMaterialContentPropertiesType contentProps{};
    contentProps.mObjectUid = coid.mCouid;
    contentProps.mAlgId = algId;
    contentProps.mObjectSize = value.size();
    contentProps.mContentAllowedUsage = ara::crypto::kAllowPrototypedOnly;
    contentProps.mObjectType = ara::crypto::CryptoObjectType::kSignature;
    contentProps.mIsSession = true;
    contentProps.mIsExportable = true;
    contentProps.ContainerProps.TargetProvider =
        ara::crypto::ipc::crypto_providers::WOLFCRYPT_PROVIDER;

    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    auto id = mKsp.InsertCryptoObject(contentProps, value.data(), value.size());
    if (!id)
    {
        LOG_ERROR << "insert failed:" << id.Error().Message();
        return static_cast<ara::crypto::CryptoErrc>(id.Error().Value());
    }

    coid.mHandleId = *id;

    return ara::crypto::CryptoErrc::kNoError;
}

ara::core::Result<void>
CryptoProviderImpl::AllocVolatileContainer(const std::size_t capacity,
                                           ara::crypto::IOIHandle& handle,
                                           ara::crypto::IOIVersion& version) const noexcept
{
    ksp::IKeyStorageProvider::CryptoObjectContainerProps targetContainerType{};
    targetContainerType.DeploymentType = ksp::KeyDeploymentType::FILESYSTEM;
    targetContainerType.TargetProvider = ara::crypto::ipc::crypto_providers::WOLFCRYPT_PROVIDER;

    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    auto ioiHandle = mKsp.AllocVolatileContainer(targetContainerType, capacity);
    if (!ioiHandle)
    {
        return ara::core::Result<void>::FromError(ioiHandle.Error());
    }
    handle = ioiHandle->Id;
    version = ioiHandle->RuntimeVersion;
    return {};
}

ara::core::Result<void> CryptoProviderImpl::loadPublicFromPrivate(
    ara::crypto::IOIInstanceHandle privKeyId,
    ara::crypto::keys::KeySlotContentProps& pubKeyContentProps,
    ara::crypto::IOIInstanceHandle& pubKeyId) const noexcept
{
    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    auto pubKeyIdFomKsp = mKsp.FindPublicKey(privKeyId);
    if (!pubKeyIdFomKsp)
    {
        LOG_ERROR << "FindPublicKey failed:" << pubKeyIdFomKsp.Error().Message();
        return {};
    }

    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    auto pubKeyContentPropsFromKsp = mKsp.GetCryptoObjectContentProps(*pubKeyIdFomKsp);
    if (!pubKeyContentPropsFromKsp)
    {
        LOG_ERROR << "public key GetCryptoObjectContentProps failed:"
                  << pubKeyContentPropsFromKsp.Error().Message();
        return ara::core::Result<void>::FromError(pubKeyContentPropsFromKsp.Error());
    }

    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    auto resIncrementRef = mKsp.IncrementRefCountCryptoObject(*pubKeyIdFomKsp);
    if (!resIncrementRef)
    {
        LOG_ERROR << "IncrementRefCountCryptoObject:" << resIncrementRef.Error().Message();
        return ara::core::Result<void>::FromError(resIncrementRef.Error());
    }

    pubKeyContentProps = *pubKeyContentPropsFromKsp;
    pubKeyId = *pubKeyIdFomKsp;

    return {};
}

// clang-format off
// RULECHECKER_comment(2, 11, check_max_parameters, "Cannot reduce the number of parameters. Inherited from autosar interface", true);
// clang-format on
ara::core::Result<void>
CryptoProviderImpl::LoadObject(const ara::crypto::IOIHandle ioiHandle,
                               const ara::crypto::IOIVersion ioiVersion,
                               const ara::crypto::IOIInstanceHandle coHandle,
                               const ara::crypto::CryptoObjectType expectedType,
                               bool& isSession,
                               bool& isExportable,
                               ara::crypto::keys::KeySlotContentProps& contentProps,
                               ara::crypto::IOIInstanceHandle& instanceHandle,
                               ara::crypto::keys::KeySlotContentProps& pubKeyContentProps,
                               bool& hasPublicKey,
                               ara::crypto::IOIInstanceHandle& pubKeyInstanceHandle) const noexcept
{
    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    auto ioiData = ksp::IOInterfaceHandleType{};
    ioiData.Id = ioiHandle;
    ioiData.RuntimeVersion = ioiVersion;
    ioiData.InstanceHandle = coHandle;

    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    auto loadRes = mKsp.LoadFromIOInterface(ioiData, expectedType);
    if (!loadRes)
    {
        return ara::core::Result<void>::FromError(loadRes.Error());
    }

    instanceHandle = *loadRes;

    LOG_INFO << "new instance handle:" << instanceHandle;

    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    auto instanceContentProps = mKsp.GetCryptoObjectContentProps(instanceHandle);
    if (!instanceContentProps)
    {
        return ara::core::Result<void>::FromError(instanceContentProps.Error());
    }

    hasPublicKey = false;

    if (instanceContentProps->mObjectType == ara::crypto::CryptoObjectType::kPrivateKey)
    {
        // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
        auto res = loadPublicFromPrivate(instanceHandle, pubKeyContentProps, pubKeyInstanceHandle);
        if (!res)
        {
            return ara::core::Result<void>::FromError(res.Error());
        }
        hasPublicKey = true;
    }

    contentProps = *instanceContentProps;

    isSession = instanceContentProps->mIsSession;
    isExportable = instanceContentProps->mIsExportable;

    return {};
}

// clang-format off
// RULECHECKER_comment(2, 10, check_max_parameters, "Cannot reduce the number of parameters. Inherited from autosar interface", true);
// coverity[exn_spec_violation] No try-catch is required because the design of the program does not raise exceptions.
ara::core::Result<void> CryptoProviderImpl::ImportSecuredObject(
    ara::crypto::IOIHandle& ioiHandle,
    ara::crypto::IOIVersion& ioiVersion,
    const ara::crypto::CryptoObjectType expectedObject,
    const std::uint64_t symmetricWrapperCtxId,
    const ara::crypto::ReadOnlyMemRegion data,
    bool& isExportable,
    bool& isSession,
    ara::crypto::keys::KeySlotContentProps& contentProps) const noexcept
// clang-format on
{
    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    // coverity[autosar_cpp14_a18_5_8_violation:FALSE] -> False positive - outlives the function - PWI 51870
    auto wrapperData = datastore::GetInstance().KeyWrapper.Get(symmetricWrapperCtxId);
    if (!wrapperData)
    {
        return ara::core::Result<void>::FromError(ara::crypto::CryptoErrc::kIncompleteArgState);
    }

    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    auto kekContentProps = mKsp.GetCryptoObjectContentProps(wrapperData->Get().KeyId);
    if (!kekContentProps)
    {
        return ara::core::Result<void>::FromError(kekContentProps.Error());
    }
    if ((kekContentProps->mContentAllowedUsage & ara::crypto::kAllowKeyImporting) == 0U)
    {
        LOG_ERROR << "provided KEK does not allow key importing";
        return ara::core::Result<void>::FromError(ara::crypto::CryptoErrc::kIncompatibleObject);
    }

    KeyWrapperImpl keyWrapper{wrapperData, mKsp};

    // clang-format off
    // coverity[fun_call_w_exception:FALSE] -> No try-catch is required because the design of the program does not raise exceptions.
    LOG_DEBUG << "wrapped data:" << data.size() << api::utils::bytes::toHex(data);
    // clang-format on

    size_t unwrappedDataSize{data.size()};

    std::vector<std::uint8_t> unwrappedData{};
    unwrappedData.resize(unwrappedDataSize);

    if (keyWrapper.UnwrapData(data, unwrappedData.data(), unwrappedDataSize) !=
        ara::crypto::CryptoErrc::kNoError)
    {
        return ara::core::Result<void>::FromError(ara::crypto::CryptoErrc::kUnexpectedValue);
    }

    unwrappedData.resize(unwrappedDataSize);

    LOG_VERBOSE << "unwrapped data:" << unwrappedData.size()
                << api::utils::bytes::toHex(unwrappedData);

    ksp::IOInterfaceHandleType ioi{};
    ioi.Id = ioiHandle;
    ioi.RuntimeVersion = ioiVersion;

    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    auto importRes =
        mKsp.ImportToIOInterface(ioi,
                                 unwrappedData,
                                 ara::crypto::ipc::crypto_providers::WOLFCRYPT_PROVIDER,
                                 expectedObject,
                                 isExportable);
    if (!importRes)
    {
        return ara::core::Result<void>::FromError(importRes.Error());
    }

    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    auto ioiContentProps = mKsp.GetIOInterfaceContentProps(ioi);
    if (!ioiContentProps)
    {
        return ara::core::Result<void>::FromError(ioiContentProps.Error());
    }

    ioiHandle = ioi.Id;

    isExportable = ioiContentProps->mIsExportable;
    isSession = ioiContentProps->mIsSession;

    contentProps = ioiContentProps.Value();

    return {};
}

// clang-format off
// RULECHECKER_comment(2, 7, check_max_parameters, "Cannot reduce the number of parameters. Inherited from autosar interface", true);
// clang-format on
ara::core::Result<void> CryptoProviderImpl::ExportSecuredObjectFromIOI(
    const ara::crypto::IOIHandle ioiHandle,
    const ara::crypto::IOIVersion ioiVersion,
    const std::uint64_t symmetricWrapperCtxId,
    std::uint8_t* out,
    std::size_t& outSize,
    const ara::crypto::Serializable::FormatId formatId) const noexcept
{
    static_cast<void>(ioiHandle);
    static_cast<void>(ioiVersion);
    static_cast<void>(symmetricWrapperCtxId);
    static_cast<void>(out);
    static_cast<void>(outSize);
    static_cast<void>(formatId);

    return ara::core::Result<void>::FromError(ara::crypto::CryptoErrc::kUnsupported);
}

// clang-format off
// RULECHECKER_comment(2, 6, check_max_parameters, "Cannot reduce the number of parameters. Inherited from autosar interface", true);
// coverity[exn_spec_violation:FALSE] -> No try-catch is required because the design of the program does not raise exceptions.
ara::core::Result<void> CryptoProviderImpl::ExportSecuredObjectFromCO(
    const ara::crypto::CryptoObjectHandle coHandle,
    const std::uint64_t symmetricWrapperCtxId,
    std::uint8_t* out,
    std::size_t& outSize,
    const ara::crypto::Serializable::FormatId formatId) const noexcept
// clang-format on
{
    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    // coverity[autosar_cpp14_a18_5_8_violation:FALSE] -> False positive - outlives the function - PWI 51870
    auto wrapperData = datastore::GetInstance().KeyWrapper.Get(symmetricWrapperCtxId);
    // coverity[autosar_cpp14_a18_5_8_violation:FALSE] -> False positive - outlives the function - PWI 51870
    if (!wrapperData)
    {
        LOG_ERROR << "keywrap data wrapper is null";
        return ara::core::Result<void>::FromError(ara::crypto::CryptoErrc::kIncompleteArgState);
    }

    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    auto kekContentProps = mKsp.GetCryptoObjectContentProps(wrapperData->Get().KeyId);
    if (!kekContentProps)
    {
        return ara::core::Result<void>::FromError(kekContentProps.Error());
    }
    if ((kekContentProps->mContentAllowedUsage & ara::crypto::kAllowKeyExporting) == 0U)
    {
        LOG_ERROR << "provided KEK does not allow key exporting";
        return ara::core::Result<void>::FromError(ara::crypto::CryptoErrc::kIncompatibleObject);
    }

    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    auto exportRes =
        mKsp.ExportCryptoObject(coHandle, ksp::CryptoMaterialEncodingFormat::UNDEFINED, formatId);
    if (!exportRes)
    {
        return ara::core::Result<void>::FromError(exportRes.Error());
    }

    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    auto encodedBuf = std::move(exportRes).Value();

    // check if buffer is aligned to AES KEYWRAP block
    if (encodedBuf.size() % api::utils::AES_KEYWRAP_BLOCK_SIZE != 0U)
    {
        const size_t padding{api::utils::AES_KEYWRAP_BLOCK_SIZE -
                             encodedBuf.size() % api::utils::AES_KEYWRAP_BLOCK_SIZE};
        LOG_INFO << "buffer not aligned, add padding:" << padding;
        encodedBuf.resize(encodedBuf.size() + padding, ara::core::Byte{0U});
    }

    // clang-format off
    // coverity[fun_call_w_exception:FALSE] -> No try-catch is required because the design of the program does not raise exceptions.
    LOG_DEBUG << "encoded:" << encodedBuf.size() << api::utils::bytes::toHex(encodedBuf);
    // clang-format on

    KeyWrapperImpl keyWrapper{wrapperData, mKsp};

    // clang-format off
    // RULECHECKER_comment(2, 4, check_reinterpret_cast, "Required because WrapData() needs uint8_t* but encodedBuf.data() is ara::core::Byte*", true)
    // clang-format on
    const auto err = keyWrapper.WrapData(
        {reinterpret_cast<const uint8_t*>(encodedBuf.data()), encodedBuf.size()},
        out,
        outSize);
    if (err != ara::crypto::CryptoErrc::kNoError)
    {
        return ara::core::Result<void>::FromError(err);
    }

    LOG_INFO << "outSize:" << outSize;

    return {};
}
// clang-format off
// RULECHECKER_comment(2, 7, check_max_parameters, "Cannot reduce the number of parameters. Inherited from autosar interface", true);
// clang-format on
ara::core::Result<void> CryptoProviderImpl::ImportPublicObject(
    ksp::IOInterfaceHandleType& ioi,
    const ara::crypto::CryptoObjectType expectedObject,
    const ara::crypto::ReadOnlyMemRegion data,
    bool& isSession,
    bool& isExportable,
    ara::crypto::keys::KeySlotContentProps& contentProps) const noexcept
{
    LOG_INFO << "Entered Import Public Object";
    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    auto ret = mKsp.ImportToIOInterface(ioi,
                                        data,
                                        ara::crypto::ipc::crypto_providers::WOLFCRYPT_PROVIDER,
                                        expectedObject);
    if (!ret)
    {
        LOG_ERROR << "import failed:" << ret.Error().Message();
        return ara::core::Result<void>::FromError(ret.Error());
    }

    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    auto ioiContentProps = mKsp.GetIOInterfaceContentProps(ioi);
    if (!ioiContentProps)
    {
        LOG_ERROR << "could not get ioi content props:" << ioiContentProps.Error().Message();
        return ara::core::Result<void>::FromError(ioiContentProps.Error());
    }

    contentProps = ioiContentProps.Value();

    isExportable = ioiContentProps->mIsExportable;
    isSession = ioiContentProps->mIsSession;

    return {};
}

// clang-format off
// RULECHECKER_comment(3, 7, check_max_parameters, "Cannot reduce the number of parameters. Inherited from autosar interface", true);
// clang-format on
ara::core::Result<void>
CryptoProviderImpl::ExportPublicObject(const ksp::IOInterfaceHandleType& ioiHandle,
                                       const ara::crypto::Serializable::FormatId formatId,
                                       std::uint8_t* out,
                                       std::size_t& outSize) const noexcept
{
    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    auto ret = mKsp.ExportFromIOInterface(ioiHandle,
                                          ksp::CryptoMaterialEncodingFormat::UNDEFINED,
                                          formatId);
    if (!ret)
    {
        LOG_ERROR << "Export failed:" << ret.Error().Message();
        return ara::core::Result<void>::FromError(ret.Error());
    }

    const ara::core::Span<uint8_t> outBuf{out, outSize};
    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    auto copyRes = ara::crypto::util::safemem::Copy(outBuf, *ret, ret->size());
    if (!copyRes)
    {
        LOG_ERROR << "failed to copy";
        return ara::core::Result<void>::FromError(copyRes.Error());
    }
    outSize = ret->size();

    return {};
}

// clang-format off
// RULECHECKER_comment(3, 9, check_max_parameters, "Cannot reduce the number of parameters. Inherited from autosar interface", true);
// coverity[exn_spec_violation:FALSE] -> No try-catch is required because the design of the program does not raise exceptions.
ara::core::Result<void>
CryptoProviderImpl::SHELoadKey(ara::crypto::IOIHandle& ioiHandle,
                               ara::crypto::IOIVersion& ioiVersion,
                               const std::uint64_t symmetricWrapperCtxId,
                               bool& isExportable,
                               bool& isSession,
                               const ara::crypto::ReadOnlyMemRegion data,
                               ara::crypto::keys::KeySlotContentProps& contentProps,
                               std::uint8_t* out,
                               std::size_t& outSize) const noexcept
// clang-format on
{
    ksp::IOInterfaceHandleType ioi{};
    ioi.Id = ioiHandle;
    ioi.RuntimeVersion = ioiVersion;

    LOG_INFO << "SHE_LOAD_KEY begin";

    ksp::IKeyStorageProvider::CryptoMaterialContentPropertiesType kspContentProps{};

    SHEImpl she{mKsp};

    // clang-format off
    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    // coverity[fun_call_w_exception:FALSE] -> No try-catch is required because the design of the program does not raise exceptions.
    auto res = she.Update(data, symmetricWrapperCtxId, ioi, {out, outSize}, kspContentProps);
    // clang-format on
    if (!res)
    {
        LOG_ERROR << "SHE update failed:" << res.Error().Message();
        return res;
    }

    LOG_INFO << "SHE_LOAD_KEY end";

    outSize = 48U;

    ioiHandle = ioi.Id;
    ioiVersion = ioi.RuntimeVersion;

    contentProps = kspContentProps;
    isExportable = kspContentProps.mIsExportable;
    isSession = kspContentProps.mIsSession;

    return {};
}

ara::core::Result<bool> CryptoProviderImpl::IsDefaultRngSupported() const noexcept
{
    return true;
}

ara::core::Result<std::size_t>
CryptoProviderImpl::GetProviderId(ara::crypto::ReadOnlyMemRegion in,
                                  ara::crypto::ReadWriteMemRegion out) const noexcept
{
    // input parameter not needed for wolfssl
    static_cast<void>(in);
    const std::string wolf{"WOLFSSL"};

    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    auto copyRes = ara::crypto::util::safemem::Copy(out, wolf, wolf.size());
    if (!copyRes)
    {
        LOG_ERROR << "failed to copy";
        return ara::core::Result<std::size_t>::FromError(copyRes.Error());
    }
    return {wolf.size()};
}

ara::core::Result<std::size_t>
CryptoProviderImpl::ExportPublicly(std::uint32_t objId,
                                   ara::crypto::Serializable::FormatId formatId,
                                   ara::crypto::ReadWriteMemRegion out) const noexcept
{
    // default format is RAW
    if (formatId == ara::crypto::Serializable::kFormatDefault)
    {
        formatId = ara::crypto::Serializable::kFormatRawValueOnly;
    }

    auto contentProps = mKsp.GetCryptoObjectContentProps(objId);
    if (!contentProps)
    {
        LOG_ERROR << "GetCryptoObjectContentProps failed:" << contentProps.Error().Message();
        return ara::core::Result<std::size_t>::FromError(contentProps.Error());
    }

    auto data = mKsp.GetCryptoObjectData(objId);
    if (!data)
    {
        LOG_ERROR << "GetCryptoObjectData failed:" << data.Error().Message();
        return ara::core::Result<std::size_t>::FromError(data.Error());
    }

    switch (contentProps->mObjectType)
    {
    case ara::crypto::CryptoObjectType::kPublicKey:
    {
        return PublicKeyExporter::ExportPublicly(formatId, contentProps->mAlgId, *data, out);
    }
    case ara::crypto::CryptoObjectType::kSignature:
    {
        return SignatureExporter::ExportPublicly(formatId, contentProps->mAlgId, *data, out);
    }
    default:
    {
        LOG_ERROR << "unexpected CryptoObjectType";
        return ara::core::Result<std::size_t>::FromError(ara::crypto::CryptoErrc::kUnsupported);
    }
    }
}

} // namespace wolfcrypt_provider
} // namespace providers
} // namespace crypto
} // namespace svc
