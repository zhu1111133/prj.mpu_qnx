/// @copyright  2017-2023 DENSO CORPORATION. All rights reserved.

#include "SHEImpl.hpp"
#include "AlgId.hpp"
#include "CryptoLog.hpp"
#include "config/ConfigFactory.hpp"
#include "datastore/DataStore.hpp"
#include "providers/wolfcrypt_provider/KeyDerivFuncImpl.hpp"
#include "providers/wolfcrypt_provider/MacImpl.hpp"
#include "providers/wolfcrypt_provider/StreamCipherImpl.hpp"
#include "util/ksp/CryptoObjectCleanup.hpp"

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

ara::core::Result<uint32_t>
DeriveKey(ksp::IKeyStorageProvider& ksp, uint32_t srcKmId, uint8_t constant)
{
    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    const auto kdfDataWrap = std::make_shared<datastore::kdf::DataWrapper>();

    kdfDataWrap->SetSrcKMId(srcKmId);
    kdfDataWrap->SetTargetAlgId(ara::crypto::KeyAlgId::kAes128);

    providers::wolfcrypt_provider::KeyDerivFuncImpl kdf{kdfDataWrap,
                                                        ksp,
                                                        ara::crypto::CtxAlgId::AES_MP};

    constexpr std::array<uint8_t, 16> salt{
        {0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U},
    };

    static_cast<void>(kdf.AddSalt(salt));

    static_cast<void>(kdf.SetSHEConst(constant));

    ara::crypto::cryp::CryptoObject::COIdentifier coid{};

    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    const auto err = kdf.Derive(true, true, coid);
    if (err != ara::crypto::CryptoErrc::kNoError)
    {
        LOG_ERROR << "kdf.Derive failed:" << MakeErrorCode(err, 0).Message();
        return ara::core::Result<uint32_t>::FromError(err);
    }

    LOG_DEBUG << "K id:" << coid.mHandleId;

    return coid.mHandleId;
}

ara::crypto::CryptoErrc GenerateCMAC(providers::wolfcrypt_provider::MacImpl& mac,
                                     uint32_t keyId,
                                     ara::crypto::ReadOnlyMemRegion msg)
{
    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    auto err = mac.SetKey(keyId, ara::crypto::CryptoTransform::kMacGenerate);
    if (err != ara::crypto::CryptoErrc::kNoError)
    {
        LOG_ERROR << "mac.SetKey failed:" << MakeErrorCode(err, 0).Message();
        return err;
    }

    err = mac.Update(msg);
    if (err != ara::crypto::CryptoErrc::kNoError)
    {
        LOG_ERROR << "mac.Update failed:" << MakeErrorCode(err, 0).Message();
        return err;
    }

    size_t size{0U};
    ara::crypto::cryp::CryptoObject::COIdentifier coid{};

    err = mac.Finish(false, size, coid);
    if (err != ara::crypto::CryptoErrc::kNoError)
    {
        LOG_ERROR << "mac.Finish failed:", MakeErrorCode(err, 0).Message();
        return err;
    }

    return ara::crypto::CryptoErrc::kNoError;
}

// clang-format off
// RULECHECKER_comment(2, 5, check_max_parameters, "Cannot reduce the number any further", true)
// clang-format on
ara::crypto::CryptoErrc VerifyM3(ksp::IKeyStorageProvider& ksp,
                                 uint32_t k2,
                                 ara::crypto::ReadOnlyMemRegion m1m2,
                                 ara::crypto::ReadOnlyMemRegion m3)
{
    providers::wolfcrypt_provider::MacImpl mac{ksp, ara::crypto::CtxAlgId::CMAC_AES_128};

    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    auto err = GenerateCMAC(mac, k2, m1m2);
    if (err != ara::crypto::CryptoErrc::kNoError)
    {
        LOG_ERROR << "failed to generate cmac:" << MakeErrorCode(err, 0).Message();
        return err;
    }

    bool cmacCmp{false};
    const size_t offset{0};
    err = mac.Compare(m3, offset, cmacCmp);

    if (!cmacCmp)
    {
        LOG_ERROR << "M3 not valid: CMAC compare failed";

        std::array<uint8_t, 16> digest{};
        size_t digestSize{digest.size()};
        err = mac.GetDigest(digest.data(), digestSize);

        LOG_ERROR << "CMAC DIGEST:" << api::utils::bytes::toHex(digest);
        LOG_ERROR << "M3         :" << api::utils::bytes::toHex(m3);

        static_cast<void>(err);

        return ara::crypto::CryptoErrc::kAuthTagNotValid;
    }

    return err;
}

// clang-format off
// RULECHECKER_comment(2, 5, check_max_parameters, "Cannot reduce the number any further", true)
// clang-format on
ara::crypto::CryptoErrc DecryptM2(ksp::IKeyStorageProvider& ksp,
                                  uint32_t k1,
                                  ara::crypto::ReadOnlyMemRegion m2,
                                  ara::crypto::ReadWriteMemRegion decryptedM2)
{
    providers::wolfcrypt_provider::StreamCipherImpl cbc{ksp,
                                                        ara::crypto::CtxAlgId::CBC_AES_128_PKCS7};

    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    auto err = cbc.SetKey(k1, ara::crypto::CryptoTransform::kDecrypt);
    if (err != ara::crypto::CryptoErrc::kNoError)
    {
        LOG_ERROR << "cbc.SetKey failed:" << MakeErrorCode(err, 0).Message();
        return err;
    }

    constexpr std::array<uint8_t, 16>
        iv{0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U};

    err = cbc.Start(iv);
    if (err != ara::crypto::CryptoErrc::kNoError)
    {
        LOG_ERROR << "cbc.SetIv failed:" << MakeErrorCode(err, 0).Message();
        return err;
    }

    err = cbc.ProcessBlocks({m2.data(), m2.size()}, decryptedM2);
    if (err != ara::crypto::CryptoErrc::kNoError)
    {
        LOG_ERROR << "cbc.Decrypt failed:" << MakeErrorCode(err, 0).Message();
        return err;
    }

    LOG_DEBUG << "decrypted M2:" << api::utils::bytes::toHex(decryptedM2);

    return ara::crypto::CryptoErrc::kNoError;
}

// clang-format off
// RULECHECKER_comment(2, 5, check_max_parameters, "Cannot reduce the number any further", true)
// clang-format on
ara::crypto::CryptoErrc GenerateM4(ksp::IKeyStorageProvider& ksp,
                                   uint32_t k3,
                                   ara::crypto::ReadOnlyMemRegion m1,
                                   ara::crypto::ReadOnlyMemRegion decryptedM2,
                                   ara::crypto::ReadWriteMemRegion m4)
{
    // 3 bytes CID + 13 bytes M4Const
    std::array<uint8_t, 16> m4_{{
        0x00U,
        0x00U,
        0x00U,
        0x08U,
        0x00U,
        0x00U,
        0x00U,
        0x00U,
        0x00U,
        0x00U,
        0x00U,
        0x00U,
        0x00U,
        0x00U,
        0x00U,
        0x00U,
    }};

    static_cast<void>(std::memcpy(m4.data(), m1.data(), m1.size()));

    for (size_t i{0U}; i < 4U; i++)
    {
        if (i < 3U)
        {
            m4_[i] = decryptedM2[i];
        }
        else
        {
            m4_[i] = (decryptedM2[i] & 0xf0U) | 0x08U;
        }
    }

    LOG_DEBUG << "(CID | 0x8000000000000000000000000):" << api::utils::bytes::toHex(m4_);

    providers::wolfcrypt_provider::BlockCipherImpl blk{ksp};

    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    auto err = blk.SetKey(k3, ara::crypto::CryptoTransform::kEncrypt);
    if (err != ara::crypto::CryptoErrc::kNoError)
    {
        LOG_ERROR << "blk.SetKey failed:" << MakeErrorCode(err, 0).Message();
        return err;
    }

    err = blk.ProcessBlocks(m4_, m4.subspan(static_cast<size_t>(16), static_cast<size_t>(16)));
    if (err != ara::crypto::CryptoErrc::kNoError)
    {
        LOG_ERROR << "blk.ProcessBlocks failed:" << MakeErrorCode(err, 0).Message();
        return err;
    }

    LOG_DEBUG << "M4:" << api::utils::bytes::toHex(m4);

    return ara::crypto::CryptoErrc::kNoError;
}

// clang-format off
// RULECHECKER_comment(2, 5, check_max_parameters, "Cannot reduce the number any further", true)
// clang-format on
ara::crypto::CryptoErrc GenerateM5(ksp::IKeyStorageProvider& ksp,
                                   uint32_t k4,
                                   ara::crypto::ReadOnlyMemRegion m4,
                                   ara::crypto::ReadWriteMemRegion m5)
{
    providers::wolfcrypt_provider::MacImpl mac{ksp, ara::crypto::CtxAlgId::CMAC_AES_128};

    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    auto err = GenerateCMAC(mac, k4, m4);
    if (err != ara::crypto::CryptoErrc::kNoError)
    {
        LOG_ERROR << "failed to generate cmac:" << MakeErrorCode(err, 0).Message();
        return err;
    }

    size_t m5Size{m5.size()};

    err = mac.GetDigest(m5.data(), m5Size);

    LOG_DEBUG << "M5:" << api::utils::bytes::toHex(m5);

    static_cast<void>(err);

    return ara::crypto::CryptoErrc::kNoError;
}

} // namespace

SHEImpl::SHEImpl(ksp::IKeyStorageProvider& ksp): mKsp{ksp}
{
}

// clang-format off
// RULECHECKER_comment(5, 7, check_max_cyclomatic_complexity, "Complexity cannot be reduced", true)
// RULECHECKER_comment(4, 7, check_max_instructions, "Cannot reduce the number of instructions", true)
// RULECHECKER_comment(3, 7, check_max_maintainable_code_lines, "Cannot reduce the number of lines any further", true)
// RULECHECKER_comment(2, 7, check_max_parameters, "Cannot reduce the number any further", true)
// clang-format on
ara::core::Result<void>
SHEImpl::Update(ara::crypto::ReadOnlyMemRegion input,
                uint64_t wrapperCtxId,
                ksp::IOInterfaceHandleType& dest,
                ara::crypto::ReadWriteMemRegion output,
                ksp::IKeyStorageProvider::CryptoMaterialContentPropertiesType& contentProps)
{
    // coverity[autosar_cpp14_a4_7_1_violation] -> Data loss not possible
    constexpr size_t kExpectedInputSize{16U + 32U + 16U}; // m1 + m2 + m3

    if (input.size() != kExpectedInputSize)
    {
        LOG_ERROR << "invalid input size" << input.size();
        return ara::core::Result<void>::FromError(ara::crypto::CryptoErrc::kInvalidInputSize);
    }

    // coverity[autosar_cpp14_a4_7_1_violation] -> Data loss not possible
    constexpr size_t kExpectedOutputSize{32U + 16U}; // m4 + m5

    if (output.size() < kExpectedOutputSize)
    {
        LOG_ERROR << "invalid output size", input.size();
        return ara::core::Result<void>::FromError(ara::crypto::CryptoErrc::kInvalidInputSize);
    }

    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    const auto m1m2 = input.subspan(0U, 48U);
    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    const auto m1 = input.subspan(0U, 16U);
    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    const auto m2 = input.subspan(16U, 32U);
    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    const auto m3 = input.subspan(48U);

    LOG_DEBUG << "m1m2:" << api::utils::bytes::toHex(m1m2);
    LOG_DEBUG << "m1:" << api::utils::bytes::toHex(m1);
    LOG_DEBUG << "m2:" << api::utils::bytes::toHex(m2);
    LOG_DEBUG << "m3:" << api::utils::bytes::toHex(m3);

    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    auto ioiValidRes = mKsp.IsIOInterfaceValid(dest);
    if (!ioiValidRes.HasValue())
    {
        LOG_ERROR << "dest IOInterface is unknown";
        return ara::core::Result<void>::FromError(ara::crypto::CryptoErrc::kUnreservedResource);
    }
    if (!ioiValidRes.Value())
    {
        LOG_ERROR << "dest IOInterface is not valid";
        return ara::core::Result<void>::FromError(ara::crypto::CryptoErrc::kModifiedResource);
    }

    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    const auto wrapperData = datastore::GetInstance().KeyWrapper.Get(wrapperCtxId);
    if (!wrapperData)
    {
        LOG_ERROR << "wrapperCtxId not found:" << wrapperCtxId;
        return ara::core::Result<void>::FromError(ara::crypto::CryptoErrc::kIncompleteArgState);
    }

    const std::uint32_t authKeyId{wrapperData->Get().KeyId};

    // check if authKeyId is valid
    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    const auto authKeyData = mKsp.GetCryptoObjectData(authKeyId);
    if (!authKeyData)
    {
        LOG_ERROR << "failed to retrieve authKey:" << authKeyData.Error().Message();
        return ara::core::Result<void>::FromError(authKeyData.Error());
    }

    // derive K1
    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    const auto k1 = DeriveKey(mKsp, authKeyId, 0x01U);
    if (!k1)
    {
        LOG_ERROR << "failed to derive K1:" << k1.Error().Message();
        return ara::core::Result<void>::FromError(k1.Error());
    }
    util::ksp::CryptoObjectCleanup k1Cleaner{mKsp, *k1};

    // derive K2
    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    const auto k2 = DeriveKey(mKsp, authKeyId, 0x02U);
    if (!k2)
    {
        LOG_ERROR << "failed to derive K2:" << k2.Error().Message();
        return ara::core::Result<void>::FromError(k2.Error());
    }
    util::ksp::CryptoObjectCleanup k2Cleaner{mKsp, *k2};

    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    auto err = VerifyM3(mKsp, *k2, m1m2, m3);
    if (err != ara::crypto::CryptoErrc::kNoError)
    {
        LOG_ERROR << "failed to verify M3:" << MakeErrorCode(err, 0).Message();
        return ara::core::Result<void>::FromError(err);
    }

    std::array<uint8_t, 32> decryptedM2{};

    // clang-format off
    // RULECHECKER_comment(2, 1, check_underlying_cvalue_conversion, "False positive: Span initialization from std containers, see PWI #39591 #43427", false);
    // clang-format on
    err = DecryptM2(mKsp, *k1, m2, decryptedM2);
    if (err != ara::crypto::CryptoErrc::kNoError)
    {
        LOG_ERROR << "failed to decrypt M2:" << MakeErrorCode(err, 0).Message();
        return ara::core::Result<void>::FromError(err);
    }

    // decrypted M2 format(32 bytes):
    // Cid = 28 bits (update counter)
    // Fid = 5 bits  (key flags)
    //     = WRITE_PROTECTION | BOOT_PROTECTION | DEBUGGER_PROTECTION | KEY_USAGE | WILDCARD
    // 0   = 95 bits (reserved)
    // Key = 128 bits (new key material)

    // TODO: Check if CID(update counter) is > current counter, if it is => set it in keystore

    // true if KEY_USAGE bit(i.e bit 1 of byte 4 of decrypted M2) is 0
    const bool isKeyUsageForEncryption{(decryptedM2[3U] & 0b00000001U) == 0U};

    // set correct usage based on received KEY_USAGE
    const std::uint32_t allowedUsage{
        (isKeyUsageForEncryption) ?
            static_cast<ara::crypto::AllowedUsageFlags>(ara::crypto::kAllowDataEncryption |
                                                        ara::crypto::kAllowDataDecryption) :
            static_cast<ara::crypto::AllowedUsageFlags>(ara::crypto::kAllowSignature |
                                                        ara::crypto::kAllowVerification)};

    contentProps = {};
    contentProps.mObjectUid = {};
    contentProps.mAlgId = ara::crypto::KeyAlgId::kAes128;
    contentProps.mObjectSize = std::size_t{16U};
    contentProps.mContentAllowedUsage = allowedUsage;
    contentProps.mObjectType = ara::crypto::CryptoObjectType::kSymmetricKey;
    contentProps.mIsSession = false;
    contentProps.mIsExportable = true;
    contentProps.ContainerProps.TargetProvider =
        ara::crypto::ipc::crypto_providers::WOLFCRYPT_PROVIDER;

    // Store new key material (bytes 16 - 32 of decrypted M2)

    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    // coverity[autosar_cpp14_m5_0_15_violation:FALSE] -> False positive - Arithmetic on pointer needed - PWI #62176
    const auto res =
        mKsp.SetIOInterfaceData(dest,
                                {contentProps, {(decryptedM2.begin() + 16), decryptedM2.end()}});
    if (!res)
    {
        LOG_ERROR << "mKsp.SetIOInterfaceData failed:" << res.Error().Message();
        return ara::core::Result<void>::FromError(res.Error());
    }

    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    const auto newKeyId =
        mKsp.LoadFromIOInterface(dest, ara::crypto::CryptoObjectType::kSymmetricKey);
    if (!newKeyId)
    {
        LOG_ERROR << "could not load new key:" << newKeyId.Error().Message();
        return ara::core::Result<void>::FromError(newKeyId.Error());
    }
    util::ksp::CryptoObjectCleanup ioiResourceIdCleaner{mKsp, *newKeyId};

    // derive K3
    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    const auto k3 = DeriveKey(mKsp, *newKeyId, 0x01U);
    if (!k3)
    {
        LOG_ERROR << "failed to derive K3:" << k3.Error().Message();
        return ara::core::Result<void>::FromError(k3.Error());
    }
    util::ksp::CryptoObjectCleanup k3Cleaner{mKsp, *k3};

    // derive K4
    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    const auto k4 = DeriveKey(mKsp, *newKeyId, 0x02U);
    if (!k4)
    {
        LOG_ERROR << "failed to derive K4:" << k4.Error().Message();
        return ara::core::Result<void>::FromError(k4.Error());
    }
    util::ksp::CryptoObjectCleanup k4Cleaner{mKsp, *k4};

    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    const auto m4 = output.subspan(0U, 32U);
    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    const auto m5 = output.subspan(32U, 16U);

    // clang-format off
    // RULECHECKER_comment(2, 1, check_underlying_cvalue_conversion, "False positive: Span initialization from std containers, see PWI #39591 #43427", false);
    // clang-format on
    err = GenerateM4(mKsp, *k3, m1, decryptedM2, m4);
    if (err != ara::crypto::CryptoErrc::kNoError)
    {
        LOG_ERROR << "failed to generate M4:" << MakeErrorCode(err, 0).Message();
        return ara::core::Result<void>::FromError(err);
    }

    // clang-format off
    // RULECHECKER_comment(2, 1, check_underlying_cvalue_conversion, "False positive: Span initialization from std containers, see PWI #39591 #43427", false);
    // clang-format on
    err = GenerateM5(mKsp, *k4, m4, m5);
    if (err != ara::crypto::CryptoErrc::kNoError)
    {
        LOG_ERROR << "failed to generate M4:" << MakeErrorCode(err, 0).Message();
        return ara::core::Result<void>::FromError(err);
    }

    return {};
}

} // namespace wolfcrypt_provider
} // namespace providers
} // namespace crypto
} // namespace svc
