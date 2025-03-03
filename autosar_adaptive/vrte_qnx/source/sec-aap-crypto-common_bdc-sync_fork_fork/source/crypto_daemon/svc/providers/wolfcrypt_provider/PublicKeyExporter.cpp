// IMPORTANT: <wolfssl/options.h> header must be the first one
#include <wolfssl/options.h>

#include "PublicKeyExporter.hpp"

#include "AlgId.hpp"
#include "AlgIdFuncs.hpp"
#include "CryptoLog.hpp"
#include "SafeMemFunctions.hpp"
#include "ara/core/array.h"
#include "ara/crypto/common/crypto_error_domain.h"
#include "importfmt/importfmt_xaap/der/Encoder.hpp"
#include "providers/wolfcrypt_provider/util/Helpers.hpp"
#include "wolfssl/wolfcrypt/asn_public.h"
#include "wolfssl/wolfcrypt/curve25519.h"
#include "wolfssl/wolfcrypt/ecc.h"
#include "wolfssl/wolfcrypt/ed25519.h"
#include "wolfssl/wolfcrypt/rsa.h"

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
ExportPublicKeyRawRsa(ara::crypto::ReadWriteMemRegion out,
                      ksp::IKeyStorageProvider::CryptoMaterialDataType objData)
{
    // RSA in RAW format is exported by concatenating modulus n and public exponent e
    ara::core::Array<uint8_t, 256> e{};
    // coverity[autosar_cpp14_a7_1_5_violation] a variable has the same type as return type of a function call
    auto eSize = static_cast<word32>(e.size());

    ara::core::Array<uint8_t, 512> n{};
    // coverity[autosar_cpp14_a7_1_5_violation] a variable has the same type as return type of a function call
    auto nSize = static_cast<word32>(n.size());

    RsaKey key;
    int rc = wc_InitRsaKey(&key, nullptr);
    if (rc < 0)
    {
        LOG_WC_ERROR("wc_InitRsaKey", rc);
        return ara::core::Result<std::size_t>::FromError(ara::crypto::CryptoErrc::kRuntimeFault);
    }
    std::unique_ptr<RsaKey, int (*)(RsaKey*)> keyCleaner{&key, &wc_FreeRsaKey};

    word32 idx{0U};
    rc = wc_RsaPublicKeyDecode(objData.data(), &idx, &key, static_cast<word32>(objData.size()));
    if (rc < 0)
    {
        LOG_WC_ERROR("wc_RsaPublicKeyDecode", rc);
        return ara::core::Result<std::size_t>::FromError(ara::crypto::CryptoErrc::kRuntimeFault);
    }

    rc = wc_RsaFlattenPublicKey(&key, e.data(), &eSize, n.data(), &nSize);
    if (rc < 0)
    {
        LOG_WC_ERROR("wc_RsaFlattenPublicKey", rc);
        return ara::core::Result<std::size_t>::FromError(ara::crypto::CryptoErrc::kRuntimeFault);
    }

    auto copyRes = ara::crypto::util::safemem::Copy(out, n, nSize);
    if (!copyRes)
    {
        LOG_ERROR << "failed to copy modulus";
        return ara::core::Result<std::size_t>::FromError(copyRes.Error());
    }

    auto subspan = out.subspan(nSize);
    copyRes = ara::crypto::util::safemem::Copy(subspan, e, eSize);
    if (!copyRes)
    {
        LOG_ERROR << "failed to copy exponent";
        return ara::core::Result<std::size_t>::FromError(copyRes.Error());
    }

    return {eSize + nSize};
}

ara::core::Result<std::size_t>
ExportPublicKeyDerRsa(ara::crypto::ReadWriteMemRegion out,
                      ksp::IKeyStorageProvider::CryptoMaterialDataType objData)
{
    // note: we decode and encode the key again since wolfssl parses the key the same with and
    // without x509 header and here we need it without the header

    RsaKey key;
    int rc = wc_InitRsaKey(&key, nullptr);
    if (rc < 0)
    {
        LOG_WC_ERROR("wc_InitRsaKey", rc);
        return ara::core::Result<std::size_t>::FromError(ara::crypto::CryptoErrc::kRuntimeFault);
    }
    std::unique_ptr<RsaKey, int (*)(RsaKey*)> keyCleaner{&key, &wc_FreeRsaKey};

    word32 idx{0U};
    rc = wc_RsaPublicKeyDecode(objData.data(), &idx, &key, static_cast<word32>(objData.size()));
    if (rc < 0)
    {
        LOG_WC_ERROR("wc_RsaPublicKeyDecode", rc);
        return ara::core::Result<std::size_t>::FromError(ara::crypto::CryptoErrc::kRuntimeFault);
    }

    rc = wc_RsaKeyToPublicDer_ex(&key, out.data(), static_cast<word32>(out.size()), 0);
    if (rc < 0)
    {
        LOG_WC_ERROR("wc_RsaKeyToPublicDer_ex", rc);
        return ara::core::Result<std::size_t>::FromError(ara::crypto::CryptoErrc::kRuntimeFault);
    }

    return static_cast<std::size_t>(rc);
}

ara::core::Result<std::size_t>
ExportPublicKeyRawEcc(ara::crypto::ReadWriteMemRegion out,
                      ksp::IKeyStorageProvider::CryptoMaterialDataType objData)
{
    auto copyRes = ara::crypto::util::safemem::Copy(out, objData, objData.size());
    if (!copyRes)
    {
        LOG_ERROR << "failed to copy Ecc raw key";
        return ara::core::Result<std::size_t>::FromError(copyRes.Error());
    }

    return objData.size();
}

ara::core::Result<std::size_t>
ExportPublicKeyDerEcc(ara::crypto::ReadWriteMemRegion out,
                      ksp::IKeyStorageProvider::CryptoMaterialDataType objData)
{
    constexpr size_t kEcdsaP256CurveSize{32U};

    if (objData.size() != 2 * kEcdsaP256CurveSize)
    {
        LOG_ERROR << "invalid key size" << objData.size();
        return ara::core::Result<std::size_t>::FromError(
            ara::crypto::CryptoErrc::kInvalidInputSize);
    }

    ecc_key key;
    int rc = wc_ecc_init(&key);
    if (rc < 0)
    {
        LOG_WC_ERROR("wc_ecc_init", rc);
        return ara::core::Result<std::size_t>::FromError(ara::crypto::CryptoErrc::kRuntimeFault);
    }
    std::unique_ptr<ecc_key, int (*)(ecc_key*)> keyCleaner{&key, &wc_ecc_free};

    const std::uint8_t* rawPubKey = objData.data();

    rc = wc_ecc_import_unsigned(&key,
                                rawPubKey,
                                rawPubKey + kEcdsaP256CurveSize,
                                nullptr,
                                wc_ecc_get_curve_id_from_name("SECP256R1"));
    if (rc < 0)
    {
        LOG_WC_ERROR("wc_ecc_import_raw", rc);
        return ara::core::Result<std::size_t>::FromError(ara::crypto::CryptoErrc::kRuntimeFault);
    }

    // 1 byte for COMPRESSION flag + 2 * size of x and y points
    ara::core::Array<uint8_t, 1 + 2 * kEcdsaP256CurveSize> value{};
    // coverity[autosar_cpp14_a7_1_5_violation] a variable has the same type as return type of a function call
    auto valueSize = static_cast<word32>(value.size());

    rc = wc_ecc_export_x963(&key, value.data(), &valueSize);
    if (rc < 0)
    {
        LOG_WC_ERROR("wc_ecc_export_x963", rc);
        return ara::core::Result<std::size_t>::FromError(ara::crypto::CryptoErrc::kRuntimeFault);
    }

    importfmt::der::Encoder encoder{out};
    if (!encoder.PutBitString(importfmt::asn1::tag::kBitString, {value.data(), valueSize}))
    {
        LOG_ERROR << "failed to encode DER";
        return ara::core::Result<std::size_t>::FromError(ara::crypto::CryptoErrc::kRuntimeFault);
    }

    return encoder.Length();
}

ara::core::Result<std::size_t>
ExportPublicKeyRawEd25519(ara::crypto::ReadWriteMemRegion out,
                          ksp::IKeyStorageProvider::CryptoMaterialDataType objData)
{
    auto copyRes = ara::crypto::util::safemem::Copy(out, objData, objData.size());
    if (!copyRes)
    {
        LOG_ERROR << "failed to copy Ed25519 raw key";
        return ara::core::Result<std::size_t>::FromError(copyRes.Error());
    }

    return objData.size();
}

ara::core::Result<std::size_t>
ExportPublicKeyDerEd25519(ara::crypto::ReadWriteMemRegion out,
                          ksp::IKeyStorageProvider::CryptoMaterialDataType objData)
{
    // key is already stored as RAW value
    // so just add the ASN1 DER header
    importfmt::der::Encoder encoder{out};
    if (!encoder.PutBitString(importfmt::asn1::tag::kBitString, objData))
    {
        LOG_ERROR << "failed to encode DER";
        return ara::core::Result<std::size_t>::FromError(ara::crypto::CryptoErrc::kRuntimeFault);
    }
    return encoder.Length();
}

ara::core::Result<std::size_t>
ExportPublicKeyRawCurve25519(ara::crypto::ReadWriteMemRegion out,
                             ksp::IKeyStorageProvider::CryptoMaterialDataType objData)
{
    auto copyRes = ara::crypto::util::safemem::Copy(out, objData, objData.size());
    if (!copyRes)
    {
        LOG_ERROR << "failed to copy Curve25519 raw key";
        return ara::core::Result<std::size_t>::FromError(copyRes.Error());
    }

    return objData.size();
}

ara::core::Result<std::size_t>
ExportPublicKeyDerCurve25519(ara::crypto::ReadWriteMemRegion out,
                             ksp::IKeyStorageProvider::CryptoMaterialDataType objData)
{
    // key is already stored as RAW value
    // so just add the ASN1 DER header
    importfmt::der::Encoder encoder{out};
    if (!encoder.PutBitString(importfmt::asn1::tag::kBitString, objData))
    {
        LOG_ERROR << "failed to encode DER";
        return ara::core::Result<std::size_t>::FromError(ara::crypto::CryptoErrc::kRuntimeFault);
    }
    return encoder.Length();
}

ara::core::Result<std::size_t>
ExportPublicKeyRaw(ara::crypto::ReadWriteMemRegion out,
                   ara::crypto::CryptoAlgId algId,
                   ksp::IKeyStorageProvider::CryptoMaterialDataType objData)
{
    if (ara::crypto::IsRsaKeyAlgId(algId))
    {
        return ExportPublicKeyRawRsa(out, objData);
    }
    if (algId == ara::crypto::KeyAlgId::kSecp256R1)
    {
        return ExportPublicKeyRawEcc(out, objData);
    }
    if (algId == ara::crypto::KeyAlgId::kEd25519)
    {
        return ExportPublicKeyRawEd25519(out, objData);
    }
    if (algId == ara::crypto::KeyAlgId::kCurve25519)
    {
        return ExportPublicKeyRawCurve25519(out, objData);
    }
    LOG_ERROR << "unexpected AlgId";
    return ara::core::Result<std::size_t>::FromError(ara::crypto::CryptoErrc::kUnsupported);
}

ara::core::Result<std::size_t>
ExportPublicKeyDer(ara::crypto::ReadWriteMemRegion out,
                   ara::crypto::CryptoAlgId algId,
                   ksp::IKeyStorageProvider::CryptoMaterialDataType objData)
{
    if (ara::crypto::IsRsaKeyAlgId(algId))
    {
        return ExportPublicKeyDerRsa(out, objData);
    }
    if (algId == ara::crypto::KeyAlgId::kSecp256R1)
    {
        return ExportPublicKeyDerEcc(out, objData);
    }
    if (algId == ara::crypto::KeyAlgId::kEd25519)
    {
        return ExportPublicKeyDerEd25519(out, objData);
    }
    if (algId == ara::crypto::KeyAlgId::kCurve25519)
    {
        return ExportPublicKeyDerCurve25519(out, objData);
    }
    LOG_ERROR << "unexpected AlgId";
    return ara::core::Result<std::size_t>::FromError(ara::crypto::CryptoErrc::kUnsupported);
}

ara::core::Result<std::size_t>
ExportPublicKeyPem(ara::crypto::ReadWriteMemRegion out,
                   ara::crypto::CryptoAlgId algId,
                   ksp::IKeyStorageProvider::CryptoMaterialDataType objData)
{
    ara::core::Array<uint8_t, 1024> rawData{};
    auto res = ExportPublicKeyRaw(rawData, algId, objData);
    if (!res)
    {
        return res;
    }
    importfmt::der::Encoder encoder{out};
    if (!encoder.PutOctetString(importfmt::asn1::tag::kOctetString,
                                ara::core::Span<uint8_t>{rawData.data(), *res}))
    {
        LOG_ERROR << "failed to encode PEM";
        return ara::core::Result<std::size_t>::FromError(ara::crypto::CryptoErrc::kRuntimeFault);
    }
    return encoder.Length();
}

} // namespace

ara::core::Result<std::size_t>
PublicKeyExporter::ExportPublicly(ara::crypto::Serializable::FormatId formatId,
                                  ara::crypto::CryptoAlgId algId,
                                  ksp::IKeyStorageProvider::CryptoMaterialDataType objData,
                                  ara::crypto::ReadWriteMemRegion out) noexcept
{
    switch (formatId)
    {
    case ara::crypto::Serializable::kFormatRawValueOnly:
    {
        return ExportPublicKeyRaw(out, algId, objData);
    }
    case ara::crypto::Serializable::kFormatDerEncoded:
    {
        return ExportPublicKeyDer(out, algId, objData);
    }
    case ara::crypto::Serializable::kFormatPemEncoded:
    {
        return ExportPublicKeyPem(out, algId, objData);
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
