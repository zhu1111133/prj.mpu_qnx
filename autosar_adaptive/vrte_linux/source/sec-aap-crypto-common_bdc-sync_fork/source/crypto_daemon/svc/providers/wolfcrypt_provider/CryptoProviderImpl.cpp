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
#include "providers/wolfcrypt_provider/SHEImpl.hpp"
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
namespace
{
const word32 kEcdsaP256CurveSize = 32U;

} // namespace

CryptoProviderImpl::CryptoProviderImpl(keystore::IKeyStorageProvider& ksp):
    CryptoProvider(),
    mRng{},
    mKsp{ksp}
{
}

ara::crypto::CryptoErrc CryptoProviderImpl::GenerateSymmetricKey(
    size_t keySize,
    ara::crypto::CryptoAlgId algId,
    ara::crypto::AllowedUsageFlags allowedUsageFlags,
    bool isSession,
    bool isExportable,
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

    int rc = 0;

    // minimize locking
    {
        std::unique_lock<std::mutex> l{RngImpl::mGlobalRngMutex};
        rc = wc_RNG_GenerateBlock(RngImpl::mGlobalRng.get(),
                                  out.data(),
                                  static_cast<word32>(keySize));
    }
    if (rc < 0)
    {
        LOG_WC_ERROR("wc_RNG_GenerateBlock", rc);
        return ara::crypto::CryptoErrc::kRuntimeFault;
    }

    coid.mCouid.mGeneratorUid = providers::wolfcrypt_provider::Globals::Get().GeneratorUID();
    coid.mCouid.mVersionStamp = providers::wolfcrypt_provider::Globals::Get().NextVersion();
    coid.mCOType = ara::crypto::CryptoObjectType::kSymmetricKey;

    keystore::IKeyStorageProvider::CryptoMaterialContentPropertiesType contentProps;
    contentProps.mObjectUid = coid.mCouid;
    contentProps.mAlgId = algId;
    contentProps.mObjectSize = keySize;
    contentProps.mContentAllowedUsage = allowedUsageFlags;
    contentProps.mObjectType = coid.mCOType;
    contentProps.mIsSession = isSession;
    contentProps.mIsExportable = isExportable;
    contentProps.mProvider = ara::crypto::ipc::crypto_providers::WOLFCRYPT_PROVIDER;

    auto id = mKsp.InsertCryptoObject(contentProps, out.data(), keySize);
    if (!id)
    {
        CLOG_ERROR("insert failed: %s", id.Error().Message().data());
        return static_cast<ara::crypto::CryptoErrc>(id.Error().Value());
    }

    coid.mHandleId = *id;

    CLOG_INFO("outId=%u", coid.mHandleId);

    return ara::crypto::CryptoErrc::kNoError;
}

ara::crypto::CryptoErrc
CryptoProviderImpl::GeneratePrivateKey(size_t keySize,
                                       ara::crypto::CryptoAlgId iAlgId,
                                       ara::crypto::AllowedUsageFlags iAllowedUsageFlags,
                                       bool isSession,
                                       bool isExportable,
                                       std::uint32_t& outIdPriv,
                                       std::uint32_t& outIdPub,
                                       ara::crypto::Uuid& outGeneratorId,
                                       std::size_t& oKeyActualSz1,
                                       std::size_t& oKeyActualSz2,
                                       std::uint64_t& outVersion) noexcept
{
    ara::crypto::CryptoErrc returnErr = ara::crypto::CryptoErrc::kNoError;
    switch (iAlgId)
    {
    case ara::crypto::KeyAlgId::kRsa2048:
    case ara::crypto::KeyAlgId::kRsa3072:
    case ara::crypto::KeyAlgId::kRsa4096:
    {
        returnErr = rsaGeneratePrivateKey(keySize,
                                          iAlgId,
                                          iAllowedUsageFlags,
                                          isSession,
                                          isExportable,
                                          outIdPriv,
                                          outIdPub,
                                          outGeneratorId,
                                          oKeyActualSz1,
                                          oKeyActualSz2,
                                          outVersion);
        break;
    }
    case ara::crypto::KeyAlgId::kCurve25519:
    {
        returnErr = curve25519GenerateKeyPair(keySize,
                                              iAlgId,
                                              iAllowedUsageFlags,
                                              isSession,
                                              isExportable,
                                              outIdPriv,
                                              outIdPub,
                                              outGeneratorId,
                                              oKeyActualSz1,
                                              oKeyActualSz2,
                                              outVersion);
        break;
    }
    case ara::crypto::KeyAlgId::kEd25519:
    {
        returnErr = ed25519GenerateKeyPair(keySize,
                                           iAlgId,
                                           iAllowedUsageFlags,
                                           isSession,
                                           isExportable,
                                           outIdPriv,
                                           outIdPub,
                                           outGeneratorId,
                                           oKeyActualSz1,
                                           oKeyActualSz2,
                                           outVersion);
        break;
    }
    case ara::crypto::KeyAlgId::kSecp256R1:
    {
        returnErr = ecdsaP256GenerateKeyPair(keySize,
                                             iAlgId,
                                             iAllowedUsageFlags,
                                             isSession,
                                             isExportable,
                                             outIdPriv,
                                             outIdPub,
                                             outGeneratorId,
                                             oKeyActualSz1,
                                             oKeyActualSz2,
                                             outVersion);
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

ara::crypto::CryptoErrc
CryptoProviderImpl::rsaGeneratePrivateKey(const std::size_t keySizeInBytes,
                                          const std::uint64_t iAlgId,
                                          const std::uint32_t iAllowedUsageFlags,
                                          bool isSession,
                                          bool isExportable,
                                          std::uint32_t& outIdPriv,
                                          std::uint32_t& outIdPub,
                                          ara::crypto::Uuid& outGeneratorId,
                                          std::size_t& oKeyActualSz1,
                                          std::size_t& oKeyActualSz2,
                                          std::uint64_t& outVersion) noexcept
{
    RsaKey priv;
    int rc = wc_InitRsaKey(&priv, nullptr);
    if (rc < 0)
    {
        LOG_WC_ERROR("wc_InitRsaKey", rc);
        return ara::crypto::CryptoErrc::kRuntimeFault;
    }
    DeferCleanup<RsaKey*> keyCleaner{wc_FreeRsaKey, &priv};

    const long e = 65537;

    // size comes from API in bytes not bits
    const auto keySizeInBits = keySizeInBytes * 8U;

    {
        std::unique_lock<std::mutex> l{RngImpl::mGlobalRngMutex};
        rc = wc_MakeRsaKey(&priv, static_cast<int>(keySizeInBits), e, RngImpl::mGlobalRng.get());
    }
    if (rc < 0)
    {
        LOG_WC_ERROR("wc_MakeRsaKey", rc);
        return ara::crypto::CryptoErrc::kRuntimeFault;
    }

    std::vector<uint8_t> privKeyBuf;
    privKeyBuf.resize(keySizeInBits);

    rc = wc_RsaKeyToDer(&priv, privKeyBuf.data(), static_cast<word32>(privKeyBuf.size()));
    if (rc < 0)
    {
        LOG_WC_ERROR("wc_RsaKeyToDer", rc);
        return ara::crypto::CryptoErrc::kRuntimeFault;
    }
    oKeyActualSz1 = static_cast<size_t>(rc);

    std::vector<uint8_t> pubKeyBuf;
    pubKeyBuf.resize(keySizeInBits);

    rc = wc_RsaKeyToPublicDer(&priv, pubKeyBuf.data(), static_cast<word32>(pubKeyBuf.size()));
    if (rc < 0)
    {
        LOG_WC_ERROR("wc_RsaKeyToPublicDer", rc);
        return ara::crypto::CryptoErrc::kRuntimeFault;
    }
    oKeyActualSz2 = static_cast<size_t>(rc);

    CLOG_INFO("%zu %zu %zu", oKeyActualSz1, oKeyActualSz2, keySizeInBytes);

    privKeyBuf.resize(oKeyActualSz1);
    pubKeyBuf.resize(oKeyActualSz2);

    outGeneratorId = providers::wolfcrypt_provider::Globals::Get().GeneratorUID();
    outVersion = providers::wolfcrypt_provider::Globals::Get().NextVersion();

    {
        keystore::IKeyStorageProvider::CryptoMaterialContentPropertiesType contentProps;
        contentProps.mObjectUid = {outGeneratorId, outVersion};
        contentProps.mAlgId = iAlgId;
        contentProps.mObjectSize = oKeyActualSz1;
        contentProps.mContentAllowedUsage = iAllowedUsageFlags;
        contentProps.mObjectType = ara::crypto::CryptoObjectType::kPrivateKey;
        contentProps.mIsSession = isSession;
        contentProps.mIsExportable = isExportable;
        contentProps.mProvider = ara::crypto::ipc::crypto_providers::WOLFCRYPT_PROVIDER;

        auto id = mKsp.InsertCryptoObject(contentProps, privKeyBuf.data(), privKeyBuf.size());
        if (!id)
        {
            CLOG_ERROR("private key insert failed: %s", id.Error().Message().data());
            return static_cast<ara::crypto::CryptoErrc>(id.Error().Value());
        }
        outIdPriv = *id;
    }
    {
        keystore::IKeyStorageProvider::CryptoMaterialContentPropertiesType contentProps;
        contentProps.mObjectUid = {outGeneratorId, outVersion};
        contentProps.mAlgId = iAlgId;
        contentProps.mObjectSize = oKeyActualSz2;
        contentProps.mContentAllowedUsage = iAllowedUsageFlags;
        contentProps.mObjectType = ara::crypto::CryptoObjectType::kPublicKey;
        contentProps.mIsSession = isSession;
        contentProps.mIsExportable = isExportable;
        contentProps.mProvider = ara::crypto::ipc::crypto_providers::WOLFCRYPT_PROVIDER;

        auto id = mKsp.InsertCryptoObject(contentProps, pubKeyBuf.data(), pubKeyBuf.size());
        if (!id)
        {
            CLOG_ERROR("public key insert failed: %s", id.Error().Message().data());
            return static_cast<ara::crypto::CryptoErrc>(id.Error().Value());
        }
        outIdPub = *id;
    }

    return ara::crypto::CryptoErrc::kNoError;
}

ara::crypto::CryptoErrc
CryptoProviderImpl::curve25519GenerateKeyPair(const std::size_t iSize,
                                              const std::uint64_t iAlgId,
                                              const std::uint32_t iAllowedUsageFlags,
                                              bool isSession,
                                              bool isExportable,
                                              std::uint32_t& outIdPriv,
                                              std::uint32_t& outIdPub,
                                              ara::crypto::Uuid& outGeneratorId,
                                              std::size_t& oKeyActualSz1,
                                              std::size_t& oKeyActualSz2,
                                              std::uint64_t& outVersion) noexcept
{
    std::vector<std::uint8_t> aPrivKey{};
    aPrivKey.resize(iSize);

    std::vector<std::uint8_t> aPubKey{};
    aPubKey.resize(iSize);

    curve25519_key key;
    int rc = wc_curve25519_init(&key);
    if (rc < 0)
    {
        LOG_WC_ERROR("wc_curve25519_init", rc);
        return ara::crypto::CryptoErrc::kRuntimeFault;
    }
    DeferCleanup<curve25519_key*> keyCleaner{wc_curve25519_free, &key};

    {
        std::unique_lock<std::mutex> l{RngImpl::mGlobalRngMutex};
        rc = wc_curve25519_make_key(RngImpl::mGlobalRng.get(), static_cast<int>(iSize), &key);
    }
    if (rc < 0)
    {
        LOG_WC_ERROR("wc_curve25519_make_key", rc);
        return ara::crypto::CryptoErrc::kRuntimeFault;
    }

    auto privKeyLen = static_cast<word32>(iSize);
    rc = wc_curve25519_export_private_raw_ex(&key,
                                             aPrivKey.data(),
                                             &privKeyLen,
                                             EC25519_LITTLE_ENDIAN);
    if (rc < 0)
    {
        LOG_WC_ERROR("wc_curve25519_export_private_raw", rc);
        return ara::crypto::CryptoErrc::kRuntimeFault;
    }

    auto pubKeyLen = static_cast<word32>(iSize);
    rc = wc_curve25519_export_public_ex(&key, aPubKey.data(), &pubKeyLen, EC25519_LITTLE_ENDIAN);
    if (rc < 0)
    {
        LOG_WC_ERROR("wc_curve25519_export_public", rc);
        return ara::crypto::CryptoErrc::kRuntimeFault;
    }

    oKeyActualSz1 = privKeyLen;
    oKeyActualSz2 = pubKeyLen;

    outGeneratorId = providers::wolfcrypt_provider::Globals::Get().GeneratorUID();
    outVersion = providers::wolfcrypt_provider::Globals::Get().NextVersion();

    {
        keystore::IKeyStorageProvider::CryptoMaterialContentPropertiesType contentProps;
        contentProps.mObjectUid = {outGeneratorId, outVersion};
        contentProps.mAlgId = iAlgId;
        contentProps.mObjectSize = oKeyActualSz1;
        contentProps.mContentAllowedUsage = iAllowedUsageFlags;
        contentProps.mObjectType = ara::crypto::CryptoObjectType::kPrivateKey;
        contentProps.mIsSession = isSession;
        contentProps.mIsExportable = isExportable;
        contentProps.mProvider = ara::crypto::ipc::crypto_providers::WOLFCRYPT_PROVIDER;

        auto id = mKsp.InsertCryptoObject(contentProps, aPrivKey.data(), oKeyActualSz1);
        if (!id)
        {
            CLOG_ERROR("private key insert failed: %s", id.Error().Message().data());
            return static_cast<ara::crypto::CryptoErrc>(id.Error().Value());
        }
        outIdPriv = *id;
    }

    {
        keystore::IKeyStorageProvider::CryptoMaterialContentPropertiesType contentProps;
        contentProps.mObjectUid = {outGeneratorId, outVersion};
        contentProps.mAlgId = iAlgId;
        contentProps.mObjectSize = oKeyActualSz2;
        contentProps.mContentAllowedUsage = iAllowedUsageFlags;
        contentProps.mObjectType = ara::crypto::CryptoObjectType::kPublicKey;
        contentProps.mIsSession = isSession;
        contentProps.mIsExportable = isExportable;
        contentProps.mProvider = ara::crypto::ipc::crypto_providers::WOLFCRYPT_PROVIDER;

        auto id = mKsp.InsertCryptoObject(contentProps, aPubKey.data(), oKeyActualSz2);
        if (!id)
        {
            CLOG_ERROR("public key insert failed: %s", id.Error().Message().data());
            return static_cast<ara::crypto::CryptoErrc>(id.Error().Value());
        }
        outIdPub = *id;
    }

    return ara::crypto::CryptoErrc::kNoError;
}

ara::crypto::CryptoErrc
CryptoProviderImpl::ed25519GenerateKeyPair(const std::size_t iSize,
                                           const std::uint64_t iAlgId,
                                           const std::uint32_t iAllowedUsageFlags,
                                           bool isSession,
                                           bool isExportable,
                                           std::uint32_t& outIdPriv,
                                           std::uint32_t& outIdPub,
                                           ara::crypto::Uuid& outGeneratorId,
                                           std::size_t& oKeyActualSz1,
                                           std::size_t& oKeyActualSz2,
                                           std::uint64_t& outVersion) noexcept
{
    ed25519_key key;
    int rc = wc_ed25519_init(&key);
    if (rc < 0)
    {
        LOG_WC_ERROR("wc_ed25519_init", rc);
        return ara::crypto::CryptoErrc::kRuntimeFault;
    }
    DeferCleanup<ed25519_key*> keyCleaner{wc_ed25519_free, &key};

    {
        std::unique_lock<std::mutex> l{RngImpl::mGlobalRngMutex};
        rc = wc_ed25519_make_key(RngImpl::mGlobalRng.get(), static_cast<int>(iSize), &key);
    }
    if (rc < 0)
    {
        LOG_WC_ERROR("wc_ed25519_make_key", rc);
        return ara::crypto::CryptoErrc::kRuntimeFault;
    }

    std::uint32_t aPrivKeySize = static_cast<std::uint32_t>(ED25519_PRV_KEY_SIZE);

    std::vector<std::uint8_t> aPrivKey{};
    aPrivKey.resize(static_cast<std::size_t>(aPrivKeySize));

    rc = wc_ed25519_export_private(&key, aPrivKey.data(), &aPrivKeySize);
    if (rc < 0)
    {
        LOG_WC_ERROR("wc_ed25519_export_private", rc);
        return ara::crypto::CryptoErrc::kRuntimeFault;
    }

    std::uint32_t aPubKeySize = static_cast<std::uint32_t>(ED25519_PRV_KEY_SIZE);

    std::vector<std::uint8_t> aPubKey{};
    aPubKey.resize(static_cast<std::size_t>(aPubKeySize));

    rc = wc_ed25519_export_public(&key, aPubKey.data(), &aPubKeySize);
    if (rc < 0)
    {
        LOG_WC_ERROR("wc_ed25519_export_public", rc);
        return ara::crypto::CryptoErrc::kRuntimeFault;
    }

    outGeneratorId = providers::wolfcrypt_provider::Globals::Get().GeneratorUID();
    outVersion = providers::wolfcrypt_provider::Globals::Get().NextVersion();

    oKeyActualSz1 = aPrivKeySize;
    oKeyActualSz2 = aPubKeySize;

    {
        keystore::IKeyStorageProvider::CryptoMaterialContentPropertiesType contentProps;
        contentProps.mObjectUid = {outGeneratorId, outVersion};
        contentProps.mAlgId = iAlgId;
        contentProps.mObjectSize = oKeyActualSz1;
        contentProps.mContentAllowedUsage = iAllowedUsageFlags;
        contentProps.mObjectType = ara::crypto::CryptoObjectType::kPrivateKey;
        contentProps.mIsSession = isSession;
        contentProps.mIsExportable = isExportable;
        contentProps.mProvider = ara::crypto::ipc::crypto_providers::WOLFCRYPT_PROVIDER;

        auto id = mKsp.InsertCryptoObject(contentProps, aPrivKey.data(), oKeyActualSz1);
        if (!id)
        {
            CLOG_ERROR("private key insert failed: %s", id.Error().Message().data());
            return static_cast<ara::crypto::CryptoErrc>(id.Error().Value());
        }
        outIdPriv = *id;
    }

    {
        keystore::IKeyStorageProvider::CryptoMaterialContentPropertiesType contentProps;
        contentProps.mObjectUid = {outGeneratorId, outVersion};
        contentProps.mAlgId = iAlgId;
        contentProps.mObjectSize = oKeyActualSz2;
        contentProps.mContentAllowedUsage = iAllowedUsageFlags;
        contentProps.mObjectType = ara::crypto::CryptoObjectType::kPublicKey;
        contentProps.mIsSession = isSession;
        contentProps.mIsExportable = isExportable;
        contentProps.mProvider = ara::crypto::ipc::crypto_providers::WOLFCRYPT_PROVIDER;

        auto id = mKsp.InsertCryptoObject(contentProps, aPubKey.data(), oKeyActualSz2);
        if (!id)
        {
            CLOG_ERROR("public key insert failed: %s", id.Error().Message().data());
            return static_cast<ara::crypto::CryptoErrc>(id.Error().Value());
        }
        outIdPub = *id;
    }

    return ara::crypto::CryptoErrc::kNoError;
}

ara::crypto::CryptoErrc
CryptoProviderImpl::ecdsaP256GenerateKeyPair(const std::size_t keySize,
                                             const std::uint64_t algId,
                                             const std::uint32_t allowedUsageFlags,
                                             bool isSession,
                                             bool isExportable,
                                             std::uint32_t& privKeyId,
                                             std::uint32_t& pubKeyId,
                                             ara::crypto::Uuid& outGeneratorId,
                                             std::size_t& privKeySize,
                                             std::size_t& pubKeySize,
                                             std::uint64_t& outVersion) noexcept
{
    ecc_key key;
    int rc = wc_ecc_init(&key);
    if (rc < 0)
    {
        LOG_WC_ERROR("wc_ecc_init", rc);
        return ara::crypto::CryptoErrc::kRuntimeFault;
    }
    DeferCleanup<ecc_key*> keyCleaner(wc_ecc_free, &key);

    {
        std::unique_lock<std::mutex> l{RngImpl::mGlobalRngMutex};
        rc = wc_ecc_make_key_ex(RngImpl::mGlobalRng.get(),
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

    // pubKey = qx+qy
    const std::size_t rawPubKeyLen = 2U * kEcdsaP256CurveSize;
    std::array<byte, rawPubKeyLen> rawPubKey{};
    word32 qxLen = static_cast<word32>(kEcdsaP256CurveSize);
    byte* qx = rawPubKey.data();
    word32 qyLen = static_cast<word32>(kEcdsaP256CurveSize);
    byte* qy = rawPubKey.data() + kEcdsaP256CurveSize;

    // priv key = d
    const word32 rawPrivKeyLen = kEcdsaP256CurveSize;
    std::array<byte, rawPrivKeyLen> rawPrivKey{};
    word32 dLen = rawPrivKeyLen;
    byte* d = rawPrivKey.data();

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
        CLOG_INFO("keySize=%zu, qxLen = %d, qyLen=%d, dLen=%d", keySize, qxLen, qyLen, dLen);
    }

    outGeneratorId = providers::wolfcrypt_provider::Globals::Get().GeneratorUID();
    outVersion = providers::wolfcrypt_provider::Globals::Get().NextVersion();

    privKeySize = rawPrivKeyLen;
    pubKeySize = rawPubKeyLen;

    {
        keystore::IKeyStorageProvider::CryptoMaterialContentPropertiesType contentProps;
        contentProps.mObjectUid = {outGeneratorId, outVersion};
        contentProps.mAlgId = algId;
        contentProps.mObjectSize = privKeySize;
        contentProps.mContentAllowedUsage = allowedUsageFlags;
        contentProps.mObjectType = ara::crypto::CryptoObjectType::kPrivateKey;
        contentProps.mIsSession = isSession;
        contentProps.mIsExportable = isExportable;
        contentProps.mProvider = ara::crypto::ipc::crypto_providers::WOLFCRYPT_PROVIDER;

        auto id = mKsp.InsertCryptoObject(contentProps, rawPrivKey.data(), privKeySize);
        if (!id)
        {
            CLOG_ERROR("private key insert failed: %s", id.Error().Message().data());
            return static_cast<ara::crypto::CryptoErrc>(id.Error().Value());
        }
        privKeyId = *id;
    }

    {
        keystore::IKeyStorageProvider::CryptoMaterialContentPropertiesType contentProps;
        contentProps.mObjectUid = {outGeneratorId, outVersion};
        contentProps.mAlgId = algId;
        contentProps.mObjectSize = pubKeySize;
        contentProps.mContentAllowedUsage = allowedUsageFlags;
        contentProps.mObjectType = ara::crypto::CryptoObjectType::kPublicKey;
        contentProps.mIsSession = isSession;
        contentProps.mIsExportable = isExportable;
        contentProps.mProvider = ara::crypto::ipc::crypto_providers::WOLFCRYPT_PROVIDER;

        auto id = mKsp.InsertCryptoObject(contentProps, rawPubKey.data(), pubKeySize);
        if (!id)
        {
            CLOG_ERROR("public key insert failed: %s", id.Error().Message().data());
            return static_cast<ara::crypto::CryptoErrc>(id.Error().Value());
        }
        pubKeyId = *id;
    }

    return ara::crypto::CryptoErrc::kNoError;
}

ara::crypto::CryptoErrc
CryptoProviderImpl::GenerateSeed(size_t iSize,
                                 ara::crypto::CryptoAlgId iAlgId,
                                 ara::crypto::AllowedUsageFlags iAllowedUsageFlags,
                                 bool isSession,
                                 bool isExportable,
                                 ara::crypto::cryp::CryptoObject::COIdentifier& coid) noexcept
{
    std::vector<std::uint8_t> out{};
    out.resize(iSize);

    int rc = 0;

    {
        std::unique_lock<std::mutex> l{RngImpl::mGlobalRngMutex};
        rc =
            wc_RNG_GenerateBlock(RngImpl::mGlobalRng.get(), out.data(), static_cast<word32>(iSize));
    }
    if (rc < 0)
    {
        LOG_WC_ERROR("wc_RNG_GenerateBlock", rc);
        return ara::crypto::CryptoErrc::kRuntimeFault;
    }

    coid.mCouid.mGeneratorUid = providers::wolfcrypt_provider::Globals::Get().GeneratorUID();
    coid.mCouid.mVersionStamp = providers::wolfcrypt_provider::Globals::Get().NextVersion();

    keystore::IKeyStorageProvider::CryptoMaterialContentPropertiesType contentProps;
    contentProps.mObjectUid = coid.mCouid;
    contentProps.mAlgId = iAlgId;
    contentProps.mObjectSize = iSize;
    contentProps.mContentAllowedUsage = iAllowedUsageFlags;
    contentProps.mObjectType = ara::crypto::CryptoObjectType::kSecretSeed;
    contentProps.mIsSession = isSession;
    contentProps.mIsExportable = isExportable;
    contentProps.mProvider = ara::crypto::ipc::crypto_providers::WOLFCRYPT_PROVIDER;

    auto id = mKsp.InsertCryptoObject(contentProps, out.data(), iSize);
    if (!id)
    {
        CLOG_ERROR("insert failed: %s", id.Error().Message().data());
        return static_cast<ara::crypto::CryptoErrc>(id.Error().Value());
    }

    coid.mHandleId = *id;

    CLOG_INFO("SeedID = %d", coid.mHandleId);

    return ara::crypto::CryptoErrc::kNoError;
}

ara::crypto::CryptoErrc CryptoProviderImpl::GenerateSignature(const std::uint8_t* in,
                                                              const size_t inSize,
                                                              std::uint64_t iSignAlg,
                                                              std::uint32_t& outId) noexcept
{
    auto outGeneratorId = providers::wolfcrypt_provider::Globals::Get().GeneratorUID();
    auto outVersion = providers::wolfcrypt_provider::Globals::Get().NextVersion();

    keystore::IKeyStorageProvider::CryptoMaterialContentPropertiesType contentProps;
    contentProps.mObjectUid = {outGeneratorId, outVersion};
    contentProps.mAlgId = iSignAlg;
    contentProps.mObjectSize = inSize;
    contentProps.mContentAllowedUsage = ara::crypto::kAllowPrototypedOnly;
    contentProps.mObjectType = ara::crypto::CryptoObjectType::kSignature;
    contentProps.mIsSession = true;
    contentProps.mIsExportable = true;
    contentProps.mProvider = ara::crypto::ipc::crypto_providers::WOLFCRYPT_PROVIDER;

    auto id = mKsp.InsertCryptoObject(contentProps, in, inSize);
    if (!id)
    {
        CLOG_ERROR("insert failed: %s", id.Error().Message().data());
        return static_cast<ara::crypto::CryptoErrc>(id.Error().Value());
    }

    outId = *id;

    return ara::crypto::CryptoErrc::kNoError;
}

ara::crypto::CryptoErrc
CryptoProviderImpl::CreateHashDigest(const std::uint64_t algId,
                                     ara::crypto::ReadOnlyMemRegion value,
                                     ara::crypto::cryp::CryptoObject::COIdentifier& coid) noexcept
{
    coid.mCouid.mGeneratorUid = providers::wolfcrypt_provider::Globals::Get().GeneratorUID();
    coid.mCouid.mVersionStamp = providers::wolfcrypt_provider::Globals::Get().NextVersion();

    keystore::IKeyStorageProvider::CryptoMaterialContentPropertiesType contentProps;
    contentProps.mObjectUid = coid.mCouid;
    contentProps.mAlgId = algId;
    contentProps.mObjectSize = value.size();
    contentProps.mContentAllowedUsage = ara::crypto::kAllowPrototypedOnly;
    contentProps.mObjectType = ara::crypto::CryptoObjectType::kSignature;
    contentProps.mIsSession = true;
    contentProps.mIsExportable = true;
    contentProps.mProvider = ara::crypto::ipc::crypto_providers::WOLFCRYPT_PROVIDER;

    auto id = mKsp.InsertCryptoObject(contentProps, value.data(), value.size());
    if (!id)
    {
        CLOG_ERROR("insert failed: %s", id.Error().Message().data());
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
    auto ioiHandle =
        mKsp.AllocVolatileContainer(ara::crypto::ipc::crypto_providers::WOLFCRYPT_PROVIDER,
                                    capacity);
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
    auto pubKeyIdFomKsp = mKsp.FindPublicKey(privKeyId);
    if (!pubKeyIdFomKsp)
    {
        CLOG_ERROR("FindPublicKey failed: %s", pubKeyIdFomKsp.Error().Message().data());
        return {};
    }

    auto pubKeyContentPropsFromKsp = mKsp.GetCryptoObjectContentProps(*pubKeyIdFomKsp);
    if (!pubKeyContentPropsFromKsp)
    {
        CLOG_ERROR("public key GetCryptoObjectContentProps failed: %s",
                   pubKeyContentPropsFromKsp.Error().Message().data());
        return ara::core::Result<void>::FromError(pubKeyContentPropsFromKsp.Error());
    }

    auto resIncrementRef = mKsp.IncrementRefCountCryptoObject(*pubKeyIdFomKsp);
    if (!resIncrementRef)
    {
        CLOG_ERROR("IncrementRefCountCryptoObject: %s", resIncrementRef.Error().Message().data());
        return ara::core::Result<void>::FromError(resIncrementRef.Error());
    }

    pubKeyContentProps = *pubKeyContentPropsFromKsp;
    pubKeyId = *pubKeyIdFomKsp;

    return {};
}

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
    auto ioiData = keystore::IOInterfaceHandleType{};
    ioiData.Id = ioiHandle;
    ioiData.RuntimeVersion = ioiVersion;
    ioiData.InstanceHandle = coHandle;

    auto loadRes = mKsp.LoadFromIOInterface(ioiData, expectedType);
    if (!loadRes)
    {
        return ara::core::Result<void>::FromError(loadRes.Error());
    }

    instanceHandle = *loadRes;

    CLOG_INFO("new instance handle = %u", instanceHandle);

    auto instanceContentProps = mKsp.GetCryptoObjectContentProps(instanceHandle);
    if (!instanceContentProps)
    {
        return ara::core::Result<void>::FromError(instanceContentProps.Error());
    }

    hasPublicKey = false;

    if (instanceContentProps->mObjectType == ara::crypto::CryptoObjectType::kPrivateKey)
    {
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

ara::core::Result<void> CryptoProviderImpl::ImportSecuredObject(
    ara::crypto::IOIHandle& ioiHandle,
    ara::crypto::IOIVersion& ioiVersion,
    const ara::crypto::CryptoObjectType expectedObject,
    const std::uint64_t symmetricWrapperCtxId,
    ara::crypto::ReadOnlyMemRegion data,
    bool& isExportable,
    bool& isSession,
    ara::crypto::keys::KeySlotContentProps& contentProps) const noexcept
{
    auto wrapperData = datastore::GetInstance().KeyWrapper.Get(symmetricWrapperCtxId);
    if (!wrapperData)
    {
        return ara::core::Result<void>::FromError(ara::crypto::CryptoErrc::kIncompleteArgState);
    }

    auto kekContentProps = mKsp.GetCryptoObjectContentProps(wrapperData->Get().KeyId);
    if (!kekContentProps)
    {
        return ara::core::Result<void>::FromError(kekContentProps.Error());
    }
    if ((kekContentProps->mContentAllowedUsage & ara::crypto::kAllowKeyImporting) == 0U)
    {
        CLOG_ERROR("provided KEK does not allow key importing");
        return ara::core::Result<void>::FromError(ara::crypto::CryptoErrc::kIncompatibleObject);
    }

    KeyWrapperImpl keyWrapper{wrapperData, mKsp};

    CLOG_INFO("wrapped data: %zu %s", data.size(), api::utils::bytes::toHex(data).c_str());

    size_t unwrappedDataSize = data.size() + std::size_t(KEYWRAP_BLOCK_SIZE);

    std::vector<std::uint8_t> unwrappedData{};
    unwrappedData.resize(unwrappedDataSize);

    if (keyWrapper.UnwrapData(data.data(), data.size(), unwrappedData.data(), unwrappedDataSize) !=
        ara::crypto::CryptoErrc::kNoError)
    {
        return ara::core::Result<void>::FromError(ara::crypto::CryptoErrc::kUnexpectedValue);
    }

    CLOG_INFO("unwrapped data: %zu %s",
              unwrappedDataSize,
              api::utils::bytes::toHex(unwrappedData.data(), unwrappedDataSize).c_str());

    keystore::IOInterfaceHandleType ioi;
    ioi.Id = ioiHandle;
    ioi.RuntimeVersion = ioiVersion;

    auto serialized = ara::crypto::ReadOnlyMemRegion{unwrappedData.data(), unwrappedDataSize};
    auto importRes = mKsp.ImportToIOInterface(ioi, serialized, expectedObject, isExportable);
    if (!importRes)
    {
        return ara::core::Result<void>::FromError(importRes.Error());
    }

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

ara::core::Result<void> CryptoProviderImpl::ExportSecuredObjectFromIOI(
    const ara::crypto::IOIHandle ioiHandle,
    const ara::crypto::IOIVersion ioiVersion,
    const std::uint64_t symmetricWrapperCtxId,
    std::uint8_t* out,
    std::size_t& outSize,
    ara::crypto::Serializable::FormatId formatId) const noexcept
{
    static_cast<void>(ioiHandle);
    static_cast<void>(ioiVersion);
    static_cast<void>(symmetricWrapperCtxId);
    static_cast<void>(out);
    static_cast<void>(outSize);
    static_cast<void>(formatId);

    return ara::core::Result<void>::FromError(ara::crypto::CryptoErrc::kUnsupported);
}

ara::core::Result<void> CryptoProviderImpl::ExportSecuredObjectFromCO(
    const ara::crypto::CryptoObjectHandle coHandle,
    const std::uint64_t symmetricWrapperCtxId,
    std::uint8_t* out,
    std::size_t& outSize,
    ara::crypto::Serializable::FormatId formatId) const noexcept
{
    auto wrapperData = datastore::GetInstance().KeyWrapper.Get(symmetricWrapperCtxId);
    if (!wrapperData)
    {
        return ara::core::Result<void>::FromError(ara::crypto::CryptoErrc::kIncompleteArgState);
    }

    auto kekContentProps = mKsp.GetCryptoObjectContentProps(wrapperData->Get().KeyId);
    if (!kekContentProps)
    {
        return ara::core::Result<void>::FromError(kekContentProps.Error());
    }
    if ((kekContentProps->mContentAllowedUsage & ara::crypto::kAllowKeyExporting) == 0U)
    {
        CLOG_ERROR("provided KEK does not allow key exporting");
        return ara::core::Result<void>::FromError(ara::crypto::CryptoErrc::kIncompatibleObject);
    }

    auto exportRes = mKsp.ExportCryptoObject(coHandle, formatId);
    if (!exportRes)
    {
        return ara::core::Result<void>::FromError(exportRes.Error());
    }

    auto encodedBuf = std::move(exportRes).Value();

    CLOG_INFO("encoded: %zu %s", encodedBuf.size(), api::utils::bytes::toHex(encodedBuf).c_str());

    if ((encodedBuf.size() % 8U) != 0U)
    {
        // add padding for aes wrap
        const size_t paddingSize = 8U - encodedBuf.size() % 8U;
        const auto paddingStart = encodedBuf.size();
        encodedBuf.resize(encodedBuf.size() + paddingSize);
        static_cast<void>(std::memset(encodedBuf.data() + paddingStart, 0, paddingSize));

        CLOG_INFO("added %zu bytes of padding", paddingSize);
    }

    KeyWrapperImpl keyWrapper{wrapperData, mKsp};

    // clang-format off
    // RULECHECKER_comment(2, 4, check_reinterpret_cast, "Required because WrapData() needs uint8_t* but encodedBuf.data() is ara::core::Byte*", true)
    // clang-format on
    if (keyWrapper.WrapData(reinterpret_cast<const uint8_t*>(encodedBuf.data()),
                            encodedBuf.size(),
                            out,
                            outSize) != ara::crypto::CryptoErrc::kNoError)
    {
        return ara::core::Result<void>::FromError(ara::crypto::CryptoErrc::kRuntimeFault);
    }

    CLOG_INFO("outSize=%zu", outSize);

    return {};
}

ara::core::Result<void> CryptoProviderImpl::ImportPublicObject(
    keystore::IOInterfaceHandleType& ioi,
    const ara::crypto::CryptoObjectType expectedObject,
    const std::uint8_t* data,
    const std::size_t dataSize,
    bool& isSession,
    bool& isExportable,
    ara::crypto::keys::KeySlotContentProps& contentProps) const noexcept
{
    auto ret = mKsp.ImportToIOInterface(ioi, {data, dataSize}, expectedObject, isExportable);
    if (!ret)
    {
        CLOG_ERROR("import failed: %s", ret.Error().Message().data());
        return ara::core::Result<void>::FromError(ret.Error());
    }

    auto ioiContentProps = mKsp.GetIOInterfaceContentProps(ioi);
    if (!ioiContentProps)
    {
        CLOG_ERROR("could not get ioi content props: %s", ioiContentProps.Error().Message().data());
        return ara::core::Result<void>::FromError(ioiContentProps.Error());
    }

    contentProps = ioiContentProps.Value();

    isExportable = ioiContentProps->mIsExportable;
    isSession = ioiContentProps->mIsSession;

    return {};
}

ara::core::Result<void>
CryptoProviderImpl::ExportPublicObject(const keystore::IOInterfaceHandleType& ioiHandle,
                                       const ara::crypto::Serializable::FormatId formatId,
                                       std::uint8_t* out,
                                       std::size_t& outSize) const noexcept
{
    auto ret = mKsp.ExportFromIOInterface(ioiHandle, formatId);
    if (!ret)
    {
        CLOG_ERROR("Export failed: %s", ret.Error().Message().data());
        return ara::core::Result<void>::FromError(ret.Error());
    }

    const ara::core::Span<uint8_t> outBuf{out, outSize};
    auto copyRes = ara::crypto::util::safemem::Copy(outBuf, *ret, ret->size());
    if (!copyRes)
    {
        CLOG_ERROR("failed to copy");
        return ara::core::Result<void>::FromError(copyRes.Error());
    }
    outSize = ret->size();

    return {};
}

ara::core::Result<void>
CryptoProviderImpl::SHELoadKey(ara::crypto::IOIHandle& ioiHandle,
                               ara::crypto::IOIVersion& ioiVersion,
                               const ara::crypto::CryptoObjectType expectedObject,
                               const std::uint64_t symmetricWrapperCtxId,
                               bool& isExportable,
                               bool& isSession,
                               const std::uint8_t* data,
                               const std::size_t dataSize,
                               ara::crypto::keys::KeySlotContentProps& contentProps,
                               std::uint8_t* out,
                               std::size_t& outSize) const noexcept
{
    static_cast<void>(expectedObject); // static_cast added to avoid SCA warnings (unused_parameter)

    keystore::IOInterfaceHandleType ioi;
    ioi.Id = ioiHandle;
    ioi.RuntimeVersion = ioiVersion;

    CLOG_INFO("SHE_LOAD_KEY begin");

    keystore::IKeyStorageProvider::CryptoMaterialContentPropertiesType kspContentProps;
    SHEImpl she{mKsp};
    auto res =
        she.Update({data, dataSize}, symmetricWrapperCtxId, ioi, {out, outSize}, kspContentProps);
    if (!res)
    {
        CLOG_ERROR("SHE update failed: %s", res.Error().Message().data());
        return res;
    }

    CLOG_INFO("SHE_LOAD_KEY end");

    outSize = 48U;

    ioiHandle = ioi.Id;
    ioiVersion = ioi.RuntimeVersion;

    contentProps = kspContentProps;
    isExportable = kspContentProps.mIsExportable;
    isSession = kspContentProps.mIsSession;

    return {};
}

} // namespace wolfcrypt_provider
} // namespace providers
} // namespace crypto
} // namespace svc
