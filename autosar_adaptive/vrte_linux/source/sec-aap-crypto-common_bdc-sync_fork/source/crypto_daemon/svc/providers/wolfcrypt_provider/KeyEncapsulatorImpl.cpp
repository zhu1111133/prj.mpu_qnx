#include "KeyEncapsulatorImpl.hpp"

#include "BytesUtil.hpp"
#include "CryptoLog.hpp"
#include "Globals.hpp"
#include "SafeMemFunctions.hpp"
#include "guid.hpp"
#include "providers/wolfcrypt_provider/util/Helpers.hpp"
#include "util/AdaptiveCryptoUtils.hpp"
#include "util/ksp/CryptoObjectCleanup.hpp"
#include "util/ksp/Helpers.hpp"

namespace svc
{
namespace crypto
{
namespace providers
{
namespace wolfcrypt_provider
{
KeyEncapsulatorImpl::KeyEncapsulatorImpl(keystore::IKeyStorageProvider& ksp):
    KeyEncapsulator(),
    mEncryptor{ksp},
    mKsp{ksp}
{
}

KeyEncapsulatorImpl::~KeyEncapsulatorImpl()
{
    static_cast<void>(mKsp.DecrementRefCountCryptoObject(mActivePubKeyId));
}

ara::crypto::CryptoErrc KeyEncapsulatorImpl::Encapsulate(const std::size_t size,
                                                         std::uint64_t kdfId,
                                                         std::uint8_t* out,
                                                         std::size_t& outLen)
{
    std::uint32_t outId{0U};

    auto err = encapsulateGenerateMaterial(size, outId);
    if (err != ara::crypto::CryptoErrc::kNoError)
    {
        CLOG_ERROR("encapsulateGenerateMaterial failed");
        return err;
    }
    util::ksp::CryptoObjectCleanup materialCleaner{mKsp, outId};

    auto kdfDataWrapper = datastore::GetInstance().Kdf.Get(kdfId);
    if (kdfDataWrapper == nullptr)
    {
        CLOG_ERROR("NULL KdfDataWrapper");
        return ara::crypto::CryptoErrc::kRuntimeFault;
    }
    kdfDataWrapper->SetSrcKMId(outId);

    providers::wolfcrypt_provider::KeyDerivFuncImpl kdf{kdfDataWrapper, mKsp};
    std::uint32_t keyId{0U};
    ara::crypto::Guid generator;
    std::uint64_t version{0UL};

    err = kdf.Derive(keyId, generator, version);
    if (err != ara::crypto::CryptoErrc::kNoError)
    {
        CLOG_ERROR("kdfDerive failed");
        return err;
    }
    util::ksp::CryptoObjectCleanup keyIdCleaner{mKsp, keyId};

    err = encapsulateMaterial(out, keyId, outLen);
    if (err != ara::crypto::CryptoErrc::kNoError)
    {
        CLOG_ERROR("encapsulateMaterial failed");
        return err;
    }
    return ara::crypto::CryptoErrc::kNoError;
}

ara::crypto::CryptoErrc KeyEncapsulatorImpl::SetKey(const std::uint32_t keyId)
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

    auto res = util::ksp::ExtendKeyLifetime(mKsp, mActivePubKeyId, keyId);
    if (!res)
    {
        CLOG_ERROR("failed to extend lifetime for %u: %s", keyId, res.Error().Message().data());
        return static_cast<ara::crypto::CryptoErrc>(res.Error().Value());
    }
    mActivePubKeyId = keyId;
    return mEncryptor.SetKey(keyId);
}

ara::crypto::CryptoErrc KeyEncapsulatorImpl::generateRandomInteger(const std::size_t size,
                                                                   std::uint8_t* out) const
{
    // generate random int

    providers::wolfcrypt_provider::RngImpl rng;
    auto err = rng.Init();
    if (err != ara::crypto::CryptoErrc::kNoError)
    {
        CLOG_ERROR("rng init failed");
        return err;
    }

    std::vector<uint8_t> randomInteger;
    randomInteger.resize(size);

    err = rng.Generate(randomInteger.data(), randomInteger.size());
    if (err != ara::crypto::CryptoErrc::kNoError)
    {
        CLOG_ERROR("rng generate failed");
        return err;
    }

    // get publick key n

    RsaKey pub;
    err = mEncryptor.GetKey(&pub);
    if (err != ara::crypto::CryptoErrc::kNoError)
    {
        return err;
    }
    DeferCleanup<RsaKey*> keyCleaner{wc_FreeRsaKey, &pub};

    // Now bring the generated integer into the [0,n-1] range, i.e. randomInteger % n

    mp_int randInt;
    auto rc = mp_init(&randInt);
    if (rc != MP_OKAY)
    {
        LOG_WC_ERROR("mp_init", rc);
        return ara::crypto::CryptoErrc::kRuntimeFault;
    }
    DeferCleanup<mp_int*> randIntCleaner{mp_clear, &randInt};

    rc = mp_read_unsigned_bin(&randInt,
                              randomInteger.data(),
                              static_cast<int>(randomInteger.size()));
    if (rc != MP_OKAY)
    {
        LOG_WC_ERROR("mp_read_unsigned_bin", rc);
        return ara::crypto::CryptoErrc::kRuntimeFault;
    }

    mp_int normalizedRandInt;
    rc = mp_mod(&randInt, &pub.n, &normalizedRandInt);
    if (rc != MP_OKAY)
    {
        LOG_WC_ERROR("mp_mod", rc);
        return ara::crypto::CryptoErrc::kRuntimeFault;
    }
    DeferCleanup<mp_int*> normalizedRandIntCleaner{mp_clear, &normalizedRandInt};

    rc = mp_to_unsigned_bin_len(&normalizedRandInt, out, static_cast<int>(size));
    if (rc != MP_OKAY)
    {
        LOG_WC_ERROR("mp_to_unsigned_bin_len", rc);
        return ara::crypto::CryptoErrc::kRuntimeFault;
    }

    return ara::crypto::CryptoErrc::kNoError;
}

ara::crypto::CryptoErrc KeyEncapsulatorImpl::encapsulateGenerateMaterial(const std::size_t iSize,
                                                                         std::uint32_t& outId)
{
    std::vector<uint8_t> randomInteger;
    randomInteger.resize(iSize);

    auto err = generateRandomInteger(randomInteger.size(), randomInteger.data());
    if (err != ara::crypto::CryptoErrc::kNoError)
    {
        CLOG_ERROR("failed to generate random integer");
        return err;
    }

    // Insert the material to be used by key derivation on next call

    keystore::IKeyStorageProvider::CryptoMaterialContentPropertiesType contentProps;
    contentProps.mObjectUid = {Globals::Get().GeneratorUID(), Globals::Get().NextVersion()};
    contentProps.mAlgId = ara::crypto::CryptoAlgId{0U};
    contentProps.mObjectSize = randomInteger.size();
    contentProps.mContentAllowedUsage = ara::crypto::kAllowPrototypedOnly;
    contentProps.mObjectType = ara::crypto::CryptoObjectType::kUndefined;
    contentProps.mIsSession = true;
    contentProps.mIsExportable = true;
    contentProps.mProvider = ara::crypto::ipc::crypto_providers::WOLFCRYPT_PROVIDER;

    auto id = mKsp.InsertCryptoObject(contentProps, randomInteger.data(), randomInteger.size());
    if (!id)
    {
        CLOG_ERROR("insert failed: %s", id.Error().Message().data());
        return static_cast<ara::crypto::CryptoErrc>(id.Error().Value());
    }

    outId = *id;

    // 2. Encrypt the random integer with Public key
    mEncCipherTxt.resize(api::utils::RSA_KEY_SIZE_256);

    size_t encCipherTxtSize = mEncCipherTxt.size();
    err = mEncryptor.ProcessBlockWithoutPadding(randomInteger.data(),
                                                iSize,
                                                mEncCipherTxt.data(),
                                                encCipherTxtSize);
    if (err != ara::crypto::CryptoErrc::kNoError)
    {
        CLOG_ERROR("encryption failed");
        return err;
    }
    mEncCipherTxt.resize(encCipherTxtSize);

    return ara::crypto::CryptoErrc::kNoError;
}

ara::crypto::CryptoErrc KeyEncapsulatorImpl::encapsulateMaterial(std::uint8_t* out,
                                                                 const std::uint32_t iKeyGuid,
                                                                 size_t& outSize) const
{
    // 3. Derivation of the integer has been done through KDF in API call
    // 4. Generate Keying data material
    auto kekData = mKsp.GetCryptoObjectData(iKeyGuid);
    if (!kekData)
    {
        CLOG_ERROR("failed to get kekData: %s", kekData.Error().Message().data());
        return static_cast<ara::crypto::CryptoErrc>(kekData.Error().Value());
    }

    auto keyingData = mKsp.GetCryptoObjectData(mKeyingDataId);
    if (!keyingData)
    {
        CLOG_ERROR("failed to get keyingData: %s", keyingData.Error().Message().data());
        return static_cast<ara::crypto::CryptoErrc>(keyingData.Error().Value());
    }

    std::string aHexIV("A6A6A6A6A6A6A6A6");
    // HEX to byte array with testing vectors
    auto defaultIV = api::utils::bytes::fromHex(aHexIV);

    std::vector<std::uint8_t> wrappedKey;
    wrappedKey.resize(api::utils::AES_WRAP_KEY_SIZE);
    int rc = wc_AesKeyWrap(kekData->data(),
                           static_cast<word32>(kekData->size()),
                           keyingData->data(),
                           static_cast<word32>(keyingData->size()),
                           wrappedKey.data(),
                           static_cast<word32>(wrappedKey.size()),
                           defaultIV.data());

    if (rc < 0)
    {
        LOG_WC_ERROR("wc_AesKeyWrap", rc);
        return ara::crypto::CryptoErrc::kRuntimeFault;
    }
    wrappedKey.resize(static_cast<size_t>(rc));

    // concatenate ciphertext and wrapped key to output

    ara::core::Span<uint8_t> outBuf{out, outSize};
    auto copyRes = ara::crypto::util::safemem::Copy(outBuf, mEncCipherTxt, mEncCipherTxt.size());
    if (!copyRes)
    {
        CLOG_ERROR("failed to copy ciphertext");
        return static_cast<ara::crypto::CryptoErrc>(copyRes.Error().Value());
    }

    outBuf = {out + mEncCipherTxt.size(), outSize - mEncCipherTxt.size()};
    copyRes = ara::crypto::util::safemem::Copy(outBuf, wrappedKey, wrappedKey.size());
    if (!copyRes)
    {
        CLOG_ERROR("failed to copy wrapped key");
        return static_cast<ara::crypto::CryptoErrc>(copyRes.Error().Value());
    }

    outSize = mEncCipherTxt.size() + wrappedKey.size();

    return ara::crypto::CryptoErrc::kNoError;
}

ara::crypto::CryptoErrc KeyEncapsulatorImpl::AddKeyingData(const std::uint32_t keyGuid)
{
    mKeyingDataId = keyGuid;
    return ara::crypto::CryptoErrc::kNoError;
}

} // namespace wolfcrypt_provider
} // namespace providers
} // namespace crypto
} // namespace svc
