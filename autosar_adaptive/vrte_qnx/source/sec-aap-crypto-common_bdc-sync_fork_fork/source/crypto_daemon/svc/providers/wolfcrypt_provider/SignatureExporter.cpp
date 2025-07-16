/// @copyright  2024 DENSO CORPORATION. All rights reserved.

#include "SignatureExporter.hpp"

#include "AlgId.hpp"
#include "AlgIdFuncs.hpp"
#include "CryptoLog.hpp"
#include "SafeMemFunctions.hpp"
#include "importfmt/importfmt_xaap/der/Encoder.hpp"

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

ara::core::Result<std::size_t>
ExportSignatureRaw(ara::crypto::ReadWriteMemRegion out,
                   ara::crypto::CryptoAlgId algId,
                   ksp::IKeyStorageProvider::CryptoMaterialDataType data)
{
    if (!ara::crypto::IsValidSignatureAlgId(algId))
    {
        LOG_ERROR << "Invalid signature algId";
        return ara::core::Result<std::size_t>::FromError(ara::crypto::CryptoErrc::kUnsupported);
    }

    auto copyRes = ara::crypto::util::safemem::Copy(out, data, data.size());
    if (!copyRes)
    {
        LOG_ERROR << "failed to copy";
        return ara::core::Result<std::size_t>::FromError(copyRes.Error());
    }
    return {data.size()};
}

ara::core::Result<std::size_t>
ExportSignatureDerEcdsaP256(ara::crypto::ReadWriteMemRegion out,
                            ksp::IKeyStorageProvider::CryptoMaterialDataType objData)
{
    constexpr size_t kEcdsaP256CurveSize{32U};

    if (objData.size() != 2 * kEcdsaP256CurveSize)
    {
        LOG_ERROR << "invalid signature size" << objData.size();
        return ara::core::Result<std::size_t>::FromError(
            ara::crypto::CryptoErrc::kInvalidInputSize);
    }

    importfmt::der::Encoder encoder{out};
    if (!encoder.SequenceBegin())
    {
        LOG_ERROR << "Encoder SequenceBegin failed";
        return ara::core::Result<std::size_t>::FromError(ara::crypto::CryptoErrc::kRuntimeFault);
    }
    if (!encoder.PutBigInteger(importfmt::asn1::tag::kInteger,
                               {objData.data(), kEcdsaP256CurveSize}))
    {
        LOG_ERROR << "Encoder PutBigInteger failed";
        return ara::core::Result<std::size_t>::FromError(ara::crypto::CryptoErrc::kRuntimeFault);
    }

    if (!encoder.PutBigInteger(importfmt::asn1::tag::kInteger,
                               {objData.data() + kEcdsaP256CurveSize, kEcdsaP256CurveSize}))
    {
        LOG_ERROR << "Encoder PutBigInteger failed seccond encoding ";
        return ara::core::Result<std::size_t>::FromError(ara::crypto::CryptoErrc::kRuntimeFault);
    }

    if (!encoder.SequenceEnd())
    {
        LOG_ERROR << "Encoder SequenceEnd failed";
        return ara::core::Result<std::size_t>::FromError(ara::crypto::CryptoErrc::kRuntimeFault);
    }

    return encoder.Length();
}

ara::core::Result<std::size_t>
ExportSignatureDer(ara::crypto::ReadWriteMemRegion out,
                   ara::crypto::CryptoAlgId algId,
                   ksp::IKeyStorageProvider::CryptoMaterialDataType data)
{
    if (!ara::crypto::IsValidSignatureAlgId(algId))
    {
        LOG_ERROR << "Invalid signature algId";
        return ara::core::Result<std::size_t>::FromError(ara::crypto::CryptoErrc::kUnsupported);
    }

    if (algId == ara::crypto::CtxAlgId::ECDSA_SECP256R1_SHA_256)
    {
        return ExportSignatureDerEcdsaP256(out, data);
    }

    importfmt::der::Encoder encoder{out};
    if (!encoder.PutBitString(importfmt::asn1::tag::kBitString, data))
    {
        LOG_ERROR << "Encoder PutBitString failed";
        return ara::core::Result<std::size_t>::FromError(ara::crypto::CryptoErrc::kRuntimeFault);
    }
    return encoder.Length();
}

ara::core::Result<std::size_t>
ExportSignaturePem(ara::crypto::ReadWriteMemRegion out,
                   ara::crypto::CryptoAlgId algId,
                   ksp::IKeyStorageProvider::CryptoMaterialDataType data)
{
    if (!ara::crypto::IsValidSignatureAlgId(algId))
    {
        LOG_ERROR << "Invalid signature algId";
        return ara::core::Result<std::size_t>::FromError(ara::crypto::CryptoErrc::kUnsupported);
    }

    importfmt::der::Encoder encoder{out};
    if (!encoder.PutOctetString(importfmt::asn1::tag::kOctetString, data))
    {
        LOG_ERROR << "failed to encode PEM";
        return ara::core::Result<std::size_t>::FromError(ara::crypto::CryptoErrc::kRuntimeFault);
    }
    return encoder.Length();
}

} // namespace

ara::core::Result<std::size_t>
SignatureExporter::ExportPublicly(ara::crypto::Serializable::FormatId formatId,
                                  ara::crypto::CryptoAlgId algId,
                                  ksp::IKeyStorageProvider::CryptoMaterialDataType data,
                                  ara::crypto::ReadWriteMemRegion out) noexcept
{
    switch (formatId)
    {
    case ara::crypto::Serializable::kFormatRawValueOnly:
    {
        return ExportSignatureRaw(out, algId, data);
    }
    case ara::crypto::Serializable::kFormatDerEncoded:
    {
        return ExportSignatureDer(out, algId, data);
    }
    case ara::crypto::Serializable::kFormatPemEncoded:
    {
        return ExportSignaturePem(out, algId, data);
    }
    default:
    {
        LOG_ERROR << "unexpected FormatId";
        return ara::core::Result<std::size_t>::FromError(ara::crypto::CryptoErrc::kUnsupported);
    }
    }
}

} // namespace wolfcrypt_provider
} // namespace providers
} // namespace crypto
} // namespace svc
