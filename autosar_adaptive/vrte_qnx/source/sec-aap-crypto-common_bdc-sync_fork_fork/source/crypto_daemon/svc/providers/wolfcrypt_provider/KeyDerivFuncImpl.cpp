/// @copyright  2017-2023 DENSO CORPORATION. All rights reserved.

#include "KeyDerivFuncImpl.hpp"

#include "AlgId.hpp"
#include "providers/wolfcrypt_provider/Globals.hpp"
#include "providers/wolfcrypt_provider/util/Conversions.hpp"
#include "providers/wolfcrypt_provider/util/Helpers.hpp"
#include "util/AdaptiveCryptoUtils.hpp"
#include "util/BytesUtil.hpp"
#include "util/CryptoLog.hpp"
#include "util/ksp/Helpers.hpp"
#include "wolfssl/wolfcrypt/hmac.h"
#include "wolfssl/wolfcrypt/pwdbased.h"

namespace svc
{
namespace crypto
{
namespace providers
{
namespace wolfcrypt_provider
{

KeyDerivFuncImpl::KeyDerivFuncImpl(const datastore::kdf::DataWrapper::Sptr& dataWrapper,
                                   ksp::IKeyStorageProvider& ksp,
                                   ara::crypto::CryptoAlgId algId):
    KeyDerivFunc(),
    mKsp{ksp},
    mDataWrapper{dataWrapper},
    mBlockCipher{ksp}
{
    mDataWrapper->SetAlgId(algId);
}

// clang-format off
// RULECHECKER_comment(3, 4, check_max_parameters, "Cannot reduce the number of parameters. Inherited from autosar interface", true);
// clang-format on
ara::crypto::CryptoErrc
KeyDerivFuncImpl::Init(const ara::crypto::CryptoAlgId targetAlgId,
                       const std::size_t targetKeySize,
                       const ara::crypto::AllowedUsageFlags targetAllowedUsage,
                       const ara::crypto::ReadOnlyMemRegion ctxLabel)
{
    mDataWrapper->SetTargetAlgId(targetAlgId);
    mDataWrapper->SetTargetKeySize(targetKeySize);
    mDataWrapper->SetTargetAllowedUsage(targetAllowedUsage);
    mDataWrapper->SetCtxLabel(ctxLabel);
    return ara::crypto::CryptoErrc::kNoError;
}

ara::crypto::CryptoErrc KeyDerivFuncImpl::AddSalt(const ara::crypto::ReadOnlyMemRegion salt)
{
    mDataWrapper->SetSalt(salt);
    return ara::crypto::CryptoErrc::kNoError;
}

ara::crypto::CryptoErrc KeyDerivFuncImpl::AddSecretSalt(const std::uint32_t seedId)
{
    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    const auto salt = mKsp.GetCryptoObjectData(seedId);
    if (!salt)
    {
        LOG_ERROR << "salt id is not valid";
        return static_cast<ara::crypto::CryptoErrc>(salt.Error().Value());
    }

    mDataWrapper->SetSalt(*salt);

    return ara::crypto::CryptoErrc::kNoError;
}

ara::crypto::CryptoErrc KeyDerivFuncImpl::ConfigIterations(const std::uint32_t iterations)
{
    mDataWrapper->SetIterations(iterations);
    return ara::crypto::CryptoErrc::kNoError;
}

ara::crypto::CryptoErrc KeyDerivFuncImpl::SetSourceKeyMaterial(const std::uint32_t keyId)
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

    mDataWrapper->SetSrcKMId(keyId);

    return ara::crypto::CryptoErrc::kNoError;
}

ara::crypto::CryptoErrc
KeyDerivFuncImpl::Derive(const bool isSession,
                         const bool isExportable,
                         ara::crypto::cryp::CryptoObject::COIdentifier& coid)
{
    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    auto data = mDataWrapper->Get();

    if (data.salt.empty())
    {
        LOG_ERROR << "salt is empty";
        return ara::crypto::CryptoErrc::kRuntimeFault;
    }

    if (data.algId == ara::crypto::CtxAlgId::AES_MP)
    {
        return deriveAESMP(data, coid, isSession, isExportable);
    }

    if (data.algId == ara::crypto::CtxAlgId::HKDF_SHA_1 ||
        data.algId == ara::crypto::CtxAlgId::HKDF_SHA_224 ||
        data.algId == ara::crypto::CtxAlgId::HKDF_SHA_256 ||
        data.algId == ara::crypto::CtxAlgId::HKDF_SHA_384 ||
        data.algId == ara::crypto::CtxAlgId::HKDF_SHA_512 ||
        data.algId == ara::crypto::CtxAlgId::HKDF_SHA3_224 ||
        data.algId == ara::crypto::CtxAlgId::HKDF_SHA3_256 ||
        data.algId == ara::crypto::CtxAlgId::HKDF_SHA3_384 ||
        data.algId == ara::crypto::CtxAlgId::HKDF_SHA3_512)

    {
        return deriveHKDF(data, coid, isSession, isExportable);
    }

    return derivePBKDF2(data, coid, isSession, isExportable);
}

// clang-format off
// RULECHECKER_comment(3, 4, check_max_parameters, "Cannot reduce the number any further", true)
// clang-format on
ara::crypto::CryptoErrc
KeyDerivFuncImpl::deriveAESMP(datastore::kdf::Data& data,
                              ara::crypto::cryp::CryptoObject::COIdentifier& coid,
                              bool isSession,
                              bool isExportable)
{
    // AES Miyaguchi-Preneel output key size is one block of 16 bytes

    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    const auto dataSrcKM = mKsp.GetCryptoObjectData(data.srcKmId);
    if (!dataSrcKM)
    {
        LOG_ERROR << "sourceKM not found";
        return static_cast<ara::crypto::CryptoErrc>(dataSrcKM.Error().Value());
    }

    if (dataSrcKM->empty())
    {
        LOG_ERROR << "sourceKM is empty";
        return ara::crypto::CryptoErrc::kRuntimeFault;
    }

    const std::array<std::uint8_t, api::utils::AES_BLOCK_SIZE_16> sheConst{{
        0x01U,
        mSheConst,
        0x53U,
        0x48U,
        0x45U,
        0x00U,
        0x80U,
        0x00U,
        0x00U,
        0x00U,
        0x00U,
        0x00U,
        0x00U,
        0x00U,
        0x00U,
        0xb0U,
    }};

    std::vector<uint8_t> paddedMessage{};
    // clang-format off
    // coverity[autosar_cpp14_a4_7_1_violation] -> data loss not possible, buffer size cannot be > size_t max
    paddedMessage.resize(dataSrcKM->size() + sheConst.size());
    // clang-format on

    static_cast<void>(memcpy(paddedMessage.data(), dataSrcKM->data(), dataSrcKM->size()));
    static_cast<void>(
        // coverity[autosar_cpp14_m5_0_15_violation:FALSE] -> False positive - Arithmetic on pointer needed - PWI #62176
        memcpy(paddedMessage.data() + dataSrcKM->size(), sheConst.data(), sheConst.size()));

    const size_t symmKeySize16{16U};

    std::vector<uint8_t> out{};
    out.resize(symmKeySize16);

    LOG_DEBUG << "MP Salt1" << api::utils::bytes::toHex(data.salt);

    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    auto err = mBlockCipher.SetKey(data.salt, true);
    if (err != ara::crypto::CryptoErrc::kNoError)
    {
        LOG_ERROR << "SetKey failed:" << MakeErrorCode(err, 0).Message();
        return err;
    }

    const ara::crypto::ReadOnlyMemRegion paddedMessageSpan{paddedMessage};

    static_cast<void>(mBlockCipher.ProcessBlocks(paddedMessageSpan.subspan(0U, 16U), out));

    // xor results
    // coverity[autosar_cpp14_a4_7_1_violation] -> Data loss not possible
    for (size_t i{0U}; i < AES_BLOCK_SIZE; i++)
    {
        data.salt[i] = out[i] ^ paddedMessage[i] ^ data.salt[i];
    }

    LOG_DEBUG << "MP Salt2" << api::utils::bytes::toHex(data.salt);

    err = mBlockCipher.SetKey(data.salt, true);
    if (err != ara::crypto::CryptoErrc::kNoError)
    {
        LOG_ERROR << "SetKey failed:" << MakeErrorCode(err, 0).Message();
        return err;
    }

    static_cast<void>(mBlockCipher.ProcessBlocks(paddedMessageSpan.subspan(16U, 16U), out));

    // xor results
    // coverity[autosar_cpp14_a4_7_1_violation] -> Data loss not possible
    for (size_t i{0U}; i < AES_BLOCK_SIZE; i++)
    {
        out[i] = (out[i] ^ paddedMessage[i + 16U]) ^ data.salt[i];
    }

    coid.mCouid = Globals::Get().NextCOUID();

    ksp::IKeyStorageProvider::CryptoMaterialContentPropertiesType outKeyContentProps{};
    outKeyContentProps.mObjectType = ara::crypto::CryptoObjectType::kSymmetricKey;
    outKeyContentProps.mObjectSize = symmKeySize16;
    outKeyContentProps.mContentAllowedUsage = ara::crypto::kAllowPrototypedOnly;
    outKeyContentProps.mAlgId = 0ULL;
    outKeyContentProps.mObjectUid = coid.mCouid;
    outKeyContentProps.ContainerProps.TargetProvider =
        ara::crypto::ipc::crypto_providers::WOLFCRYPT_PROVIDER;
    outKeyContentProps.mIsSession = isSession;
    outKeyContentProps.mIsExportable = isExportable;

    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    auto id = mKsp.InsertCryptoObject(outKeyContentProps, out.data(), out.size());
    if (!id)
    {
        LOG_ERROR << "insert failed:" << id.Error().Message();
        return static_cast<ara::crypto::CryptoErrc>(id.Error().Value());
    }

    coid.mHandleId = *id;

    mDataWrapper->SetSalt(data.salt);

    return ara::crypto::CryptoErrc::kNoError;
}

// clang-format off
// RULECHECKER_comment(3, 4, check_max_parameters, "Cannot reduce the number any further", true)
// clang-format on
ara::crypto::CryptoErrc
KeyDerivFuncImpl::derivePBKDF2(const datastore::kdf::Data& data,
                               ara::crypto::cryp::CryptoObject::COIdentifier& coid,
                               bool isSession,
                               bool isExportable)
{
    if (data.targetKeySize == 0U)
    {
        LOG_ERROR << "keyDerivedSize size is 0";
        return ara::crypto::CryptoErrc::kRuntimeFault;
    }

    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    const auto srcKM = mKsp.GetCryptoObjectData(data.srcKmId);
    if (!srcKM)
    {
        LOG_ERROR << "sourceKM not found";
        return static_cast<ara::crypto::CryptoErrc>(srcKM.Error().Value());
    }

    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    const auto srcKMContentProps = mKsp.GetCryptoObjectContentProps(data.srcKmId);
    if (!srcKMContentProps)
    {
        LOG_ERROR << "sourceKM not found";
        return static_cast<ara::crypto::CryptoErrc>(srcKMContentProps.Error().Value());
    }

    LOG_DEBUG << "iterations:" << data.iterations;
    LOG_DEBUG << "shaAlg:" << static_cast<int>(util::GetHashType(data.algId));
    LOG_DEBUG << "data.targetAlgId:" << data.targetAlgId;
    LOG_DEBUG << "keySize:" << data.targetKeySize;
    LOG_DEBUG << "salt:" << api::utils::bytes::toHex(data.salt);

    std::vector<uint8_t> out{};
    out.resize(data.targetKeySize);

    // clang-format off
    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    auto rc = wc_PBKDF2(out.data(),
                       srcKM->data(),
                       // coverity[autosar_cpp14_a4_7_1_violation] -> data loss not possible, buffer size cannot be > int max
                       static_cast<int>(srcKM->size()),
                       data.salt.data(),
                       // coverity[autosar_cpp14_a4_7_1_violation] -> data loss not possible, buffer size cannot be > int max
                       static_cast<int>(data.salt.size()),
                       // coverity[autosar_cpp14_a4_7_1_violation] -> data loss not possible, buffer size cannot be > int max
                       static_cast<int>(data.iterations),
                       // coverity[autosar_cpp14_a4_7_1_violation] -> data loss not possible, buffer size cannot be > int max
                       static_cast<int>(data.targetKeySize),
                       util::GetHashType(data.algId));
    // clang-format on

    if (rc < 0)
    {
        LOG_WC_ERROR("wc_PBKDF2", rc);
        return ara::crypto::CryptoErrc::kRuntimeFault;
    }

    coid.mCouid = Globals::Get().NextCOUID();

    ksp::IKeyStorageProvider::CryptoMaterialContentPropertiesType outKeyContentProps{};
    outKeyContentProps.mObjectType = ara::crypto::CryptoObjectType::kSymmetricKey;
    outKeyContentProps.mObjectSize = out.size();
    outKeyContentProps.mContentAllowedUsage = data.targetAllowedUsage;
    outKeyContentProps.mAlgId = data.targetAlgId;
    outKeyContentProps.mObjectUid = coid.mCouid;
    outKeyContentProps.ContainerProps.TargetProvider =
        ara::crypto::ipc::crypto_providers::WOLFCRYPT_PROVIDER;
    outKeyContentProps.mIsSession = isSession;
    outKeyContentProps.mIsExportable = isExportable;

    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    const auto id = mKsp.InsertCryptoObject(outKeyContentProps, out.data(), out.size());
    if (!id)
    {
        LOG_ERROR << "insert failed:" << id.Error().Message();
        return static_cast<ara::crypto::CryptoErrc>(id.Error().Value());
    }

    coid.mHandleId = *id;

    return ara::crypto::CryptoErrc::kNoError;
}

// clang-format off
// RULECHECKER_comment(3, 4, check_max_parameters, "Cannot reduce the number any further", true)
// clang-format on
ara::crypto::CryptoErrc
KeyDerivFuncImpl::deriveHKDF(const datastore::kdf::Data& data,
                             ara::crypto::cryp::CryptoObject::COIdentifier& coid,
                             bool isSession,
                             bool isExportable)
{
    if (data.targetKeySize == 0U)
    {
        LOG_ERROR << "keyDerivedSize size is 0";
        return ara::crypto::CryptoErrc::kRuntimeFault;
    }

    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    const auto srcKM = mKsp.GetCryptoObjectData(data.srcKmId);
    if (!srcKM)
    {
        LOG_ERROR << "sourceKM not found";
        return static_cast<ara::crypto::CryptoErrc>(srcKM.Error().Value());
    }

    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    const auto srcKMContentProps = mKsp.GetCryptoObjectContentProps(data.srcKmId);
    if (!srcKMContentProps)
    {
        LOG_ERROR << "sourceKM not found";
        return static_cast<ara::crypto::CryptoErrc>(srcKMContentProps.Error().Value());
    }

    LOG_DEBUG << "shaAlg:" << static_cast<int>(util::GetHashType(data.algId));
    LOG_DEBUG << "data.targetAlgId:" << data.targetAlgId;
    LOG_DEBUG << "keySize:" << data.targetKeySize;
    LOG_DEBUG << "salt:" << api::utils::bytes::toHex(data.salt);
    LOG_DEBUG << "info:" << api::utils::bytes::toHex(data.ctxLabel);

    std::vector<uint8_t> out{};
    out.resize(data.targetKeySize);

    // clang-format off
    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    auto rc = wc_HKDF(util::GetHashType(data.algId),
                     srcKM->data(),
                     // coverity[autosar_cpp14_a4_7_1_violation] -> data loss not possible, buffer size cannot be > word32 max
                     static_cast<word32>(srcKM->size()),
                     data.salt.data(),
                     // coverity[autosar_cpp14_a4_7_1_violation] -> data loss not possible, buffer size cannot be > word32 max
                     static_cast<word32>(data.salt.size()),
                     data.ctxLabel.data(),
                     // coverity[autosar_cpp14_a4_7_1_violation] -> data loss not possible, buffer size cannot be > word32 max
                     static_cast<word32>(data.ctxLabel.size()),
                     out.data(),
                     // coverity[autosar_cpp14_a4_7_1_violation] -> data loss not possible, buffer size cannot be > word32 max
                     static_cast<word32>(out.size()));
    // clang-format on

    if (rc < 0)
    {
        LOG_WC_ERROR("wc_HKDF", rc);
        return ara::crypto::CryptoErrc::kRuntimeFault;
    }

    coid.mCouid = Globals::Get().NextCOUID();

    ksp::IKeyStorageProvider::CryptoMaterialContentPropertiesType outKeyContentProps{};
    outKeyContentProps.mObjectType = ara::crypto::CryptoObjectType::kSymmetricKey;
    outKeyContentProps.mObjectSize = out.size();
    outKeyContentProps.mContentAllowedUsage = data.targetAllowedUsage;
    outKeyContentProps.mAlgId = data.targetAlgId;
    outKeyContentProps.mObjectUid = coid.mCouid;
    outKeyContentProps.ContainerProps.TargetProvider =
        ara::crypto::ipc::crypto_providers::WOLFCRYPT_PROVIDER;
    outKeyContentProps.mIsSession = isSession;
    outKeyContentProps.mIsExportable = isExportable;

    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    const auto id = mKsp.InsertCryptoObject(outKeyContentProps, out.data(), out.size());
    if (!id)
    {
        LOG_ERROR << "insert failed:" << id.Error().Message();
        return static_cast<ara::crypto::CryptoErrc>(id.Error().Value());
    }

    coid.mHandleId = *id;

    return ara::crypto::CryptoErrc::kNoError;
}

} // namespace wolfcrypt_provider
} // namespace providers
} // namespace crypto
} // namespace svc
