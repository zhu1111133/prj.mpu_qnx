#include "KeyDecapsulatorImpl.hpp"

#include "SafeMemFunctions.hpp"
#include "datastore/DataStore.hpp"
#include "providers/wolfcrypt_provider/Globals.hpp"
#include "providers/wolfcrypt_provider/KeyDerivFuncImpl.hpp"
#include "providers/wolfcrypt_provider/util/Helpers.hpp"
#include "util/AdaptiveCryptoUtils.hpp"
#include "util/BytesUtil.hpp"
#include "util/CryptoLog.hpp"
#include "util/ksp/CryptoObjectCleanup.hpp"
#include "util/ksp/Helpers.hpp"
#include "wolfssl/wolfcrypt/aes.h"
#include "wolfssl/wolfcrypt/rsa.h"

namespace svc
{
namespace crypto
{
namespace providers
{
namespace wolfcrypt_provider
{
KeyDecapsulatorImpl::KeyDecapsulatorImpl(keystore::IKeyStorageProvider& ksp):
    KeyDecapsulator(),
    mDecryptor{ksp},
    mKsp{ksp}
{
}

KeyDecapsulatorImpl::~KeyDecapsulatorImpl()
{
    static_cast<void>(mKsp.DecrementRefCountCryptoObject(mActivePrivKeyId));
}

ara::crypto::CryptoErrc KeyDecapsulatorImpl::SetKey(const std::uint32_t keyGuid)
{
    auto contentProps = mKsp.GetCryptoObjectContentProps(keyGuid);
    if (!contentProps)
    {
        CLOG_ERROR("failed to get content props for %u: %s",
                   keyGuid,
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

    auto res = util::ksp::ExtendKeyLifetime(mKsp, mActivePrivKeyId, keyGuid);
    if (!res)
    {
        CLOG_ERROR("failed to extend lifetime for %u: %s", keyGuid, res.Error().Message().data());
        return static_cast<ara::crypto::CryptoErrc>(res.Error().Value());
    }

    mActivePrivKeyId = keyGuid;
    return mDecryptor.SetKey(keyGuid);
}

ara::crypto::CryptoErrc KeyDecapsulatorImpl::DecapsulateSeed(const std::uint8_t* in,
                                                             const size_t inSize,
                                                             std::uint32_t& oKeyId,
                                                             size_t& outKeySize,
                                                             ara::crypto::Guid& outGeneratorGuid,
                                                             std::uint64_t& outVersionStamp)
{
    std::array<std::uint8_t, 256> out{};
    outKeySize = out.size();

    auto err = mDecryptor.ProcessBlockWithoutPadding(in, inSize, out.data(), outKeySize);
    if (err != ara::crypto::CryptoErrc::kNoError)
    {
        CLOG_ERROR("decryption failed");
        return err;
    }

    outGeneratorGuid = Globals::Get().GeneratorUID();
    outVersionStamp = Globals::Get().NextVersion();

    keystore::IKeyStorageProvider::CryptoMaterialContentPropertiesType contentProps;
    contentProps.mObjectUid = {outGeneratorGuid, outVersionStamp};
    contentProps.mAlgId = ara::crypto::CryptoAlgId{0U};
    contentProps.mObjectSize = outKeySize;
    contentProps.mContentAllowedUsage = ara::crypto::kAllowPrototypedOnly;
    contentProps.mObjectType = ara::crypto::CryptoObjectType::kSecretSeed;
    contentProps.mIsSession = true;
    contentProps.mIsExportable = true;
    contentProps.mProvider = ara::crypto::ipc::crypto_providers::WOLFCRYPT_PROVIDER;

    auto id = mKsp.InsertCryptoObject(contentProps, out.data(), outKeySize);
    if (!id)
    {
        CLOG_ERROR("insert failed: %s", id.Error().Message().data());
        return static_cast<ara::crypto::CryptoErrc>(id.Error().Value());
    }

    oKeyId = *id;

    return ara::crypto::CryptoErrc::kNoError;
}

ara::crypto::CryptoErrc
KeyDecapsulatorImpl::DecapsulateKey(const std::uint8_t* input,
                                    const size_t inputSize,
                                    std::uint64_t kdfId,
                                    ara::crypto::CryptoAlgId kekAlgId,
                                    ara::crypto::CryptoAlgId keyingDataAlgId,
                                    ara::crypto::AllowedUsageFlags allowedUsage,
                                    std::uint32_t& keyId,
                                    ara::crypto::Guid& keyGeneratorGuid,
                                    std::uint64_t& keyVersionStamp,
                                    size_t& keySize)
{
    static_cast<void>(kekAlgId); // static_cast added to avoid SCA warnings (unused_parameter)

    std::uint32_t materialId{0U};
    auto err = decapsulateSetMaterial(input, inputSize, materialId);
    if (err != ara::crypto::CryptoErrc::kNoError)
    {
        CLOG_ERROR("decapsulateSetMaterial failed");
        return err;
    }
    util::ksp::CryptoObjectCleanup materialCleaner{mKsp, materialId};

    auto kdfDataWrapper = datastore::GetInstance().Kdf.Get(kdfId);
    kdfDataWrapper->SetSrcKMId(materialId);
    providers::wolfcrypt_provider::KeyDerivFuncImpl kdf{kdfDataWrapper, mKsp};

    std::uint32_t kekId{0U};
    ara::crypto::Guid kekGeneratorGuid;
    std::uint64_t kekVersionStamp{0UL};
    err = kdf.Derive(kekId, kekGeneratorGuid, kekVersionStamp);
    if (err != ara::crypto::CryptoErrc::kNoError)
    {
        CLOG_ERROR("kdfDerive failed");
        return err;
    }
    util::ksp::CryptoObjectCleanup kekCleaner{mKsp, kekId};

    err = decapsulateMaterial(kekId,
                              keyingDataAlgId,
                              allowedUsage,
                              keyId,
                              keyGeneratorGuid,
                              keyVersionStamp,
                              keySize);
    if (err != ara::crypto::CryptoErrc::kNoError)
    {
        CLOG_ERROR("decapsulateMaterial failed");
        return err;
    }

    return ara::crypto::CryptoErrc::kNoError;
}

ara::crypto::CryptoErrc KeyDecapsulatorImpl::decapsulateSetMaterial(const std::uint8_t* in,
                                                                    const size_t inSize,
                                                                    std::uint32_t& oKeyId)
{
    CLOG_INFO("inSize = %zu", inSize);

    const std::size_t minInSize = api::utils::RSA_KEY_SIZE_256 + api::utils::AES_WRAP_KEY_SIZE;
    if (inSize < minInSize)
    {
        CLOG_ERROR("input buffer is too small");
        return ara::crypto::CryptoErrc::kRuntimeFault;
    }

    const size_t cipherTxtSize = api::utils::RSA_KEY_SIZE_256;

    size_t randIntSize = api::utils::kEncapsulateRngSize;
    std::vector<std::uint8_t> randInt;
    randInt.resize(randIntSize);

    // 2. Decrypt cipher text with private key
    auto err =
        mDecryptor.ProcessBlockWithoutPadding(in, cipherTxtSize, randInt.data(), randIntSize);
    if (err != ara::crypto::CryptoErrc::kNoError)
    {
        CLOG_ERROR("decryption failed");
        return err;
    }
    randInt.resize(randIntSize);

    keystore::IKeyStorageProvider::CryptoMaterialContentPropertiesType contentProps;
    contentProps.mObjectUid = {Globals::Get().GeneratorUID(), Globals::Get().NextVersion()};
    contentProps.mAlgId = ara::crypto::CryptoAlgId{0U};
    contentProps.mObjectSize = randIntSize;
    contentProps.mContentAllowedUsage = ara::crypto::kAllowPrototypedOnly;
    contentProps.mObjectType = ara::crypto::CryptoObjectType::kUndefined;
    contentProps.mIsSession = true;
    contentProps.mIsExportable = true;
    contentProps.mProvider = ara::crypto::ipc::crypto_providers::WOLFCRYPT_PROVIDER;

    auto id = mKsp.InsertCryptoObject(contentProps, randInt.data(), randIntSize);
    if (!id)
    {
        CLOG_ERROR("insert failed: %s", id.Error().Message().data());
        return static_cast<ara::crypto::CryptoErrc>(id.Error().Value());
    }

    oKeyId = *id;

    mEncCipherTxt.resize(api::utils::AES_WRAP_KEY_SIZE);

    auto copyRes = ara::crypto::util::safemem::Copy(
        mEncCipherTxt,
        ara::core::Span<const uint8_t>{in + cipherTxtSize, inSize - cipherTxtSize},
        mEncCipherTxt.size());
    if (!copyRes)
    {
        CLOG_ERROR("failed to copy");
        return static_cast<ara::crypto::CryptoErrc>(copyRes.Error().Value());
    }

    return ara::crypto::CryptoErrc::kNoError;
}

ara::crypto::CryptoErrc
KeyDecapsulatorImpl::decapsulateMaterial(const std::uint32_t kekId,
                                         const ara::crypto::CryptoAlgId keyingDataAlgId,
                                         const ara::crypto::AllowedUsageFlags allowedUsage,
                                         std::uint32_t& keyId,
                                         ara::crypto::Guid& keyGeneratorGuid,
                                         std::uint64_t& keyVersionStamp,
                                         size_t& keySize)
{
    auto kekData = mKsp.GetCryptoObjectData(kekId);
    if (!kekData)
    {
        CLOG_ERROR("failed to get key: %s", kekData.Error().Message().data());
        return static_cast<ara::crypto::CryptoErrc>(kekData.Error().Value());
    }

    // 3. Derivation of the integer has been done through KDF in API call
    // 4. Unwrap the wrapped keying data

    std::vector<std::uint8_t> keyingData(kekData->size());

    std::string aHexIV("A6A6A6A6A6A6A6A6");
    auto defaultIV = api::utils::bytes::fromHex(aHexIV);

    int rc = wc_AesKeyUnWrap(kekData->data(),
                             static_cast<word32>(kekData->size()),
                             mEncCipherTxt.data(),
                             static_cast<word32>(mEncCipherTxt.size()),
                             keyingData.data(),
                             static_cast<word32>(keyingData.size()),
                             defaultIV.data());
    if (rc < 0)
    {
        LOG_WC_ERROR("wc_AesKeyUnWrap", rc);
        return ara::crypto::CryptoErrc::kRuntimeFault;
    }

    // 5. Output the keying data as a Symmetic key

    keyGeneratorGuid = providers::wolfcrypt_provider::Globals::Get().GeneratorUID();
    keyVersionStamp = providers::wolfcrypt_provider::Globals::Get().NextVersion();

    keySize = keyingData.size();

    keystore::IKeyStorageProvider::CryptoMaterialContentPropertiesType contentProps;
    contentProps.mObjectUid = {keyGeneratorGuid, keyVersionStamp};
    contentProps.mAlgId = keyingDataAlgId;
    contentProps.mObjectSize = keyingData.size();
    contentProps.mContentAllowedUsage = allowedUsage;
    contentProps.mObjectType = ara::crypto::CryptoObjectType::kSymmetricKey;
    contentProps.mIsSession = true;
    contentProps.mIsExportable = true;
    contentProps.mProvider = ara::crypto::ipc::crypto_providers::WOLFCRYPT_PROVIDER;

    auto id = mKsp.InsertCryptoObject(contentProps, keyingData.data(), keyingData.size());
    if (!id)
    {
        CLOG_ERROR("private key insert failed: %s", id.Error().Message().data());
        return static_cast<ara::crypto::CryptoErrc>(id.Error().Value());
    }

    keyId = *id;

    return ara::crypto::CryptoErrc::kNoError;
}

} // namespace wolfcrypt_provider
} // namespace providers
} // namespace crypto
} // namespace svc
