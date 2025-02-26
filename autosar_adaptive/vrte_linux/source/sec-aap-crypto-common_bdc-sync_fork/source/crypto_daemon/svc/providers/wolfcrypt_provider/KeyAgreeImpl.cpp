#include "KeyAgreeImpl.hpp"

#include "AdaptiveCryptoUtils.hpp"
#include "AlgId.hpp"
#include "AlgIdFuncs.hpp"
#include "KeyDerivFuncImpl.hpp"
#include "datastore/DataStore.hpp"
#include "providers/wolfcrypt_provider/Globals.hpp"
#include "providers/wolfcrypt_provider/util/Helpers.hpp"
#include "util/BytesUtil.hpp"
#include "util/CryptoLog.hpp"
#include "util/ksp/Helpers.hpp"
#include <wolfssl/wolfcrypt/curve25519.h>
#include <wolfssl/wolfcrypt/ecc.h>

namespace svc
{
namespace crypto
{
namespace providers
{
namespace wolfcrypt_provider
{
KeyAgreeImpl::KeyAgreeImpl(keystore::IKeyStorageProvider& ksp): KeyAgree(), mKsp{ksp}
{
}

KeyAgreeImpl::~KeyAgreeImpl()
{
    static_cast<void>(mKsp.DecrementRefCountCryptoObject(mPrivateKeyId));
    static_cast<void>(mKsp.DecrementRefCountCryptoObject(mPublicKeyId));
}

ara::crypto::CryptoErrc KeyAgreeImpl::SetKey(std::uint32_t keyId)
{
    auto contentProps = mKsp.GetCryptoObjectContentProps(keyId);
    if (!contentProps)
    {
        CLOG_ERROR("failed to get content props for %u: %s",
                   keyId,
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

    auto res = svc::crypto::util::ksp::ExtendKeyLifetime(mKsp, mPrivateKeyId, keyId);
    if (!res)
    {
        CLOG_ERROR("failed to extend lifetime for %u: %s", keyId, res.Error().Message().data());
        return static_cast<ara::crypto::CryptoErrc>(res.Error().Value());
    }
    mPrivateKeyId = keyId;
    return ara::crypto::CryptoErrc::kNoError;
}

ara::crypto::CryptoErrc KeyAgreeImpl::setPublicKey(std::uint32_t keyId)
{
    auto res = svc::crypto::util::ksp::ExtendKeyLifetime(mKsp, mPublicKeyId, keyId);
    if (!res)
    {
        CLOG_ERROR("failed to extend lifetime for %u: %s", keyId, res.Error().Message().data());
        return static_cast<ara::crypto::CryptoErrc>(res.Error().Value());
    }
    mPublicKeyId = keyId;
    return ara::crypto::CryptoErrc::kNoError;
}

ara::crypto::CryptoErrc KeyAgreeImpl::AgreeKeyWithKdf(std::uint64_t algId,
                                                      std::uint64_t targetAlgId,
                                                      std::uint64_t kdfAlgId,
                                                      ara::crypto::AllowedUsageFlags allowedUsage,
                                                      const std::uint8_t* salt,
                                                      std::size_t saltSize,
                                                      std::uint32_t otherKeyId,
                                                      std::uint64_t kdfId,
                                                      std::uint32_t& keyId,
                                                      ara::crypto::Uuid& generator,
                                                      std::uint64_t& version)
{
    auto err = AgreeKey(algId,
                        targetAlgId,
                        allowedUsage,
                        salt,
                        saltSize,
                        otherKeyId,
                        keyId,
                        generator,
                        version);
    if (err != ara::crypto::CryptoErrc::kNoError)
    {
        CLOG_ERROR("failed to generate secret");
        return err;
    }

    auto kdfDataWrapper = datastore::GetInstance().Kdf.Get(kdfId);
    if (kdfDataWrapper == nullptr)
    {
        CLOG_ERROR("KdfId not found in dataStore");
        return ara::crypto::CryptoErrc::kRuntimeFault;
    }

    auto kdfData = kdfDataWrapper->Get();
    kdfData.SrcKmId = keyId;
    kdfData.AlgId = kdfAlgId;
    kdfData.KeySize = ara::crypto::KeySizeFromAlgId(targetAlgId);

    if (saltSize > 0U)
    {
        kdfData.Salt.assign(salt, salt + saltSize);
    }

    kdfDataWrapper->Set(kdfData);

    KeyDerivFuncImpl kdf{kdfDataWrapper, mKsp};

    return kdf.Derive(keyId, generator, version);
}

ara::crypto::CryptoErrc KeyAgreeImpl::AgreeKey(std::uint64_t algId,
                                               std::uint64_t targetAlgId,
                                               ara::crypto::AllowedUsageFlags allowedUsage,
                                               const std::uint8_t* salt,
                                               std::size_t saltSize,
                                               std::uint32_t otherKeyId,
                                               std::uint32_t& keyId,
                                               ara::crypto::Uuid& generator,
                                               std::uint64_t& version)
{
    static_cast<void>(salt);     // static_cast added to avoid SCA warnings (unused_parameter)
    static_cast<void>(saltSize); // static_cast added to avoid SCA warnings (unused_parameter)

    auto err = setPublicKey(otherKeyId);
    if (err != ara::crypto::CryptoErrc::kNoError)
    {
        CLOG_ERROR("SetPublicKey failed");
        return err;
    }

    if (algId == ara::crypto::CtxAlgId::ECDH_256)
    {
        err = curve25519(allowedUsage,
                         keyId,
                         targetAlgId,
                         generator,
                         version,
                         ara::crypto::CryptoObjectType::kSymmetricKey);
    }
    else
    {
        CLOG_ERROR("unsupported algId %lu", algId);
        err = ara::crypto::CryptoErrc::kRuntimeFault;
    }

    return err;
}

ara::crypto::CryptoErrc KeyAgreeImpl::AgreeSeed(std::uint64_t algId,
                                                std::uint32_t otherKeyId,
                                                ara::crypto::AllowedUsageFlags seedAllowedUsage,
                                                std::uint32_t& seedId)
{
    auto err = setPublicKey(otherKeyId);
    if (err != ara::crypto::CryptoErrc::kNoError)
    {
        CLOG_ERROR("SetPublicKey failed");
        return err;
    }

    auto contentPropsRes = mKsp.GetCryptoObjectContentProps(otherKeyId);
    ara::crypto::Uuid generator{};
    std::uint64_t version{0U};

    if (contentPropsRes.HasValue())
    {
        generator = contentPropsRes.Value().mObjectUid.mGeneratorUid;
        version = contentPropsRes.Value().mObjectUid.mVersionStamp;
    }
    else
    {
        return static_cast<ara::crypto::CryptoErrc>(contentPropsRes.Error().Value());
    }

    if (algId == ara::crypto::CtxAlgId::ECDH_256)
    {
        return curve25519(seedAllowedUsage,
                          seedId,
                          algId,
                          generator,
                          version,
                          ara::crypto::CryptoObjectType::kSecretSeed);
    }
    CLOG_ERROR("unsupported algId %lu", algId);
    return ara::crypto::CryptoErrc::kRuntimeFault;
}

ara::crypto::CryptoErrc KeyAgreeImpl::curve25519(ara::crypto::AllowedUsageFlags allowedUsage,
                                                 std::uint32_t& id,
                                                 std::uint64_t algId,
                                                 ara::crypto::Uuid generator,
                                                 std::uint64_t version,
                                                 ara::crypto::CryptoObjectType type)
{
    auto privateDataKey = mKsp.GetCryptoObjectData(mPrivateKeyId);
    auto publicDataKey = mKsp.GetCryptoObjectData(mPublicKeyId);
    if (!privateDataKey)
    {
        CLOG_ERROR("failed to get key: %s", privateDataKey.Error().Message().data());
        return static_cast<ara::crypto::CryptoErrc>(privateDataKey.Error().Value());
    }
    if (!publicDataKey)
    {
        CLOG_ERROR("failed to get key: %s", publicDataKey.Error().Message().data());
        return static_cast<ara::crypto::CryptoErrc>(publicDataKey.Error().Value());
    }

    std::uint32_t sizeOfKeyPair = static_cast<std::uint32_t>(api::utils::ELLIPTIC_SECRET_SIZE_32);

    curve25519_key publicKey;
    int rc = wc_curve25519_init(&publicKey);
    if (rc < 0)
    {
        LOG_WC_ERROR("wc_curve25519_init", rc);
        return ara::crypto::CryptoErrc::kRuntimeFault;
    }
    DeferCleanup<curve25519_key*> publicKeyCleaner(wc_curve25519_free, &publicKey);

    curve25519_key privateKey;
    rc = wc_curve25519_init(&privateKey);
    if (rc < 0)
    {
        LOG_WC_ERROR("wc_curve25519_init", rc);
        return ara::crypto::CryptoErrc::kRuntimeFault;
    }
    DeferCleanup<curve25519_key*> privateKeyCleaner(wc_curve25519_free, &privateKey);

    rc = wc_curve25519_import_public_ex(publicDataKey->data(),
                                        sizeOfKeyPair,
                                        &publicKey,
                                        EC25519_LITTLE_ENDIAN);
    if (rc < 0)
    {
        LOG_WC_ERROR("wc_curve25519_import_public", rc);
        return ara::crypto::CryptoErrc::kRuntimeFault;
    }

    rc = wc_curve25519_import_private_ex(privateDataKey->data(),
                                         sizeOfKeyPair,
                                         &privateKey,
                                         EC25519_LITTLE_ENDIAN);
    if (rc < 0)
    {
        LOG_WC_ERROR("wc_curve25519_import_private", rc);
        return ara::crypto::CryptoErrc::kRuntimeFault;
    }

    std::uint32_t sizeSecret = static_cast<std::uint32_t>(api::utils::ELLIPTIC_SECRET_SIZE_32);

    std::vector<std::uint8_t> out{};
    out.resize(static_cast<std::size_t>(sizeSecret));

    rc = wc_curve25519_shared_secret_ex(&privateKey,
                                        &publicKey,
                                        out.data(),
                                        &sizeSecret,
                                        EC25519_LITTLE_ENDIAN);
    if (rc < 0)
    {
        LOG_WC_ERROR("wc_curve25519_shared_secret", rc);
        return ara::crypto::CryptoErrc::kRuntimeFault;
    }

    if ((type != ara::crypto::CryptoObjectType::kSecretSeed) &&
        (type != ara::crypto::CryptoObjectType::kSymmetricKey))
    {
        CLOG_ERROR("Unsuppoerted CryptoObect type");
        return ara::crypto::CryptoErrc::kRuntimeFault;
    }

    keystore::IKeyStorageProvider::CryptoMaterialContentPropertiesType outKeyContentProps;

    generator = Globals::Get().GeneratorUID();
    version = Globals::Get().NextVersion();

    outKeyContentProps.mObjectType = type;
    outKeyContentProps.mObjectSize = sizeSecret;
    outKeyContentProps.mContentAllowedUsage = allowedUsage;
    outKeyContentProps.mAlgId = algId;
    outKeyContentProps.mObjectUid.mGeneratorUid = generator;
    outKeyContentProps.mObjectUid.mVersionStamp = version;
    outKeyContentProps.mIsSession = true;
    outKeyContentProps.mIsExportable = true;
    outKeyContentProps.mProvider = ara::crypto::ipc::crypto_providers::WOLFCRYPT_PROVIDER;

    auto keyId = mKsp.InsertCryptoObject(outKeyContentProps, out.data(), static_cast<std::size_t>(sizeSecret));
    if (!keyId)
    {
        CLOG_ERROR("insert failed: %s", keyId.Error().Message().data());
        return static_cast<ara::crypto::CryptoErrc>(keyId.Error().Value());
    }

    id = *keyId;

    return ara::crypto::CryptoErrc::kNoError;
}

} // namespace wolfcrypt_provider
} // namespace providers
} // namespace crypto
} // namespace svc
