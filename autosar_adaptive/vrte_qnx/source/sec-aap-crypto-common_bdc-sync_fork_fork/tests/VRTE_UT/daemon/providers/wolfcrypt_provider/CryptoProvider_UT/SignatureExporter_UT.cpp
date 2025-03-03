#include "gmock/gmock.h"
#include "gtest/gtest.h"

#include "AlgId.hpp"
#include "MockWolfsslLib.hpp"
#include "providers/wolfcrypt_provider/SignatureExporter.hpp"
#include "util/BytesUtil.hpp"

namespace ara
{
namespace crypto
{
namespace daemon
{
namespace test
{

using namespace svc::crypto;

class DaemonWolfsslSignatureExporter : public ::testing::Test
{
protected:
    NiceMock<MockWolfsslLib> mWolfssl;
};

TEST_F(DaemonWolfsslSignatureExporter, ExportSignatureRaw)
{
    std::array<uint8_t, 1024> out{};
    const std::array<uint8_t, 64> in{};
    auto result = providers::wolfcrypt_provider::SignatureExporter::ExportPublicly(
        Serializable::kFormatRawValueOnly,
        CtxAlgId::RSASSA_PSS_RSA_2048,
        in,
        out);
    ASSERT_TRUE(result) << result.Error().Message();
}

TEST_F(DaemonWolfsslSignatureExporter, ExportSignatureRawInvalidAlgId)
{
    auto result = providers::wolfcrypt_provider::SignatureExporter::ExportPublicly(
        Serializable::kFormatRawValueOnly,
        CtxAlgId::SHA_256,
        {},
        {});
    ASSERT_FALSE(result);
    ASSERT_TRUE(result.CheckError(CryptoErrc::kUnsupported)) << result.Error().Message();
}

TEST_F(DaemonWolfsslSignatureExporter, ExportSignatureRawCopyFails)
{
    std::array<uint8_t, 8> out{};
    const std::array<uint8_t, 64> in{};
    auto result = providers::wolfcrypt_provider::SignatureExporter::ExportPublicly(
        Serializable::kFormatRawValueOnly,
        CtxAlgId::RSASSA_PSS_RSA_2048,
        in,
        out);
    ASSERT_FALSE(result);
}

TEST_F(DaemonWolfsslSignatureExporter, ExportSignatureDerInvalidAlgid)
{
    auto result = providers::wolfcrypt_provider::SignatureExporter::ExportPublicly(
        Serializable::kFormatDerEncoded,
        CtxAlgId::SHA_256,
        {},
        {});
    ASSERT_FALSE(result);
    ASSERT_TRUE(result.CheckError(CryptoErrc::kUnsupported)) << result.Error().Message();
}

TEST_F(DaemonWolfsslSignatureExporter, ExportSignatureDerEncoderFails)
{
    auto result = providers::wolfcrypt_provider::SignatureExporter::ExportPublicly(
        Serializable::kFormatDerEncoded,
        CtxAlgId::RSASSA_PSS_RSA_2048,
        {},
        {});
    ASSERT_FALSE(result);
    ASSERT_TRUE(result.CheckError(CryptoErrc::kRuntimeFault)) << result.Error().Message();
}

TEST_F(DaemonWolfsslSignatureExporter, ExportSignatureDerOk)
{
    std::array<uint8_t, 1024> out{};
    const std::array<uint8_t, 64> in{};
    auto result = providers::wolfcrypt_provider::SignatureExporter::ExportPublicly(
        Serializable::kFormatDerEncoded,
        CtxAlgId::RSASSA_PSS_RSA_2048,
        in,
        out);
    ASSERT_TRUE(result) << result.Error().Message();
}

TEST_F(DaemonWolfsslSignatureExporter, ExportSignatureDerEcdsaP256InvalidSize)
{
    std::array<uint8_t, 1024> out{};
    const std::array<uint8_t, 62> in{};
    auto result = providers::wolfcrypt_provider::SignatureExporter::ExportPublicly(
        Serializable::kFormatDerEncoded,
        CtxAlgId::ECDSA_SECP256R1_SHA_256,
        in,
        out);
    ASSERT_FALSE(result);
    ASSERT_TRUE(result.CheckError(CryptoErrc::kInvalidInputSize)) << result.Error().Message();
}

TEST_F(DaemonWolfsslSignatureExporter, ExportSignatureDerEcdsaP256EncoderSequenceFails)
{
    const std::array<uint8_t, 64> in{};
    auto result = providers::wolfcrypt_provider::SignatureExporter::ExportPublicly(
        Serializable::kFormatDerEncoded,
        CtxAlgId::ECDSA_SECP256R1_SHA_256,
        in,
        {});
    ASSERT_FALSE(result);
    ASSERT_TRUE(result.CheckError(CryptoErrc::kRuntimeFault)) << result.Error().Message();
}

TEST_F(DaemonWolfsslSignatureExporter, ExportSignatureDerEcdsaP256EncoderFails)
{
    std::array<uint8_t, 1> out{};
    const std::array<uint8_t, 64> in{};
    auto result = providers::wolfcrypt_provider::SignatureExporter::ExportPublicly(
        Serializable::kFormatDerEncoded,
        CtxAlgId::ECDSA_SECP256R1_SHA_256,
        in,
        out);
    ASSERT_FALSE(result);
    ASSERT_TRUE(result.CheckError(CryptoErrc::kRuntimeFault)) << result.Error().Message();
}

TEST_F(DaemonWolfsslSignatureExporter, ExportSignatureDerEcdsaP256EncoderFailsTwice)
{
    std::array<uint8_t, 7> out{};
    const std::array<uint8_t, 64> in{};
    auto result = providers::wolfcrypt_provider::SignatureExporter::ExportPublicly(
        Serializable::kFormatDerEncoded,
        CtxAlgId::ECDSA_SECP256R1_SHA_256,
        in,
        out);
    ASSERT_FALSE(result);
    ASSERT_TRUE(result.CheckError(CryptoErrc::kRuntimeFault)) << result.Error().Message();
}

TEST_F(DaemonWolfsslSignatureExporter, ExportSignatureDerEcdsaP256Ok)
{
    std::array<uint8_t, 128> out{};
    const std::array<uint8_t, 64> in{};
    auto result = providers::wolfcrypt_provider::SignatureExporter::ExportPublicly(
        Serializable::kFormatDerEncoded,
        CtxAlgId::ECDSA_SECP256R1_SHA_256,
        in,
        out);
    ASSERT_TRUE(result) << result.Error().Message();
}

TEST_F(DaemonWolfsslSignatureExporter, ExportSignatureUnexpectedFormatId)
{
    constexpr auto formatId = Serializable::FormatId{4223}; // some random number

    auto result = providers::wolfcrypt_provider::SignatureExporter::ExportPublicly(
        formatId,
        CtxAlgId::RSASSA_PSS_RSA_2048,
        {},
        {});
    ASSERT_FALSE(result);
    ASSERT_TRUE(result.CheckError(CryptoErrc::kUnsupported)) << result.Error().Message();
}

TEST_F(DaemonWolfsslSignatureExporter, ExportSignaturePEMInvalidAlgId)
{
    auto result = providers::wolfcrypt_provider::SignatureExporter::ExportPublicly(
        Serializable::kFormatPemEncoded,
        CtxAlgId::SHA_256,
        {},
        {});
    ASSERT_FALSE(result);
    ASSERT_TRUE(result.CheckError(CryptoErrc::kUnsupported)) << result.Error().Message();
}

TEST_F(DaemonWolfsslSignatureExporter, ExportSignaturePEM)
{
    std::array<uint8_t, 1024> out{};
    const std::array<uint8_t, 64> in{};

    auto result = providers::wolfcrypt_provider::SignatureExporter::ExportPublicly(
        Serializable::kFormatPemEncoded,
        CtxAlgId::RSASSA_PSS_RSA_2048,
        in,
        out);
    ASSERT_TRUE(result) << result.Error().Message();
}

TEST_F(DaemonWolfsslSignatureExporter, ExportSignaturePEMEncoderFails)
{
    auto result = providers::wolfcrypt_provider::SignatureExporter::ExportPublicly(
        Serializable::kFormatPemEncoded,
        CtxAlgId::RSASSA_PSS_RSA_2048,
        {},
        {});
    ASSERT_FALSE(result);
    ASSERT_TRUE(result.CheckError(CryptoErrc::kRuntimeFault)) << result.Error().Message();
}

} // namespace test
} // namespace daemon
} // namespace crypto
} // namespace ara
