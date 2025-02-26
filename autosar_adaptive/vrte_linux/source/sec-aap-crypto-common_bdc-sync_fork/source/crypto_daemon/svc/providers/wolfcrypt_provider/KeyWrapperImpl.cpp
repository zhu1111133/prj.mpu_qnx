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
                               keystore::IKeyStorageProvider& ksp):
    KeyWrapper(),
    mKsp{ksp},
    mDataWrapper{dataWrapper}
{
    auto keyId = mDataWrapper->Get().KeyId;
    if (keyId != 0U)
    {
        static_cast<void>(svc::crypto::util::ksp::ExtendKeyLifetime(mKsp, 0U, keyId));
    }
}

KeyWrapperImpl::~KeyWrapperImpl()
{
    static_cast<void>(mKsp.DecrementRefCountCryptoObject(mDataWrapper->Get().KeyId));
}

ara::crypto::CryptoErrc KeyWrapperImpl::SetKey(std::uint32_t id)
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

    auto res = svc::crypto::util::ksp::ExtendKeyLifetime(mKsp, mDataWrapper->Get().KeyId, id);
    if (!res)
    {
        CLOG_ERROR("failed to extend lifetime for %u: %s", id, res.Error().Message().data());
        return static_cast<ara::crypto::CryptoErrc>(res.Error().Value());
    }
    mDataWrapper->SetKey(id);
    return ara::crypto::CryptoErrc::kNoError;
}

ara::crypto::CryptoErrc
KeyWrapperImpl::WrapKeyMaterial(std::uint32_t objId, std::uint8_t* out, size_t& outSize)
{
    auto key = mKsp.GetCryptoObjectData(objId);
    if (!key)
    {
        CLOG_ERROR("invalid key id");
        return ara::crypto::CryptoErrc::kRuntimeFault;
    }

    auto sharedData = mDataWrapper->Get();

    // For test only purpose if no Symmetric key has been set
    // use the Default Symmetric key (000102030405060708090A0B0C0D0E0F) which is preloaded
    // into container during startup
    auto kek = mKsp.GetCryptoObjectData(sharedData.KeyId);
    if (!kek)
    {
        CLOG_ERROR("invalid key id");
        return static_cast<ara::crypto::CryptoErrc>(kek.Error().Value());
    }

    auto keySzWithPadding = key->size();

    // Padding
    while (keySzWithPadding % static_cast<size_t>(KEYWRAP_BLOCK_SIZE) != 0U)
    {
        ++keySzWithPadding;
    }

    std::vector<uint8_t> paddedKey;
    paddedKey.assign(key->data(), key->data() + key->size());

    const auto paddingCount = keySzWithPadding - key->size();
    for (size_t i = 0U; i < paddingCount; ++i)
    {
        paddedKey.push_back(0U);
    }

    int rc = wc_AesKeyWrap(kek->data(),
                           static_cast<word32>(kek->size()),
                           paddedKey.data(),
                           static_cast<word32>(paddedKey.size()),
                           out,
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

ara::crypto::CryptoErrc KeyWrapperImpl::UnwrapSeed(const std::uint8_t* in,
                                                   size_t inSize,
                                                   std::uint64_t algId,
                                                   std::uint32_t allowedUsage,
                                                   std::uint32_t& keyId,
                                                   ara::crypto::Guid& generator,
                                                   std::size_t& keyActualSize,
                                                   std::uint64_t& version)
{
    auto sharedData = mDataWrapper->Get();

    auto kek = mKsp.GetCryptoObjectData(sharedData.KeyId);
    if (!kek)
    {
        CLOG_ERROR("invalid key id");
        return static_cast<ara::crypto::CryptoErrc>(kek.Error().Value());
    }

    // Set initial size for outSize
    keyActualSize = inSize;
    CLOG_INFO("keyActualSize = %zu", keyActualSize);

    std::vector<uint8_t> unwrapedKey;
    unwrapedKey.resize(keyActualSize);

    int rc = wc_AesKeyUnWrap(kek->data(),
                             static_cast<word32>(kek->size()),
                             in,
                             static_cast<word32>(inSize),
                             unwrapedKey.data(),
                             static_cast<word32>(unwrapedKey.size()),
                             nullptr);
    if (rc < 0)
    {
        LOG_WC_ERROR("wc_AesKeyUnWrap", rc);
        return ara::crypto::CryptoErrc::kRuntimeFault;
    }

    // Check if any padding was done for key Wrap, value to check is 0x00
    std::uint8_t* unwrappedKeyBuf = unwrapedKey.data();
    for (keyActualSize = static_cast<size_t>(rc); keyActualSize != 0U; --keyActualSize)
    {
        if (unwrappedKeyBuf[keyActualSize - 1U] != 0x00U)
        {
            break;
        }
    }

    unwrapedKey.resize(keyActualSize);

    CLOG_INFO("unwrapped keyActualSize = %zu", keyActualSize);

    generator = Globals::Get().GeneratorUID();
    version = Globals::Get().NextVersion();

    keystore::IKeyStorageProvider::CryptoMaterialContentPropertiesType contentProps;
    contentProps.mObjectUid = {generator, version};
    contentProps.mAlgId = algId;
    contentProps.mObjectSize = unwrapedKey.size();
    contentProps.mContentAllowedUsage = allowedUsage;
    contentProps.mObjectType = ara::crypto::CryptoObjectType::kSecretSeed;
    contentProps.mIsSession = true;
    contentProps.mIsExportable = true;
    contentProps.mProvider = ara::crypto::ipc::crypto_providers::WOLFCRYPT_PROVIDER;

    auto id = mKsp.InsertCryptoObject(contentProps, unwrapedKey.data(), unwrapedKey.size());
    if (!id)
    {
        CLOG_ERROR("insert failed: %s", id.Error().Message().data());
        return static_cast<ara::crypto::CryptoErrc>(id.Error().Value());
    }

    keyId = *id;

    return ara::crypto::CryptoErrc::kNoError;
}

ara::crypto::CryptoErrc KeyWrapperImpl::UnwrapKey(const std::uint8_t* in,
                                                  size_t inSize,
                                                  std::uint64_t algId,
                                                  std::uint32_t allowedUsage,
                                                  std::uint32_t& keyId1,
                                                  std::uint32_t& keyId2,
                                                  ara::crypto::Guid& generator,
                                                  std::size_t& keyActualSize1,
                                                  std::size_t& keyActualSize2,
                                                  std::uint64_t& version)
{
    static_cast<void>(keyActualSize2); // static_cast added to avoid SCA warnings (unused_parameter)

    auto sharedData = mDataWrapper->Get();

    auto kek = mKsp.GetCryptoObjectData(sharedData.KeyId);
    if (!kek)
    {
        CLOG_ERROR("invalid key id");
        return static_cast<ara::crypto::CryptoErrc>(kek.Error().Value());
    }

    // Set initial size for outSize
    keyActualSize1 = inSize;
    CLOG_INFO("outSize = %zu", keyActualSize1);

    std::vector<uint8_t> aUnwrappKey;
    aUnwrappKey.resize(keyActualSize1);

    int rc = wc_AesKeyUnWrap(kek->data(),
                             static_cast<word32>(kek->size()),
                             in,
                             static_cast<word32>(inSize),
                             aUnwrappKey.data(),
                             static_cast<word32>(aUnwrappKey.size()),
                             nullptr);
    if (rc < 0)
    {
        LOG_WC_ERROR("wc_AesKeyUnWrap", rc);
        return ara::crypto::CryptoErrc::kRuntimeFault;
    }

    // Check if any padding was done for key Wrap, value to check is 0x00
    std::uint8_t* keyBuf = aUnwrappKey.data();
    int i = rc - 1;
    for (; i != 0; --i)
    {
        if (keyBuf[i] != 0x00U)
        {
            break;
        }
    }
    keyActualSize1 = static_cast<size_t>(rc);

    aUnwrappKey.resize(keyActualSize1);

    generator = Globals::Get().GeneratorUID();
    version = Globals::Get().NextVersion();

    keystore::IKeyStorageProvider::CryptoMaterialContentPropertiesType contentProps;
    contentProps.mObjectUid = {generator, version};
    contentProps.mAlgId = algId;
    contentProps.mObjectSize = aUnwrappKey.size();
    contentProps.mContentAllowedUsage = allowedUsage;
    contentProps.mObjectType = ara::crypto::CryptoObjectType::kUndefined;
    contentProps.mIsSession = true;
    contentProps.mIsExportable = true;
    contentProps.mProvider = ara::crypto::ipc::crypto_providers::WOLFCRYPT_PROVIDER;

    auto id = mKsp.InsertCryptoObject(contentProps, aUnwrappKey.data(), aUnwrappKey.size());
    if (!id)
    {
        CLOG_ERROR("insert failed: %s", id.Error().Message().data());
        return static_cast<ara::crypto::CryptoErrc>(id.Error().Value());
    }

    if ((ara::crypto::CryptoObjectTypeFromKeyAlgId(algId) ==
         ara::crypto::CryptoObjectType::kSymmetricKey) ||
        (ara::crypto::CryptoObjectTypeFromCtxAlgId(algId) ==
         ara::crypto::CryptoObjectType::kSymmetricKey))
    {
        contentProps.mObjectType = ara::crypto::CryptoObjectType::kSymmetricKey;
        CLOG_INFO("UnWrapped is Symmetric key");
    }
    else if ((ara::crypto::CryptoObjectTypeFromKeyAlgId(algId) ==
              ara::crypto::CryptoObjectType::kPrivateKey) ||
             (ara::crypto::CryptoObjectTypeFromCtxAlgId(algId) ==
              ara::crypto::CryptoObjectType::kPrivateKey))
    {
        contentProps.mObjectType = ara::crypto::CryptoObjectType::kPrivateKey;

        CLOG_INFO("UnWrapped is Private key");

        auto pubKeyId = getPublicKeyFromPrivate(keyId1);
        if (!pubKeyId)
        {
            CLOG_ERROR("failed to get pub key from private: %s", pubKeyId.Error().Message().data());
            keyId2 = 0U;
        }
        else
        {
            keyId2 = *pubKeyId;
        }
    }

    keyId1 = *id;

    return ara::crypto::CryptoErrc::kNoError;
}

ara::core::Result<std::uint32_t>
KeyWrapperImpl::getPublicKeyFromPrivate(const std::uint32_t privKeyId)
{
    WC_RNG rng;
    int rc = wc_InitRng(&rng);
    if (rc < 0)
    {
        LOG_WC_ERROR("wc_InitRng", rc);
        return ara::core::Result<std::uint32_t>::FromError(ara::crypto::CryptoErrc::kRuntimeFault);
    }
    DeferCleanup<WC_RNG*> rngCleaner{wc_FreeRng, &rng};

    // Generate RsaKey Structure to hold private key
    RsaKey priv;
    rc = wc_InitRsaKey(&priv, nullptr);
    if (rc < 0)
    {
        LOG_WC_ERROR("wc_InitRsaKey", rc);
        return ara::core::Result<std::uint32_t>::FromError(ara::crypto::CryptoErrc::kRuntimeFault);
    }
    DeferCleanup<RsaKey*> keyCleaner{wc_FreeRsaKey, &priv};

    // from RSA KEY in DER format to RSA KEY STRUCTURE
    word32 idx = 0U;

    auto privKey = mKsp.GetCryptoObjectData(privKeyId);
    if (!privKey)
    {
        CLOG_ERROR("invalid key id: %s", privKey.Error().Message().data());
        return ara::core::Result<std::uint32_t>::FromError(privKey.Error());
    }

    rc = wc_RsaPrivateKeyDecode(privKey->data(), &idx, &priv, static_cast<word32>(privKey->size()));
    if (rc < 0)
    {
        LOG_WC_ERROR("wc_RsaPrivateKeyDecode", rc);
        return ara::core::Result<std::uint32_t>::FromError(ara::crypto::CryptoErrc::kRuntimeFault);
    }

    const auto derSize = static_cast<size_t>(wc_RsaPublicKeyDerSize(&priv, 1));

    std::vector<uint8_t> pubKey;
    pubKey.resize(derSize);

    const size_t pubKeySize = static_cast<size_t>(
        wc_RsaKeyToPublicDer(&priv, pubKey.data(), static_cast<word32>(pubKey.size())));

    pubKey.resize(pubKeySize);

    CLOG_INFO("pubKeySize = %zu", pubKeySize);

    auto privKeyContentProps = mKsp.GetCryptoObjectContentProps(privKeyId);
    if (!privKeyContentProps)
    {
        CLOG_ERROR("invalid key id: %s", privKeyContentProps.Error().Message().data());
        return ara::core::Result<std::uint32_t>::FromError(privKeyContentProps.Error());
    }

    keystore::IKeyStorageProvider::CryptoMaterialContentPropertiesType pubKeyContentProps;
    pubKeyContentProps.mObjectType = ara::crypto::CryptoObjectType::kPublicKey;
    pubKeyContentProps.mObjectSize = pubKey.size();
    pubKeyContentProps.mContentAllowedUsage = privKeyContentProps->mContentAllowedUsage;
    pubKeyContentProps.mObjectUid = privKeyContentProps->mObjectUid;
    pubKeyContentProps.mAlgId = privKeyContentProps->mAlgId;
    pubKeyContentProps.mIsSession = true;
    pubKeyContentProps.mIsExportable = true;
    pubKeyContentProps.mProvider = ara::crypto::ipc::crypto_providers::WOLFCRYPT_PROVIDER;

    auto id = mKsp.InsertCryptoObject(pubKeyContentProps, pubKey.data(), pubKey.size());
    if (!id)
    {
        CLOG_ERROR("insert failed: %s", id.Error().Message().data());
        return ara::core::Result<std::uint32_t>::FromError(id.Error());
    }

    return *id;
}

ara::crypto::CryptoErrc KeyWrapperImpl::UnwrapData(const std::uint8_t* in,
                                                   size_t inSize,
                                                   std::uint8_t* out,
                                                   size_t& outSize)
{
    auto sharedData = mDataWrapper->Get();

    auto kek = mKsp.GetCryptoObjectData(sharedData.KeyId);
    if (!kek)
    {
        CLOG_ERROR("invalid key id: %s", kek.Error().Message().data());
        return static_cast<ara::crypto::CryptoErrc>(kek.Error().Value());
    }

    int rc = wc_AesKeyUnWrap(kek->data(),
                             static_cast<word32>(kek->size()),
                             in,
                             static_cast<word32>(inSize),
                             out,
                             static_cast<word32>(outSize),
                             nullptr);
    if (rc < 0)
    {
        LOG_WC_ERROR("wc_AesKeyUnWrap", rc);
        return ara::crypto::CryptoErrc::kRuntimeFault;
    }

    outSize = static_cast<size_t>(rc);

    CLOG_INFO("unwrapped outSize = %zu", outSize);

    return ara::crypto::CryptoErrc::kNoError;
}

ara::crypto::CryptoErrc
KeyWrapperImpl::WrapData(const std::uint8_t* in, size_t inSize, std::uint8_t* out, size_t& outSize)
{
    auto sharedData = mDataWrapper->Get();

    auto kek = mKsp.GetCryptoObjectData(sharedData.KeyId);
    if (!kek)
    {
        CLOG_ERROR("invalid key id: %s", kek.Error().Message().data());
        return static_cast<ara::crypto::CryptoErrc>(kek.Error().Value());
    }

    CLOG_INFO("KEK = %s", api::utils::bytes::toHex(kek->data(), kek->size()).c_str());

    CLOG_INFO("kek=%p, %zu; in=%p, %zu; out=%p, %zu;",
              kek->data(),
              kek->size(),
              in,
              inSize,
              out,
              outSize);

    int rc = wc_AesKeyWrap(kek->data(),
                           static_cast<word32>(kek->size()),
                           in,
                           static_cast<word32>(inSize),
                           out,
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
