/// @copyright  2017-2023 DENSO CORPORATION. All rights reserved.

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

KeyEncapsulatorImpl::KeyEncapsulatorImpl(ksp::IKeyStorageProvider& ksp):
    KeyEncapsulator(),
    mEncryptor{ksp},
    mKsp{ksp}
{
}

KeyEncapsulatorImpl::~KeyEncapsulatorImpl()
{
    static_cast<void>(mKsp.DecrementRefCountCryptoObject(mActivePubKeyId));
}

// clang-format off
// RULECHECKER_comment(2, 4, check_max_parameters, "Cannot reduce the number of parameters. Inherited from autosar interface", true);
// clang-format on
ara::crypto::CryptoErrc KeyEncapsulatorImpl::Encapsulate(const std::uint64_t kdfId,
                                                         const ara::crypto::CryptoAlgId kekAlgId,
                                                         std::uint8_t* out,
                                                         std::size_t& outLen)
{
    static_cast<void>(kekAlgId);

    std::uint32_t outId{0U};

    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    auto err = encapsulateGenerateMaterial(api::utils::kEncapsulateRngSize, outId);
    if (err != ara::crypto::CryptoErrc::kNoError)
    {
        LOG_ERROR << "encapsulateGenerateMaterial failed";
        return err;
    }
    util::ksp::CryptoObjectCleanup materialCleaner{mKsp, outId};

    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    auto kdfDataWrapper = datastore::GetInstance().Kdf.Get(kdfId);
    if (kdfDataWrapper == nullptr)
    {
        LOG_ERROR << "NULL KdfDataWrapper";
        return ara::crypto::CryptoErrc::kRuntimeFault;
    }
    kdfDataWrapper->SetSrcKMId(outId);

    providers::wolfcrypt_provider::KeyDerivFuncImpl kdf{kdfDataWrapper,
                                                        mKsp,
                                                        kdfDataWrapper->Get().algId};

    ara::crypto::cryp::CryptoObject::COIdentifier coid{};
    err = kdf.Derive(true, true, coid);
    if (err != ara::crypto::CryptoErrc::kNoError)
    {
        LOG_ERROR << "kdfDerive failed";
        return err;
    }
    util::ksp::CryptoObjectCleanup keyIdCleaner{mKsp, coid.mHandleId};

    err = encapsulateMaterial(out, coid.mHandleId, outLen);
    if (err != ara::crypto::CryptoErrc::kNoError)
    {
        LOG_ERROR << "encapsulateMaterial failed";
        return err;
    }

    return ara::crypto::CryptoErrc::kNoError;
}

ara::crypto::CryptoErrc KeyEncapsulatorImpl::SetKey(const std::uint32_t keyId)
{
    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    const auto contentProps = mKsp.GetCryptoObjectContentProps(keyId);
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
    const auto res = util::ksp::ExtendKeyLifetime(mKsp, mActivePubKeyId, keyId);
    if (!res)
    {
        LOG_ERROR << "failed to extend lifetime:" << keyId << res.Error().Message();
        return static_cast<ara::crypto::CryptoErrc>(res.Error().Value());
    }

    mActivePubKeyId = keyId;

    return mEncryptor.SetKey(keyId);
}

ara::crypto::CryptoErrc KeyEncapsulatorImpl::generateRandomInteger(const std::size_t size,
                                                                   std::uint8_t* out) const
{
    // generate random int

    providers::wolfcrypt_provider::RngImpl rng{ara::crypto::CtxAlgId::RNG_LOCAL};
    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    auto err = rng.Init();
    if (err != ara::crypto::CryptoErrc::kNoError)
    {
        LOG_ERROR << "rng init failed";
        return err;
    }

    std::vector<uint8_t> randomInteger{};
    randomInteger.resize(size);

    err = rng.Generate(randomInteger.data(), randomInteger.size());
    if (err != ara::crypto::CryptoErrc::kNoError)
    {
        LOG_ERROR << "rng generate failed";
        return err;
    }

    // get publick key n

    RsaKey pub;
    err = mEncryptor.GetKey(&pub);
    if (err != ara::crypto::CryptoErrc::kNoError)
    {
        return err;
    }
    std::unique_ptr<RsaKey, int (*)(RsaKey*)> keyCleaner{&pub, &wc_FreeRsaKey};

    // Now bring the generated integer into the [0,n-1] range, i.e. randomInteger % n

    mp_int randInt;
    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    auto rc = mp_init(&randInt);
    if (rc != MP_OKAY)
    {
        LOG_WC_ERROR("mp_init", rc);
        return ara::crypto::CryptoErrc::kRuntimeFault;
    }
    std::unique_ptr<mp_int, void (*)(mp_int*)> randIntCleaner{&randInt, &mp_clear};

    rc = mp_read_unsigned_bin(&randInt,
                              randomInteger.data(),
                              static_cast<word32>(randomInteger.size()));
    if (rc != MP_OKAY)
    {
        LOG_WC_ERROR("mp_read_unsigned_bin", rc);
        return ara::crypto::CryptoErrc::kRuntimeFault;
    }

    mp_int normalizedRandInt;
    static_cast<void>(mp_init(&normalizedRandInt));
    std::unique_ptr<mp_int, void (*)(mp_int*)> normalizedRandIntCleaner{&normalizedRandInt,
                                                                        &mp_clear};

    rc = mp_mod(&randInt, &pub.n, &normalizedRandInt);
    if (rc != MP_OKAY)
    {
        LOG_WC_ERROR("mp_mod", rc);
        return ara::crypto::CryptoErrc::kRuntimeFault;
    }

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
    std::vector<uint8_t> randomInteger{};
    randomInteger.resize(iSize);

    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    auto err = generateRandomInteger(randomInteger.size(), randomInteger.data());
    if (err != ara::crypto::CryptoErrc::kNoError)
    {
        LOG_ERROR << "failed to generate random integer";
        return err;
    }

    // Insert the material to be used by key derivation on next call

    ksp::IKeyStorageProvider::CryptoMaterialContentPropertiesType contentProps{};
    contentProps.mObjectUid = Globals::Get().NextCOUID();
    contentProps.mAlgId = ara::crypto::CryptoAlgId{0U};
    contentProps.mObjectSize = randomInteger.size();
    contentProps.mContentAllowedUsage = ara::crypto::kAllowPrototypedOnly;
    contentProps.mObjectType = ara::crypto::CryptoObjectType::kUndefined;
    contentProps.mIsSession = true;
    contentProps.mIsExportable = true;
    contentProps.ContainerProps.TargetProvider =
        ara::crypto::ipc::crypto_providers::WOLFCRYPT_PROVIDER;

    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    const auto id =
        mKsp.InsertCryptoObject(contentProps, randomInteger.data(), randomInteger.size());
    if (!id)
    {
        LOG_ERROR << "insert failed:" << id.Error().Message();
        return static_cast<ara::crypto::CryptoErrc>(id.Error().Value());
    }

    outId = *id;

    // 2. Encrypt the random integer with Public key
    mEncCipherTxt.resize(api::utils::RSA_KEY_SIZE_256);

    size_t encCipherTxtSize{mEncCipherTxt.size()};
    err = mEncryptor.ProcessBlockWithoutPadding({randomInteger.data(), iSize},
                                                mEncCipherTxt.data(),
                                                encCipherTxtSize);
    if (err != ara::crypto::CryptoErrc::kNoError)
    {
        LOG_ERROR << "encryption failed";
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
    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    const auto kekData = mKsp.GetCryptoObjectData(iKeyGuid);
    if (!kekData)
    {
        LOG_ERROR << "failed to get kekData:" << kekData.Error().Message();
        return static_cast<ara::crypto::CryptoErrc>(kekData.Error().Value());
    }

    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    const auto keyingData = mKsp.GetCryptoObjectData(mKeyingDataId);
    if (!keyingData)
    {
        LOG_ERROR << "failed to get keyingData:" << keyingData.Error().Message();
        return static_cast<ara::crypto::CryptoErrc>(keyingData.Error().Value());
    }

    const std::string aHexIV{"A6A6A6A6A6A6A6A6"};
    // HEX to byte array with testing vectors
    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    const auto defaultIV = api::utils::bytes::fromHex(aHexIV);

    std::vector<std::uint8_t> wrappedKey{};
    wrappedKey.resize(api::utils::AES_WRAP_KEY_SIZE);
    // clang-format off
    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    auto rc = wc_AesKeyWrap(kekData->data(),
                           // coverity[autosar_cpp14_a4_7_1_violation] -> data loss not possible, buffer size cannot be > word32 max
                           static_cast<word32>(kekData->size()),
                           keyingData->data(),
                           // coverity[autosar_cpp14_a4_7_1_violation] -> data loss not possible, buffer size cannot be > word32 max
                           static_cast<word32>(keyingData->size()),
                           wrappedKey.data(),
                           // coverity[autosar_cpp14_a4_7_1_violation] -> data loss not possible, buffer size cannot be > word32 max
                           static_cast<word32>(wrappedKey.size()),
                           defaultIV.data());
    // clang-format on

    if (rc < 0)
    {
        LOG_WC_ERROR("wc_AesKeyWrap", rc);
        return ara::crypto::CryptoErrc::kRuntimeFault;
    }
    wrappedKey.resize(static_cast<size_t>(rc));

    // concatenate ciphertext and wrapped key to output

    ara::core::Span<uint8_t> outBuf{out, outSize};
    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    auto copyRes = ara::crypto::util::safemem::Copy(outBuf, mEncCipherTxt, mEncCipherTxt.size());
    if (!copyRes)
    {
        LOG_ERROR << "failed to copy ciphertext";
        return static_cast<ara::crypto::CryptoErrc>(copyRes.Error().Value());
    }

    // clang-format off
    // coverity[autosar_cpp14_m5_0_15_violation:FALSE] -> False positive - Arithmetic on pointer needed - PWI #62176
    // coverity[autosar_cpp14_a4_7_1_violation] Data loss not possible. safemem::Copy() will return an error if mEncCipherTxt.size() is > size of outBuf
    outBuf = {out + mEncCipherTxt.size(), outSize - mEncCipherTxt.size()};
    // clang-format on
    copyRes = ara::crypto::util::safemem::Copy(outBuf, wrappedKey, wrappedKey.size());
    if (!copyRes)
    {
        LOG_ERROR << "failed to copy wrapped key";
        return static_cast<ara::crypto::CryptoErrc>(copyRes.Error().Value());
    }

    // clang-format off
    // coverity[autosar_cpp14_a4_7_1_violation] -> data loss not possible, buffer size cannot be > size_t max
    outSize = mEncCipherTxt.size() + wrappedKey.size();
    // clang-format on

    return ara::crypto::CryptoErrc::kNoError;
}

ara::crypto::CryptoErrc KeyEncapsulatorImpl::AddKeyingData(const std::uint32_t keyId)
{
    mKeyingDataId = keyId;
    return ara::crypto::CryptoErrc::kNoError;
}

} // namespace wolfcrypt_provider
} // namespace providers
} // namespace crypto
} // namespace svc
