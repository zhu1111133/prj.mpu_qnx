/// @copyright  2017-2023 DENSO CORPORATION. All rights reserved.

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

KeyDecapsulatorImpl::KeyDecapsulatorImpl(ksp::IKeyStorageProvider& ksp):
    KeyDecapsulator(),
    mDecryptor{ksp},
    mKsp{ksp}
{
}

KeyDecapsulatorImpl::~KeyDecapsulatorImpl()
{
    static_cast<void>(mKsp.DecrementRefCountCryptoObject(mActivePrivKeyId));
}

ara::crypto::CryptoErrc KeyDecapsulatorImpl::SetKey(const std::uint32_t keyId)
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
    auto res = util::ksp::ExtendKeyLifetime(mKsp, mActivePrivKeyId, keyId);
    if (!res)
    {
        LOG_ERROR << "failed to extend lifetime:" << keyId << res.Error().Message();
        return static_cast<ara::crypto::CryptoErrc>(res.Error().Value());
    }

    mActivePrivKeyId = keyId;
    return mDecryptor.SetKey(keyId);
}

// clang-format off
// RULECHECKER_comment(3, 10, check_max_parameters, "Cannot reduce the number of parameters. Inherited from autosar interface", true);
// clang-format on
ara::crypto::CryptoErrc
KeyDecapsulatorImpl::DecapsulateSeed(const ara::crypto::ReadOnlyMemRegion in,
                                     std::uint32_t& objId,
                                     size_t& objSize,
                                     ara::crypto::CryptoObjectUid& objUid)
{
    std::array<std::uint8_t, api::utils::kEncapsulateRngSize> out{};
    objSize = out.size();

    constexpr size_t cipherTxtSize = api::utils::RSA_KEY_SIZE_256;

    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    auto err =
        mDecryptor.ProcessBlockWithoutPadding({in.data(), cipherTxtSize}, out.data(), objSize);
    if (err != ara::crypto::CryptoErrc::kNoError)
    {
        LOG_ERROR << "decryption failed";
        return err;
    }

    objUid = Globals::Get().NextCOUID();

    ksp::IKeyStorageProvider::CryptoMaterialContentPropertiesType contentProps{};
    contentProps.mObjectUid = objUid;
    contentProps.mAlgId = ara::crypto::CryptoAlgId{0U};
    contentProps.mObjectSize = objSize;
    contentProps.mContentAllowedUsage = ara::crypto::kAllowPrototypedOnly;
    contentProps.mObjectType = ara::crypto::CryptoObjectType::kSecretSeed;
    contentProps.mIsSession = true;
    contentProps.mIsExportable = true;
    contentProps.ContainerProps.TargetProvider =
        ara::crypto::ipc::crypto_providers::WOLFCRYPT_PROVIDER;

    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    auto id = mKsp.InsertCryptoObject(contentProps, out.data(), objSize);
    if (!id)
    {
        LOG_ERROR << "insert failed:" << id.Error().Message();
        return static_cast<ara::crypto::CryptoErrc>(id.Error().Value());
    }

    objId = *id;

    return ara::crypto::CryptoErrc::kNoError;
}

// clang-format off
// RULECHECKER_comment(3, 10, check_max_parameters, "Cannot reduce the number of parameters. Inherited from autosar interface", true);
// clang-format on
ara::crypto::CryptoErrc
KeyDecapsulatorImpl::DecapsulateKey(const ara::crypto::ReadOnlyMemRegion in,
                                    const std::uint64_t kdfId,
                                    const ara::crypto::CryptoAlgId kekAlgId,
                                    const ara::crypto::CryptoAlgId keyingDataAlgId,
                                    const ara::crypto::AllowedUsageFlags allowedUsage,
                                    std::uint32_t& objId,
                                    size_t& objSize,
                                    ara::crypto::CryptoObjectUid& objUid)
{
    static_cast<void>(kekAlgId); // static_cast added to avoid SCA warnings (unused_parameter)

    std::uint32_t materialId{0U};

    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    auto err = decapsulateSetMaterial(in, materialId);
    if (err != ara::crypto::CryptoErrc::kNoError)
    {
        LOG_ERROR << "decapsulateSetMaterial failed";
        return err;
    }
    util::ksp::CryptoObjectCleanup materialCleaner{mKsp, materialId};

    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    auto kdfDataWrapper = datastore::GetInstance().Kdf.Get(kdfId);

    if (kdfDataWrapper == nullptr)
    {
        LOG_ERROR << "kdfDataWrapper is nullptr";
        return ara::crypto::CryptoErrc::kRuntimeFault;
    }

    kdfDataWrapper->SetSrcKMId(materialId);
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
    util::ksp::CryptoObjectCleanup kekCleaner{mKsp, coid.mHandleId};

    err =
        decapsulateMaterial(coid.mHandleId, keyingDataAlgId, allowedUsage, objId, objSize, objUid);
    if (err != ara::crypto::CryptoErrc::kNoError)
    {
        LOG_ERROR << "decapsulateMaterial failed";
        return err;
    }

    return ara::crypto::CryptoErrc::kNoError;
}

ara::crypto::CryptoErrc
KeyDecapsulatorImpl::decapsulateSetMaterial(const ara::crypto::ReadOnlyMemRegion in,
                                            std::uint32_t& oKeyId)
{
    LOG_DEBUG << "inSize:" << in.size();

    const std::size_t minInSize{api::utils::RSA_KEY_SIZE_256 + api::utils::AES_WRAP_KEY_SIZE};
    if (in.size() < minInSize)
    {
        LOG_ERROR << "input buffer is too small";
        return ara::crypto::CryptoErrc::kRuntimeFault;
    }

    const size_t cipherTxtSize{api::utils::RSA_KEY_SIZE_256};

    size_t randIntSize{api::utils::kEncapsulateRngSize};
    std::vector<std::uint8_t> randInt{};
    randInt.resize(randIntSize);

    // 2. Decrypt cipher text with private key

    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    auto err = mDecryptor.ProcessBlockWithoutPadding({in.data(), cipherTxtSize},
                                                     randInt.data(),
                                                     randIntSize);
    if (err != ara::crypto::CryptoErrc::kNoError)
    {
        LOG_ERROR << "decryption failed";
        return err;
    }
    randInt.resize(randIntSize);

    ksp::IKeyStorageProvider::CryptoMaterialContentPropertiesType contentProps{};
    contentProps.mObjectUid = Globals::Get().NextCOUID();
    contentProps.mAlgId = ara::crypto::CryptoAlgId{0U};
    contentProps.mObjectSize = randIntSize;
    contentProps.mContentAllowedUsage = ara::crypto::kAllowPrototypedOnly;
    contentProps.mObjectType = ara::crypto::CryptoObjectType::kUndefined;
    contentProps.mIsSession = true;
    contentProps.mIsExportable = true;
    contentProps.ContainerProps.TargetProvider =
        ara::crypto::ipc::crypto_providers::WOLFCRYPT_PROVIDER;

    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    auto id = mKsp.InsertCryptoObject(contentProps, randInt.data(), randIntSize);
    if (!id)
    {
        LOG_ERROR << "insert failed:" << id.Error().Message();
        return static_cast<ara::crypto::CryptoErrc>(id.Error().Value());
    }

    oKeyId = *id;

    mEncCipherTxt.resize(api::utils::AES_WRAP_KEY_SIZE);

    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    auto copyRes = ara::crypto::util::safemem::Copy(mEncCipherTxt,
                                                    in.subspan(cipherTxtSize),
                                                    mEncCipherTxt.size());
    if (!copyRes)
    {
        LOG_ERROR << "failed to copy";
        return static_cast<ara::crypto::CryptoErrc>(copyRes.Error().Value());
    }

    return ara::crypto::CryptoErrc::kNoError;
}

// clang-format off
// RULECHECKER_comment(2, 11, check_max_parameters, "Cannot reduce the number any further", true)
// clang-format on
ara::crypto::CryptoErrc
KeyDecapsulatorImpl::decapsulateMaterial(const std::uint32_t kekId,
                                         const ara::crypto::CryptoAlgId keyingDataAlgId,
                                         const ara::crypto::AllowedUsageFlags allowedUsage,
                                         std::uint32_t& keyId,
                                         size_t& keySize,
                                         ara::crypto::CryptoObjectUid& couid)
{
    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    auto kekData = mKsp.GetCryptoObjectData(kekId);
    if (!kekData)
    {
        LOG_ERROR << "failed to get key: " << kekData.Error().Message();
        return static_cast<ara::crypto::CryptoErrc>(kekData.Error().Value());
    }

    // 3. Derivation of the integer has been done through KDF in API call
    // 4. Unwrap the wrapped keying data

    std::vector<std::uint8_t> keyingData{};
    keyingData.resize(kekData->size());

    std::string aHexIV{"A6A6A6A6A6A6A6A6"};
    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    auto defaultIV = api::utils::bytes::fromHex(aHexIV);

    // clang-format off
    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    auto rc = wc_AesKeyUnWrap(kekData->data(),
                             // coverity[autosar_cpp14_a4_7_1_violation] -> data loss not possible, buffer size cannot be > word32 max
                             static_cast<word32>(kekData->size()),
                             mEncCipherTxt.data(),
                             // coverity[autosar_cpp14_a4_7_1_violation] -> data loss not possible, buffer size cannot be > word32 max
                             static_cast<word32>(mEncCipherTxt.size()),
                             keyingData.data(),
                             // coverity[autosar_cpp14_a4_7_1_violation] -> data loss not possible, buffer size cannot be > word32 max
                             static_cast<word32>(keyingData.size()),
                             defaultIV.data());
    // clang-format on

    if (rc < 0)
    {
        LOG_WC_ERROR("wc_AesKeyUnWrap", rc);
        return ara::crypto::CryptoErrc::kRuntimeFault;
    }

    // 5. Output the keying data as a Symmetic key

    couid = providers::wolfcrypt_provider::Globals::Get().NextCOUID();

    keySize = keyingData.size();

    ksp::IKeyStorageProvider::CryptoMaterialContentPropertiesType contentProps{};
    contentProps.mObjectUid = couid;
    contentProps.mAlgId = keyingDataAlgId;
    contentProps.mObjectSize = keyingData.size();
    contentProps.mContentAllowedUsage = allowedUsage;
    contentProps.mObjectType = ara::crypto::CryptoObjectType::kSymmetricKey;
    contentProps.mIsSession = true;
    contentProps.mIsExportable = true;
    contentProps.ContainerProps.TargetProvider =
        ara::crypto::ipc::crypto_providers::WOLFCRYPT_PROVIDER;

    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    auto id = mKsp.InsertCryptoObject(contentProps, keyingData.data(), keyingData.size());
    if (!id)
    {
        LOG_ERROR << "private key insert failed: " << id.Error().Message();
        return static_cast<ara::crypto::CryptoErrc>(id.Error().Value());
    }

    keyId = *id;

    return ara::crypto::CryptoErrc::kNoError;
}

} // namespace wolfcrypt_provider
} // namespace providers
} // namespace crypto
} // namespace svc
