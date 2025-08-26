#include "gmock/gmock.h"
#include "gtest/gtest.h"

#include "AlgId.hpp"
#include "MockWolfsslLib.hpp"
#include "providers/wolfcrypt_provider/PublicKeyExporter.hpp"

namespace ara
{
namespace crypto
{
namespace daemon
{
namespace test
{
using namespace svc::crypto;

class DaemonWolfsslPublicKeyExporter : public ::testing::Test
{
protected:
    NiceMock<MockWolfsslLib> mWolfssl;
};

TEST_F(DaemonWolfsslPublicKeyExporter, ExportPublicKeyDerRsa)
{
    auto result = providers::wolfcrypt_provider::PublicKeyExporter::ExportPublicly(
        Serializable::kFormatDerEncoded,
        KeyAlgId::kRsa2048,
        {},
        {});
    ASSERT_TRUE(result) << result.Error().Message();
}

TEST_F(DaemonWolfsslPublicKeyExporter, ExportPublicKeyDerRsa_InitRsaKeyFails)
{
    EXPECT_CALL(mWolfssl, wc_InitRsaKey).WillOnce(Return(-1));
    auto result = providers::wolfcrypt_provider::PublicKeyExporter::ExportPublicly(
        Serializable::kFormatDerEncoded,
        KeyAlgId::kRsa2048,
        {},
        {});
    ASSERT_FALSE(result);
}

TEST_F(DaemonWolfsslPublicKeyExporter, ExportPublicKeyDerRsa_RsaPublicKeyDecodeFails)
{
    EXPECT_CALL(mWolfssl, wc_RsaPublicKeyDecode).WillOnce(Return(-1));
    auto result = providers::wolfcrypt_provider::PublicKeyExporter::ExportPublicly(
        Serializable::kFormatDerEncoded,
        KeyAlgId::kRsa2048,
        {},
        {});
    ASSERT_FALSE(result);
}

TEST_F(DaemonWolfsslPublicKeyExporter, ExportPublicKeyDerRsa_RsaKeyToPublicDerFails)
{
    EXPECT_CALL(mWolfssl, wc_RsaKeyToPublicDer_ex).WillOnce(Return(-1));
    auto result = providers::wolfcrypt_provider::PublicKeyExporter::ExportPublicly(
        Serializable::kFormatDerEncoded,
        KeyAlgId::kRsa2048,
        {},
        {});
    ASSERT_FALSE(result);
}

TEST_F(DaemonWolfsslPublicKeyExporter, ExportPublicKeyDerEcc)
{
    std::array<uint8_t, 1024> out{};
    const std::array<uint8_t, 64> key{};
    auto result = providers::wolfcrypt_provider::PublicKeyExporter::ExportPublicly(
        Serializable::kFormatDerEncoded,
        KeyAlgId::kSecp256R1,
        key,
        out);
    ASSERT_TRUE(result) << result.Error().Message();
}

TEST_F(DaemonWolfsslPublicKeyExporter, ExportPublicKeyDerEcc_InvalidKeySize)
{
    std::array<uint8_t, 1024> out{};
    const std::array<uint8_t, 1234> key{};
    auto result = providers::wolfcrypt_provider::PublicKeyExporter::ExportPublicly(
        Serializable::kFormatDerEncoded,
        KeyAlgId::kSecp256R1,
        key,
        out);
    ASSERT_FALSE(result);
}

TEST_F(DaemonWolfsslPublicKeyExporter, ExportPublicKeyDerEcc_init_Fails)
{
    EXPECT_CALL(mWolfssl, wc_ecc_init).WillOnce(Return(-1));

    std::array<uint8_t, 1024> out{};
    const std::array<uint8_t, 64> key{};
    auto result = providers::wolfcrypt_provider::PublicKeyExporter::ExportPublicly(
        Serializable::kFormatDerEncoded,
        KeyAlgId::kSecp256R1,
        key,
        out);
    ASSERT_FALSE(result);
}

TEST_F(DaemonWolfsslPublicKeyExporter, ExportPublicKeyDerEcc_import_unsigned_Fails)
{
    EXPECT_CALL(mWolfssl, wc_ecc_import_unsigned).WillOnce(Return(-1));

    std::array<uint8_t, 1024> out{};
    const std::array<uint8_t, 64> key{};
    auto result = providers::wolfcrypt_provider::PublicKeyExporter::ExportPublicly(
        Serializable::kFormatDerEncoded,
        KeyAlgId::kSecp256R1,
        key,
        out);
    ASSERT_FALSE(result);
}

TEST_F(DaemonWolfsslPublicKeyExporter, ExportPublicKeyDerEcc_export_x963_Fails)
{
    EXPECT_CALL(mWolfssl, wc_ecc_export_x963).WillOnce(Return(-1));

    std::array<uint8_t, 1024> out{};
    const std::array<uint8_t, 64> key{};
    auto result = providers::wolfcrypt_provider::PublicKeyExporter::ExportPublicly(
        Serializable::kFormatDerEncoded,
        KeyAlgId::kSecp256R1,
        key,
        out);
    ASSERT_FALSE(result);
}

TEST_F(DaemonWolfsslPublicKeyExporter, ExportPublicKeyDerEcc_DerEncodeFails)
{
    const std::array<uint8_t, 64> key{};
    auto result = providers::wolfcrypt_provider::PublicKeyExporter::ExportPublicly(
        Serializable::kFormatDerEncoded,
        KeyAlgId::kSecp256R1,
        key,
        {});
    ASSERT_FALSE(result);
}

TEST_F(DaemonWolfsslPublicKeyExporter, ExportPublicKeyDerEd25519)
{
    std::array<uint8_t, 1024> out{};
    const std::array<uint8_t, 64> key{};
    auto result = providers::wolfcrypt_provider::PublicKeyExporter::ExportPublicly(
        Serializable::kFormatDerEncoded,
        KeyAlgId::kEd25519,
        key,
        out);
    ASSERT_TRUE(result) << result.Error().Message();
}

TEST_F(DaemonWolfsslPublicKeyExporter, ExportPublicKeyDerEd25519_DerEncodeFails)
{
    const std::array<uint8_t, 64> key{};
    auto result = providers::wolfcrypt_provider::PublicKeyExporter::ExportPublicly(
        Serializable::kFormatDerEncoded,
        KeyAlgId::kEd25519,
        key,
        {});
    ASSERT_FALSE(result);
}

TEST_F(DaemonWolfsslPublicKeyExporter, ExportPublicKeyDerCurve25519)
{
    std::array<uint8_t, 1024> out{};
    const std::array<uint8_t, 64> key{};
    auto result = providers::wolfcrypt_provider::PublicKeyExporter::ExportPublicly(
        Serializable::kFormatDerEncoded,
        KeyAlgId::kCurve25519,
        key,
        out);
    ASSERT_TRUE(result) << result.Error().Message();
}

TEST_F(DaemonWolfsslPublicKeyExporter, ExportPublicKeyDerCurve25519_DerEncodeFails)
{
    const std::array<uint8_t, 64> key{};
    auto result = providers::wolfcrypt_provider::PublicKeyExporter::ExportPublicly(
        Serializable::kFormatDerEncoded,
        KeyAlgId::kCurve25519,
        key,
        {});
    ASSERT_FALSE(result);
}

TEST_F(DaemonWolfsslPublicKeyExporter, ExportPublicKeyRawCurve25519)
{
    std::array<uint8_t, 32> key{};
    std::array<uint8_t, 32> out{};

    auto result = providers::wolfcrypt_provider::PublicKeyExporter::ExportPublicly(
        Serializable::kFormatRawValueOnly,
        KeyAlgId::kCurve25519,
        key,
        out);
    ASSERT_TRUE(result) << result.Error().Message();
}

TEST_F(DaemonWolfsslPublicKeyExporter, ExportPublicKeyRawCurve25519_CopyFail)
{
    auto result = providers::wolfcrypt_provider::PublicKeyExporter::ExportPublicly(
        Serializable::kFormatRawValueOnly,
        KeyAlgId::kCurve25519,
        {},
        {});
    ASSERT_FALSE(result);
    ASSERT_TRUE(result.CheckError(CryptoErrc::kInvalidArgument)) << result.Error().Message();
}

TEST_F(DaemonWolfsslPublicKeyExporter, ExportPublicKeyRawEd25519)
{
    std::array<uint8_t, 32> key{};
    std::array<uint8_t, 32> out{};

    auto result = providers::wolfcrypt_provider::PublicKeyExporter::ExportPublicly(
        Serializable::kFormatRawValueOnly,
        KeyAlgId::kEd25519,
        key,
        out);
    ASSERT_TRUE(result) << result.Error().Message();
}

TEST_F(DaemonWolfsslPublicKeyExporter, ExportPublicKeyRawEd25519_CopyFail)
{
    auto result = providers::wolfcrypt_provider::PublicKeyExporter::ExportPublicly(
        Serializable::kFormatRawValueOnly,
        KeyAlgId::kEd25519,
        {},
        {});
    ASSERT_FALSE(result);
    ASSERT_TRUE(result.CheckError(CryptoErrc::kInvalidArgument)) << result.Error().Message();
}

TEST_F(DaemonWolfsslPublicKeyExporter, ExportPublicKeyRawEcc)
{
    std::array<uint8_t, 64> key{};
    std::array<uint8_t, 64> out{};

    auto result = providers::wolfcrypt_provider::PublicKeyExporter::ExportPublicly(
        Serializable::kFormatRawValueOnly,
        KeyAlgId::kSecp256R1,
        key,
        out);
    ASSERT_TRUE(result) << result.Error().Message();
}

TEST_F(DaemonWolfsslPublicKeyExporter, ExportPublicKeyRawEcc_CopyFail)
{
    auto result = providers::wolfcrypt_provider::PublicKeyExporter::ExportPublicly(
        Serializable::kFormatRawValueOnly,
        KeyAlgId::kSecp256R1,
        {},
        {});
    ASSERT_FALSE(result);
    ASSERT_TRUE(result.CheckError(CryptoErrc::kInvalidArgument)) << result.Error().Message();
}

TEST_F(DaemonWolfsslPublicKeyExporter, ExportPublicKeyRawRsa)
{
    std::array<uint8_t, 1024> out{};

    auto result = providers::wolfcrypt_provider::PublicKeyExporter::ExportPublicly(
        Serializable::kFormatRawValueOnly,
        KeyAlgId::kRsa2048,
        {},
        out);
    ASSERT_TRUE(result) << result.Error().Message();
}

TEST_F(DaemonWolfsslPublicKeyExporter, ExportPublicKeyRawRsa_InitRsaKeyFail)
{
    EXPECT_CALL(mWolfssl, wc_InitRsaKey).WillOnce(Return(-1));
    auto result = providers::wolfcrypt_provider::PublicKeyExporter::ExportPublicly(
        Serializable::kFormatRawValueOnly,
        KeyAlgId::kRsa2048,
        {},
        {});
    ASSERT_FALSE(result);
}

TEST_F(DaemonWolfsslPublicKeyExporter, ExportPublicKeyRawRsa_RsaPublicKeyDecodeFail)
{
    EXPECT_CALL(mWolfssl, wc_RsaPublicKeyDecode).WillOnce(Return(-1));
    auto result = providers::wolfcrypt_provider::PublicKeyExporter::ExportPublicly(
        Serializable::kFormatRawValueOnly,
        KeyAlgId::kRsa2048,
        {},
        {});
    ASSERT_FALSE(result);
}

TEST_F(DaemonWolfsslPublicKeyExporter, ExportPublicKeyRawRsa_RsaFlattenPublicKeyFail)
{
    EXPECT_CALL(mWolfssl, wc_RsaFlattenPublicKey).WillOnce(Return(-1));
    auto result = providers::wolfcrypt_provider::PublicKeyExporter::ExportPublicly(
        Serializable::kFormatRawValueOnly,
        KeyAlgId::kRsa2048,
        {},
        {});
    ASSERT_FALSE(result);
}

TEST_F(DaemonWolfsslPublicKeyExporter, ExportPublicKeyRawRsa_CopyModulusFail)
{
    auto result = providers::wolfcrypt_provider::PublicKeyExporter::ExportPublicly(
        Serializable::kFormatRawValueOnly,
        KeyAlgId::kRsa2048,
        {},
        {});
    ASSERT_FALSE(result);
}

TEST_F(DaemonWolfsslPublicKeyExporter, ExportPublicKeyRawRsa_CopyExponentFail)
{
    std::array<uint8_t, 512> out{};

    auto result = providers::wolfcrypt_provider::PublicKeyExporter::ExportPublicly(
        Serializable::kFormatRawValueOnly,
        KeyAlgId::kRsa2048,
        {},
        out);
    ASSERT_FALSE(result);
}

TEST_F(DaemonWolfsslPublicKeyExporter, ExportPublicKeyPem)
{
    std::array<uint8_t, 1024> out{};
    const std::array<uint8_t, 64> key{};

    const std::array<CryptoAlgId, 4> algs{
        KeyAlgId::kRsa2048,
        KeyAlgId::kCurve25519,
        KeyAlgId::kEd25519,
        KeyAlgId::kSecp256R1,
    };

    for (auto algId: algs)
    {
        auto result = providers::wolfcrypt_provider::PublicKeyExporter::ExportPublicly(
            Serializable::kFormatPemEncoded,
            algId,
            key,
            out);
        ASSERT_TRUE(result) << "alg " << algId << " " << result.Error().Message();
    }
}

TEST_F(DaemonWolfsslPublicKeyExporter, ExportPublicKeyPemPutOctetStringFails)
{
    std::array<uint8_t, 2> out{};
    const std::array<uint8_t, 64> key{};

    auto result = providers::wolfcrypt_provider::PublicKeyExporter::ExportPublicly(
        Serializable::kFormatPemEncoded,
        KeyAlgId::kEd25519,
        key,
        out);
    ASSERT_FALSE(result);
}

TEST_F(DaemonWolfsslPublicKeyExporter, ExportPublicKeyUnexpectedAlgId)
{
    constexpr auto algId = KeyAlgId::kAes128;

    auto result = providers::wolfcrypt_provider::PublicKeyExporter::ExportPublicly(
        Serializable::kFormatRawValueOnly,
        algId,
        {},
        {});
    ASSERT_FALSE(result);
    ASSERT_TRUE(result.CheckError(CryptoErrc::kUnsupported)) << result.Error().Message();

    result = providers::wolfcrypt_provider::PublicKeyExporter::ExportPublicly(
        Serializable::kFormatDerEncoded,
        algId,
        {},
        {});
    ASSERT_FALSE(result);
    ASSERT_TRUE(result.CheckError(CryptoErrc::kUnsupported)) << result.Error().Message();

    result = providers::wolfcrypt_provider::PublicKeyExporter::ExportPublicly(
        Serializable::kFormatPemEncoded,
        algId,
        {},
        {});
    ASSERT_FALSE(result);
    ASSERT_TRUE(result.CheckError(CryptoErrc::kUnsupported)) << result.Error().Message();
}

TEST_F(DaemonWolfsslPublicKeyExporter, ExportPublicKeyUnexpectedFormatId)
{
    constexpr auto formatId = Serializable::FormatId{4223}; // some random number

    auto result =
        providers::wolfcrypt_provider::PublicKeyExporter::ExportPublicly(formatId,
                                                                         KeyAlgId::kRsa2048,
                                                                         {},
                                                                         {});
    ASSERT_FALSE(result);
    ASSERT_TRUE(result.CheckError(CryptoErrc::kUnsupported)) << result.Error().Message();
}

} // namespace test
} // namespace daemon
} // namespace crypto
} // namespace ara
