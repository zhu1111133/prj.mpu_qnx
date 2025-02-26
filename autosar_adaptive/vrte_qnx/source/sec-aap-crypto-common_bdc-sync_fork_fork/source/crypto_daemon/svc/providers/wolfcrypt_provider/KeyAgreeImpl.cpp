/// @copyright  2017-2023 DENSO CORPORATION. All rights reserved.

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

KeyAgreeImpl::KeyAgreeImpl(ksp::IKeyStorageProvider& ksp, ara::crypto::CryptoAlgId algId):
    KeyAgree(),
    mKsp{ksp},
    mAlgId{algId}
{
}

KeyAgreeImpl::~KeyAgreeImpl()
{
    static_cast<void>(mKsp.DecrementRefCountCryptoObject(mPrivateKeyId));
    static_cast<void>(mKsp.DecrementRefCountCryptoObject(mPublicKeyId));
}

ara::crypto::CryptoErrc KeyAgreeImpl::SetKey(std::uint32_t keyId)
{
    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    auto contentProps = mKsp.GetCryptoObjectContentProps(keyId);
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
    auto res = svc::crypto::util::ksp::ExtendKeyLifetime(mKsp, mPrivateKeyId, keyId);
    if (!res)
    {
        LOG_ERROR << "failed to extend lifetime:" << keyId << res.Error().Message();
        return static_cast<ara::crypto::CryptoErrc>(res.Error().Value());
    }
    mPrivateKeyId = keyId;
    return ara::crypto::CryptoErrc::kNoError;
}

ara::crypto::CryptoErrc KeyAgreeImpl::setPublicKey(std::uint32_t keyId)
{
    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    auto res = svc::crypto::util::ksp::ExtendKeyLifetime(mKsp, mPublicKeyId, keyId);
    if (!res)
    {
        LOG_ERROR << "failed to extend lifetime:" << keyId << res.Error().Message();
        return static_cast<ara::crypto::CryptoErrc>(res.Error().Value());
    }
    mPublicKeyId = keyId;
    return ara::crypto::CryptoErrc::kNoError;
}

// clang-format off
// RULECHECKER_comment(2, 9, check_max_parameters, "Cannot reduce the number of parameters", true);
// clang-format on
ara::crypto::CryptoErrc
KeyAgreeImpl::AgreeKeyWithKdf(const ara::crypto::CryptoAlgId targetAlgId,
                              const ara::crypto::CryptoAlgId kdfAlgId,
                              const ara::crypto::AllowedUsageFlags allowedUsage,
                              const ara::crypto::ReadOnlyMemRegion salt,
                              const std::uint32_t otherKeyId,
                              const std::uint64_t kdfId,
                              ara::crypto::cryp::CryptoObject::COIdentifier& coid)
{
    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    auto err = AgreeKey(targetAlgId, allowedUsage, salt, otherKeyId, coid);
    if (err != ara::crypto::CryptoErrc::kNoError)
    {
        LOG_ERROR << "failed to generate secret";
        return err;
    }

    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    auto kdfDataWrapper = datastore::GetInstance().Kdf.Get(kdfId);
    if (kdfDataWrapper == nullptr)
    {
        LOG_ERROR << "KdfId not found in dataStore";
        return ara::crypto::CryptoErrc::kRuntimeFault;
    }

    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    auto kdfData = kdfDataWrapper->Get();
    kdfData.srcKmId = coid.mHandleId;
    kdfData.targetAlgId = targetAlgId;
    kdfData.targetKeySize = ara::crypto::KeySizeFromAlgId(targetAlgId);

    if (!salt.empty())
    {
        kdfData.salt.assign(salt.cbegin(), salt.cend());
    }

    kdfDataWrapper->Set(kdfData);

    KeyDerivFuncImpl kdf{kdfDataWrapper, mKsp, kdfAlgId};

    return kdf.Derive(true, true, coid);
}

// clang-format off
// RULECHECKER_comment(2, 8, check_max_parameters, "Cannot reduce the number of parameters", true);
// clang-format on
ara::crypto::CryptoErrc KeyAgreeImpl::AgreeKey(const ara::crypto::CryptoAlgId targetAlgId,
                                               const ara::crypto::AllowedUsageFlags allowedUsage,
                                               const ara::crypto::ReadOnlyMemRegion salt,
                                               const std::uint32_t otherKeyId,
                                               ara::crypto::cryp::CryptoObject::COIdentifier& coid)
{
    static_cast<void>(salt);

    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    auto err = setPublicKey(otherKeyId);
    if (err != ara::crypto::CryptoErrc::kNoError)
    {
        LOG_ERROR << "SetPublicKey failed";
        return err;
    }

    if (mAlgId == ara::crypto::CtxAlgId::ECDH_256)
    {
        return curve25519(allowedUsage,
                          targetAlgId,
                          coid,
                          ara::crypto::CryptoObjectType::kSymmetricKey);
    }

    LOG_ERROR << "unsupported algId" << mAlgId;

    return ara::crypto::CryptoErrc::kUnsupported;
}

ara::crypto::CryptoErrc
KeyAgreeImpl::AgreeSeed(const std::uint32_t otherKeyId,
                        const ara::crypto::AllowedUsageFlags seedAllowedUsage,
                        std::uint32_t& seedId)
{
    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    auto err = setPublicKey(otherKeyId);
    if (err != ara::crypto::CryptoErrc::kNoError)
    {
        LOG_ERROR << "SetPublicKey failed";
        return err;
    }

    ara::crypto::cryp::CryptoObject::COIdentifier coid{};

    const auto contentPropsRes = mKsp.GetCryptoObjectContentProps(otherKeyId);
    if (contentPropsRes.HasValue())
    {
        coid.mCouid.mGeneratorUid = contentPropsRes.Value().mObjectUid.mGeneratorUid;
        coid.mCouid.mVersionStamp = contentPropsRes.Value().mObjectUid.mVersionStamp;
        coid.mHandleId = otherKeyId;
    }
    else
    {
        return static_cast<ara::crypto::CryptoErrc>(contentPropsRes.Error().Value());
    }

    if (mAlgId == ara::crypto::CtxAlgId::ECDH_256)
    {
        return curve25519(seedAllowedUsage,
                          seedId,
                          coid,
                          ara::crypto::CryptoObjectType::kSecretSeed);
    }

    LOG_ERROR << "unsupported algId" << mAlgId;

    return ara::crypto::CryptoErrc::kUnsupported;
}

// clang-format off
// RULECHECKER_comment(2, 5, check_max_parameters, "Cannot reduce the number of parameters", true);
// clang-format on
ara::crypto::CryptoErrc
KeyAgreeImpl::curve25519(ara::crypto::AllowedUsageFlags allowedUsage,
                         ara::crypto::CryptoAlgId algId,
                         ara::crypto::cryp::CryptoObject::COIdentifier& coid,
                         ara::crypto::CryptoObjectType type)
{
    const size_t ellipticSecretSize32{32U};

    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    auto privateDataKey = mKsp.GetCryptoObjectData(mPrivateKeyId);
    if (!privateDataKey)
    {
        LOG_ERROR << "failed to get private key:" << privateDataKey.Error().Message();
        return static_cast<ara::crypto::CryptoErrc>(privateDataKey.Error().Value());
    }

    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    auto publicDataKey = mKsp.GetCryptoObjectData(mPublicKeyId);
    if (!publicDataKey)
    {
        LOG_ERROR << "failed to get public key:" << publicDataKey.Error().Message();
        return static_cast<ara::crypto::CryptoErrc>(publicDataKey.Error().Value());
    }

    std::uint32_t sizeOfKeyPair{static_cast<std::uint32_t>(ellipticSecretSize32)};

    curve25519_key publicKey;
    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    auto rc = wc_curve25519_init(&publicKey);
    if (rc < 0)
    {
        LOG_WC_ERROR("wc_curve25519_init", rc);
        return ara::crypto::CryptoErrc::kRuntimeFault;
    }

    // coverity[autosar_cpp14_a18_5_8_violation:FALSE] -> False positive. No heap allocation - PWI 51870
    std::unique_ptr<curve25519_key, void (*)(curve25519_key*)> publicKeyCleaner{
        &publicKey,
        &wc_curve25519_free};

    curve25519_key privateKey;
    rc = wc_curve25519_init(&privateKey);
    if (rc < 0)
    {
        LOG_WC_ERROR("wc_curve25519_init", rc);
        return ara::crypto::CryptoErrc::kRuntimeFault;
    }

    // coverity[autosar_cpp14_a18_5_8_violation:FALSE] -> False positive. No heap allocation - PWI 51870
    std::unique_ptr<curve25519_key, void (*)(curve25519_key*)> privateKeyCleaner{
        &privateKey,
        &wc_curve25519_free};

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

    std::uint32_t sizeSecret{static_cast<std::uint32_t>(ellipticSecretSize32)};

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
        LOG_ERROR << "Unsuppoerted CryptoObect type";
        return ara::crypto::CryptoErrc::kRuntimeFault;
    }

    coid.mCouid = Globals::Get().NextCOUID();

    ksp::IKeyStorageProvider::CryptoMaterialContentPropertiesType outKeyContentProps{};
    outKeyContentProps.mObjectUid = coid.mCouid;
    outKeyContentProps.mObjectType = type;
    outKeyContentProps.mObjectSize = sizeSecret;
    outKeyContentProps.mContentAllowedUsage = allowedUsage;
    outKeyContentProps.mAlgId = algId;
    outKeyContentProps.mIsSession = true;
    outKeyContentProps.mIsExportable = true;
    outKeyContentProps.ContainerProps.TargetProvider =
        ara::crypto::ipc::crypto_providers::WOLFCRYPT_PROVIDER;

    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    auto keyId = mKsp.InsertCryptoObject(outKeyContentProps,
                                         out.data(),
                                         static_cast<std::size_t>(sizeSecret));
    if (!keyId)
    {
        LOG_ERROR << "insert failed:" << keyId.Error().Message();
        return static_cast<ara::crypto::CryptoErrc>(keyId.Error().Value());
    }

    coid.mHandleId = *keyId;

    return ara::crypto::CryptoErrc::kNoError;
}

} // namespace wolfcrypt_provider
} // namespace providers
} // namespace crypto
} // namespace svc
