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
size_t kExpectedInputSize = 16U + 32U + 16U; // m1 + m2 + m3
size_t kExpectedOutputSize = 32U + 16U;      // m4 + m5

ara::core::Result<uint32_t>
DeriveKey(keystore::IKeyStorageProvider& ksp, uint32_t srcKmId, uint8_t constant)
{
    auto kdfDataWrap = std::make_shared<datastore::kdf::DataWrapper>();

    kdfDataWrap->SetSrcKMId(srcKmId);
    kdfDataWrap->SetAlgId(ara::crypto::CtxAlgId::AES_MP);

    providers::wolfcrypt_provider::KeyDerivFuncImpl kdf{kdfDataWrap, ksp};

    constexpr std::array<uint8_t, 16> salt{
        {0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U},
    };

    static_cast<void>(kdf.AddSalt(salt.data(), salt.size()));

    static_cast<void>(kdf.SetSHEConst(constant));

    uint32_t keyId{0U};
    ara::crypto::Guid generator;
    uint64_t version{0UL};

    auto err = kdf.Derive(keyId, generator, version);
    if (err != ara::crypto::CryptoErrc::kNoError)
    {
        CLOG_ERROR("kdf.Derive failed: %s", MakeErrorCode(err, 0).Message().data());
        return ara::core::Result<uint32_t>::FromError(err);
    }

    CLOG_INFO("K id: %d", keyId);

    return keyId;
}

ara::crypto::CryptoErrc GenerateCMAC(providers::wolfcrypt_provider::MacImpl& mac,
                                     uint32_t keyId,
                                     ara::crypto::ReadOnlyMemRegion msg)
{
    auto err = mac.SetKey(keyId,
                          ara::crypto::CtxAlgId::CMAC_AES_128,
                          ara::crypto::CryptoTransform::kMacGenerate);
    if (err != ara::crypto::CryptoErrc::kNoError)
    {
        CLOG_ERROR("mac.SetKey failed: %s", MakeErrorCode(err, 0).Message().data());
        return err;
    }

    err = mac.Update(msg.data(), msg.size());
    if (err != ara::crypto::CryptoErrc::kNoError)
    {
        CLOG_ERROR("mac.Update failed: %s", MakeErrorCode(err, 0).Message().data());
        return err;
    }

    uint32_t id{0U};
    size_t size{0U};
    ara::crypto::Guid generator;
    uint64_t version{0UL};

    err = mac.Finish(false, id, size, generator, version);
    if (err != ara::crypto::CryptoErrc::kNoError)
    {
        CLOG_ERROR("mac.Finish failed: %s", MakeErrorCode(err, 0).Message().data());
        return err;
    }

    return ara::crypto::CryptoErrc::kNoError;
}

ara::crypto::CryptoErrc VerifyM3(keystore::IKeyStorageProvider& ksp,
                                 uint32_t k2,
                                 ara::crypto::ReadOnlyMemRegion m1m2,
                                 ara::crypto::ReadOnlyMemRegion m3)
{
    providers::wolfcrypt_provider::MacImpl mac{ksp};

    auto err = GenerateCMAC(mac, k2, m1m2);
    if (err != ara::crypto::CryptoErrc::kNoError)
    {
        CLOG_ERROR("failed to generate cmac: %s", MakeErrorCode(err, 0).Message().data());
        return err;
    }

    bool cmacCmp{false};
    err = mac.Compare(m3.data(), m3.size(), cmacCmp);

    if (!cmacCmp)
    {
        CLOG_ERROR("M3 not valid: CMAC compare failed");

        std::array<uint8_t, 16> digest{};
        size_t digestSize = digest.size();
        err = mac.GetDigest(digest.data(), digestSize);


        // RULECHECKER_comment(1, 1, check_underlying_cvalue_conversion, "False positive: Span initialization from std containers, see PWI #39591 #43427", false);
        CLOG_ERROR("CMAC DIGEST: %s", api::utils::bytes::toHex(digest).c_str());
        CLOG_ERROR("M3         : %s", api::utils::bytes::toHex(m3).c_str());

        return ara::crypto::CryptoErrc::kAuthTagNotValid;
    }

    return err;
}

ara::crypto::CryptoErrc DecryptM2(keystore::IKeyStorageProvider& ksp,
                                  uint32_t k1,
                                  ara::crypto::ReadOnlyMemRegion m2,
                                  ara::crypto::ReadWriteMemRegion decryptedM2)
{
    providers::wolfcrypt_provider::StreamCipherImpl cbc{ksp};

    auto err = cbc.CbcSetKey(k1, ara::crypto::CryptoTransform::kDecrypt);
    if (err != ara::crypto::CryptoErrc::kNoError)
    {
        CLOG_ERROR("cbc.SetKey failed: %s", MakeErrorCode(err, 0).Message().data());
        return err;
    }

    constexpr std::array<uint8_t, 16>
        iv{0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U};

    err = cbc.CbcSetIV(iv.data(), iv.size());
    if (err != ara::crypto::CryptoErrc::kNoError)
    {
        CLOG_ERROR("cbc.SetIv failed: %s", MakeErrorCode(err, 0).Message().data());
        return err;
    }

    err = cbc.CbcDecrypt(m2.data(), m2.size(), decryptedM2.data(), decryptedM2.size());
    if (err != ara::crypto::CryptoErrc::kNoError)
    {
        CLOG_ERROR("cbc.Decrypt failed: %s", MakeErrorCode(err, 0).Message().data());
        return err;
    }

    // RULECHECKER_comment(1, 1, check_underlying_cvalue_conversion, "False positive: Span initialization from std containers, see PWI #39591 #43427", false);
    CLOG_INFO("decrypted M2: %s", api::utils::bytes::toHex(decryptedM2).c_str());

    return ara::crypto::CryptoErrc::kNoError;
}

ara::crypto::CryptoErrc GenerateM4(keystore::IKeyStorageProvider& ksp,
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

    for (size_t i = 0U; i < 4U; i++)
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

    // RULECHECKER_comment(1, 1, check_underlying_cvalue_conversion, "False positive: Span initialization from std containers, see PWI #39591 #43427", false);
    CLOG_INFO("(CID | 0x8000000000000000000000000): %s", api::utils::bytes::toHex(m4_).c_str());

    providers::wolfcrypt_provider::BlockCipherImpl blk{ksp};

    auto err = blk.SetKey(k3, ara::crypto::CryptoTransform::kEncrypt);
    if (err != ara::crypto::CryptoErrc::kNoError)
    {
        CLOG_ERROR("blk.SetKey failed: %s", MakeErrorCode(err, 0).Message().data());
        return err;
    }

    err = blk.ProcessBlock(m4_.data(), m4.data() + 16);

    // RULECHECKER_comment(1, 1, check_underlying_cvalue_conversion, "False positive: Span initialization from std containers, see PWI #39591 #43427", false);
    CLOG_INFO("M4: %s", api::utils::bytes::toHex(m4).c_str());


    return err;
}

ara::crypto::CryptoErrc GenerateM5(keystore::IKeyStorageProvider& ksp,
                                   uint32_t k4,
                                   ara::crypto::ReadOnlyMemRegion m4,
                                   ara::crypto::ReadWriteMemRegion m5)
{
    providers::wolfcrypt_provider::MacImpl mac{ksp};

    auto err = GenerateCMAC(mac, k4, m4);
    if (err != ara::crypto::CryptoErrc::kNoError)
    {
        CLOG_ERROR("failed to generate cmac: %s", MakeErrorCode(err, 0).Message().data());
        return err;
    }

    size_t m5Size = m5.size();

    err = mac.GetDigest(m5.data(), m5Size);


    // RULECHECKER_comment(1, 1, check_underlying_cvalue_conversion, "False positive: Span initialization from std containers, see PWI #39591 #43427", false);
    CLOG_INFO("M5: %s", api::utils::bytes::toHex(m5).c_str());

    return ara::crypto::CryptoErrc::kNoError;
}

} // namespace

SHEImpl::SHEImpl(keystore::IKeyStorageProvider& ksp): mKsp{ksp}
{
}

ara::core::Result<void>
SHEImpl::Update(ara::crypto::ReadOnlyMemRegion input,
                uint64_t wrapperCtxId,
                keystore::IOInterfaceHandleType& dest,
                ara::crypto::ReadWriteMemRegion output,
                keystore::IKeyStorageProvider::CryptoMaterialContentPropertiesType& contentProps)
{
    if (input.size() != kExpectedInputSize)
    {
        CLOG_ERROR("invalid input size %zu", input.size());
        return ara::core::Result<void>::FromError(ara::crypto::CryptoErrc::kInvalidInputSize);
    }

    if (output.size() < kExpectedOutputSize)
    {
        CLOG_ERROR("invalid output size %zu", input.size());
        return ara::core::Result<void>::FromError(ara::crypto::CryptoErrc::kInvalidInputSize);
    }

    const auto m1m2 = input.subspan(0U, 48U);
    const auto m1 = input.subspan(0U, 16U);
    const auto m2 = input.subspan(16U, 32U);
    const auto m3 = input.subspan(48U);

    CLOG_INFO("m1m2=%s", api::utils::bytes::toHex(m1m2).c_str());
    CLOG_INFO("m1=%s", api::utils::bytes::toHex(m1).c_str());
    CLOG_INFO("m2=%s", api::utils::bytes::toHex(m2).c_str());
    CLOG_INFO("m3=%s", api::utils::bytes::toHex(m3).c_str());

    auto ioiValidRes = mKsp.IsIOInterfaceValid(dest);
    if (!ioiValidRes.HasValue())
    {
        CLOG_ERROR("dest IOInterface is unknown");
        return ara::core::Result<void>::FromError(ara::crypto::CryptoErrc::kUnreservedResource);
    }
    if (!ioiValidRes.Value())
    {
        CLOG_ERROR("dest IOInterface is not valid");
        return ara::core::Result<void>::FromError(ara::crypto::CryptoErrc::kModifiedResource);
    }

    auto wrapperData = datastore::GetInstance().KeyWrapper.Get(wrapperCtxId);
    if (!wrapperData)
    {
        CLOG_ERROR("wrapperCtxId %lu not found", wrapperCtxId);
        return ara::core::Result<void>::FromError(ara::crypto::CryptoErrc::kIncompleteArgState);
    }

    auto authKeyId = wrapperData->Get().KeyId;

    // check if authKeyId is valid
    auto authKeyData = mKsp.GetCryptoObjectData(authKeyId);
    if (!authKeyData)
    {
        CLOG_ERROR("failed to retrieve authKey: %s", authKeyData.Error().Message().data());
        return ara::core::Result<void>::FromError(authKeyData.Error());
    }

    // derive K1
    auto k1 = DeriveKey(mKsp, authKeyId, 0x01U);
    if (!k1)
    {
        CLOG_ERROR("failed to derive K1: %s", k1.Error().Message().data());
        return ara::core::Result<void>::FromError(k1.Error());
    }
    util::ksp::CryptoObjectCleanup k1Cleaner{mKsp, *k1};

    // derive K2
    auto k2 = DeriveKey(mKsp, authKeyId, 0x02U);
    if (!k2)
    {
        CLOG_ERROR("failed to derive K2: %s", k2.Error().Message().data());
        return ara::core::Result<void>::FromError(k2.Error());
    }
    util::ksp::CryptoObjectCleanup k2Cleaner{mKsp, *k2};

    auto err = VerifyM3(mKsp, *k2, m1m2, m3);
    if (err != ara::crypto::CryptoErrc::kNoError)
    {
        CLOG_ERROR("failed to verify M3: %s", MakeErrorCode(err, 0).Message().data());
        return ara::core::Result<void>::FromError(err);
    }

    std::array<uint8_t, 32> decryptedM2{};

    // RULECHECKER_comment(1, 1, check_underlying_cvalue_conversion, "False positive: Span initialization from std containers, see PWI #39591 #43427", false);
    err = DecryptM2(mKsp, *k1, m2, decryptedM2);
    if (err != ara::crypto::CryptoErrc::kNoError)
    {
        CLOG_ERROR("failed to decrypt M2: %s", MakeErrorCode(err, 0).Message().data());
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
    const auto isKeyUsageForEncryption = (decryptedM2[3U] & 0b00000001U) == 0U;

    // set correct usage based on received KEY_USAGE
    const auto allowedUsage =
        (isKeyUsageForEncryption) ?
            static_cast<ara::crypto::AllowedUsageFlags>(ara::crypto::kAllowDataEncryption | ara::crypto::kAllowDataDecryption) :
            static_cast<ara::crypto::AllowedUsageFlags>(ara::crypto::kAllowSignature | ara::crypto::kAllowVerification);

    contentProps = {};
    contentProps.mObjectUid = {};
    contentProps.mAlgId = ara::crypto::KeyAlgId::kAes128;
    contentProps.mObjectSize = std::size_t{16U};
    contentProps.mContentAllowedUsage = allowedUsage;
    contentProps.mObjectType = ara::crypto::CryptoObjectType::kSymmetricKey;
    contentProps.mIsSession = false;
    contentProps.mIsExportable = true;
    contentProps.mProvider = ara::crypto::ipc::crypto_providers::WOLFCRYPT_PROVIDER;

    // Store new key material (bytes 16 - 32 of decrypted M2)
    auto res = mKsp.SetIOInterfaceData(dest, contentProps, {(decryptedM2.data() + 16), 16});
    if (!res)
    {
        CLOG_ERROR("mKsp.SetIOInterfaceData failed: %s", res.Error().Message().data());
        return ara::core::Result<void>::FromError(res.Error());
    }

    auto newKeyId = mKsp.LoadFromIOInterface(dest, ara::crypto::CryptoObjectType::kSymmetricKey);
    if (!newKeyId)
    {
        CLOG_ERROR("could not load new key: %s", newKeyId.Error().Message().data());
        return ara::core::Result<void>::FromError(newKeyId.Error());
    }
    util::ksp::CryptoObjectCleanup ioiResourceIdCleaner{mKsp, *newKeyId};

    // derive K3
    auto k3 = DeriveKey(mKsp, *newKeyId, 0x01U);
    if (!k3)
    {
        CLOG_ERROR("failed to derive K3: %s", k3.Error().Message().data());
        return ara::core::Result<void>::FromError(k3.Error());
    }
    util::ksp::CryptoObjectCleanup k3Cleaner{mKsp, *k3};

    // derive K4
    auto k4 = DeriveKey(mKsp, *newKeyId, 0x02U);
    if (!k4)
    {
        CLOG_ERROR("failed to derive K4: %s", k4.Error().Message().data());
        return ara::core::Result<void>::FromError(k4.Error());
    }
    util::ksp::CryptoObjectCleanup k4Cleaner{mKsp, *k4};

    const auto m4 = output.subspan(0U, 32U);
    const auto m5 = output.subspan(32U, 16U);

    // RULECHECKER_comment(1, 1, check_underlying_cvalue_conversion, "False positive: Span initialization from std containers, see PWI #39591 #43427", false);
    err = GenerateM4(mKsp, *k3, m1, decryptedM2, m4);
    if (err != ara::crypto::CryptoErrc::kNoError)
    {
        CLOG_ERROR("failed to generate M4: %s", MakeErrorCode(err, 0).Message().data());
        return ara::core::Result<void>::FromError(err);
    }
    // RULECHECKER_comment(1, 1, check_underlying_cvalue_conversion, "False positive: Span initialization from std containers, see PWI #39591 #43427", false);
    err = GenerateM5(mKsp, *k4, m4, m5);
    if (err != ara::crypto::CryptoErrc::kNoError)
    {
        CLOG_ERROR("failed to generate M4: %s", MakeErrorCode(err, 0).Message().data());
        return ara::core::Result<void>::FromError(err);
    }

    return {};
}

} // namespace wolfcrypt_provider
} // namespace providers
} // namespace crypto
} // namespace svc
