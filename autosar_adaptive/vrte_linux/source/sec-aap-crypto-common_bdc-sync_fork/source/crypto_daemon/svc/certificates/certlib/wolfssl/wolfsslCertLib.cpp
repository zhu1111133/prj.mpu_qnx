#include "wolfsslCertLib.hpp"
#include "AlgId.hpp"
#include "CryptoLog.hpp"
#include "providers/wolfcrypt_provider/util/Helpers.hpp"
#include <wolfssl/ssl.h>
#include <wolfssl/wolfcrypt/ecc.h>
#include <wolfssl/wolfcrypt/rsa.h>


namespace svc
{
namespace crypto
{
namespace certstore
{
ara::crypto::x509::Certificate::Status
wolfsslCertLib::VerifyCert(ara::crypto::ReadOnlyMemRegion cert,
                           ara::crypto::ReadOnlyMemRegion rootCert,
                           ara::crypto::Serializable::FormatId formatId) const
{
    // translate the format id
    int wolfsslFormat = -1;
    switch (formatId)
    {
    case ara::crypto::Serializable::kFormatDerEncoded:
        wolfsslFormat = WOLFSSL_FILETYPE_ASN1;
        break;

    case ara::crypto::Serializable::kFormatPemEncoded:
    {
        CLOG_ERROR("Unsupported format id: %d", formatId);
        return ara::crypto::x509::Certificate::Status::kUnknown;
    }
    break;

    default:
    {
        CLOG_ERROR("Unsupported format id: %d", formatId);
        return ara::crypto::x509::Certificate::Status::kUnknown;
    }
    break;
    }

    // create wolfssl context
    auto wolfCertContext = wolfSSL_CertManagerNew();
    if (wolfCertContext == nullptr)
    {
        CLOG_ERROR("Wolfssl in not initialized properly");
        return ara::crypto::x509::Certificate::Status::kUnknown;
    }
    providers::wolfcrypt_provider::DeferCleanup<WOLFSSL_CERT_MANAGER*> wolfsslCertCleaner{
        wolfSSL_CertManagerFree,
        wolfCertContext};

    // Design decision: keeping the certificate for long duration inside wolfssl buffer may not be
    // secure. So, its decided to load certificate each time we need to verify. After verification
    // is complete, it will be removed from wolfssl ram. The runtime concerns for VerifyCertChain()
    // is known and its decided to live with this compromise.
    auto ret = wolfSSL_CertManagerLoadCABuffer(wolfCertContext,
                                               rootCert.data(),
                                               static_cast<long>(rootCert.size()),
                                               wolfsslFormat);
    if (ret != SSL_SUCCESS)
    {
        CLOG_ERROR("Error in loading root certificate: %d", static_cast<int>(ret));
        return ara::crypto::x509::Certificate::Status::kNoTrust;
    }

    ret = wolfSSL_CertManagerVerifyBuffer(wolfCertContext,
                                          cert.data(),
                                          static_cast<long>(cert.size()),
                                          wolfsslFormat);
    switch (ret)
    {
    case SSL_SUCCESS:
    {
        CLOG_INFO("Valid certificate");
        return ara::crypto::x509::Certificate::Status::kValid;
    }
    break;

    case ASN_SIG_CONFIRM_E:
    {
        CLOG_INFO("this sertificate has ASN sig error ");
        return ara::crypto::x509::Certificate::Status::kInvalid;
    }
    break;

    case CRL_CERT_REVOKED:
    {
        CLOG_INFO("this certificate has been revoked");
        return ara::crypto::x509::Certificate::Status::kInvalid;
    }
    break;

    case ASN_AFTER_DATE_E:
    {
        CLOG_INFO("this certificate has expired");
        return ara::crypto::x509::Certificate::Status::kExpired;
    }
    break;

    case ASN_BEFORE_DATE_E:
    {
        CLOG_INFO("this certificate is before date");
        return ara::crypto::x509::Certificate::Status::kFuture;
    }
    break;

    // not every error in wolfssl lib /include/wolfssl/wolfcrypt/error-crypt.h has an equivalent
    // error in ara 21-11 inc/ara/crypto/x509/certificate.h
    // we send kUnknown for all these
    default:
    {
        CLOG_ERROR("wolfssl return error :  %d : \n", static_cast<int>(ret));
        return ara::crypto::x509::Certificate::Status::kUnknown;
    }
    break;
    }
}

ara::core::Result<void>
wolfsslCertLib::DecodeCertificate(ara::crypto::ReadOnlyMemRegion rawCert,
                                  ara::crypto::ipc::certificateAttributes& decodedCert) const
{
    /* RULECHECKER_comment(4, 1, check_union_object,
    "DecodedCert is a tagged union defined in external wolfssl header ash.h. \
    According AUTOSAR_RS_CPP14Guidelines.pdf, it is allowed to use tagged unions \
    until std::variant is available in the C++ Standard Library (C++17) ", false) */
    DecodedCert wolfsslCert;

    //  initialize DecodedCert with DER cert
    if ((rawCert.size() > std::numeric_limits<word32>::max()) || (rawCert.size() == 0U))
    {
        CLOG_ERROR("rawCert size too large");
        return ara::core::Result<void>::FromError(ara::crypto::CryptoErrc::kInsufficientResource);
    }
    InitDecodedCert(&wolfsslCert, rawCert.data(), static_cast<word32>(rawCert.size()), nullptr);

    // use RAII to cleanup wolfsslCert once function returns
    providers::wolfcrypt_provider::DeferCleanup<DecodedCert*> wolfsslCertCleaner{FreeDecodedCert,
                                                                                 &wolfsslCert};
    int ret = ParseCert(&wolfsslCert, CERT_TYPE, NO_VERIFY, nullptr);
    if (ret != 0)
    {
        CLOG_ERROR("ParseCert failed: %d", ret);
        return ara::core::Result<void>::FromError(ara::crypto::CryptoErrc::kInvalidArgument);
    }

    CLOG_INFO("cert.subjectCN = %s", wolfsslCert.subjectCN);

    // subject KeyID
    std::size_t SubjectKeyIDSize =
        sizeof(wolfsslCert.extSubjKeyId) / sizeof(wolfsslCert.extSubjKeyId[0]);

    // Authority KeyID
    std::size_t AuthKeyIDSize =
        sizeof(wolfsslCert.extAuthKeyId) / sizeof(wolfsslCert.extAuthKeyId[0]);

    std::string subject(wolfsslCert.subject);
    CLOG_INFO("cert.subject = %s", subject.c_str());

    std::string issuer(wolfsslCert.issuer);
    CLOG_INFO("cert.issuer = %s", issuer.c_str());

    std::vector<CertStringField> stringFields{
        {"SubjectKeyID",
         wolfsslCert.extSubjKeyId,
         SubjectKeyIDSize,
         decodedCert.subjectKeyId.data(),
         &decodedCert.subjectKeyIdSize,
         0U,
         ara::crypto::ipc::kMaxKeyIdSize},
        {"AuthKeyID",
         wolfsslCert.extAuthKeyId,
         AuthKeyIDSize,
         decodedCert.authorityKeyId.data(),
         &decodedCert.authorityKeyIdSize,
         0U,
         ara::crypto::ipc::kMaxKeyIdSize},
        {"SubjectDN",
         subject.c_str(),
         subject.size(),
         decodedCert.subjectDn.data(),
         &decodedCert.subjectDnSize,
         0U,
         ara::crypto::ipc::kMaxNameSize},
        {"IssuerDN",
         issuer.c_str(),
         issuer.size(),
         decodedCert.issuerDn.data(),
         &decodedCert.issuerDnSize,
         0U,
         ara::crypto::ipc::kMaxNameSize},
        {"SerialNumber",
         wolfsslCert.serial,
         static_cast<std::size_t>(wolfsslCert.serialSz),
         decodedCert.serialNumber.data(),
         &decodedCert.serialNumberSize,
         0U,
         ara::crypto::ipc::kMaxSerialSize},
        {"PublicKey",
         wolfsslCert.publicKey,
         static_cast<std::size_t>(wolfsslCert.pubKeySize),
         decodedCert.rawKey.data(),
         &decodedCert.rawKeySize,
         0U,
         ara::crypto::ipc::kMaxRawKeySize},
    };

    auto checkStringFieldsRes = CheckCopyStringFields(stringFields);
    if (!checkStringFieldsRes.HasValue())
    {
        return ara::core::Result<void>::FromError(checkStringFieldsRes.Error());
    }

    std::vector<CertDateField> dateFields{
        {"BeforeDate", wolfsslCert.beforeDate, wolfsslCert.beforeDateLen, &decodedCert.startTime},
        {"AfterDate", wolfsslCert.afterDate, wolfsslCert.afterDateLen, &decodedCert.endTime},
    };

    auto checkDateFieldsRes = CheckCopyDateFields(dateFields);
    if (!checkDateFieldsRes.HasValue())
    {
        return ara::core::Result<void>::FromError(checkDateFieldsRes.Error());
    }

    // check if version ok and copy if so
    CLOG_INFO("cert.version = %d", wolfsslCert.version);

    if (wolfsslCert.version >= 0)
    {
        decodedCert.x509Version = static_cast<uint32_t>(wolfsslCert.version);
    }
    else
    {
        CLOG_ERROR("Invalid Version");
        return ara::core::Result<void>::FromError(ara::crypto::CryptoErrc::kInsufficientResource);
    }

    // check key algorithm validity and copy it if so
    auto publicKeyKeyAlgIdRet = decodePublicKeyAlgId(wolfsslCert);
    if (!publicKeyKeyAlgIdRet.HasValue())
    {
        return ara::core::Result<void>::FromError(publicKeyKeyAlgIdRet.Error());
    }

    decodedCert.algId = publicKeyKeyAlgIdRet.Value();

    // check signature algorithm validity and copy it if so
    auto checkSigType = decodePublicKeySigType(wolfsslCert, decodedCert);
    if (!checkSigType.HasValue())
    {
        return ara::core::Result<void>::FromError(checkSigType.Error());
    }

    // copy signature size
    decodedCert.signatureSize = wolfsslCert.sigLength;

    return {};
}

ara::core::Result<std::vector<uint8_t>>
wolfsslCertLib::CertificatePemToDer(ara::crypto::ReadOnlyMemRegion rawPemCert) const
{
    std::vector<std::uint8_t> rawDerData;
    rawDerData.resize(rawPemCert.size());
    auto derSize = wc_CertPemToDer(rawPemCert.data(),
                                   static_cast<int>(rawPemCert.size()),
                                   rawDerData.data(),
                                   static_cast<int>(rawDerData.size()),
                                   CERT_TYPE);
    if (derSize <= 0)
    {
        return ara::core::Result<std::vector<uint8_t>>::FromError(
            ara::crypto::CryptoErrc::kInsufficientResource);
    }
    else
    {
        rawDerData.resize(static_cast<std::size_t>(derSize));
    }
    return rawDerData;
}

ara::core::Result<bool>
wolfsslCertLib::MatchCertificateAttributes(ara::crypto::ReadOnlyMemRegion rawCert,
                                           const CertQuery& certQuery) const
{
    ara::crypto::ipc::certificateAttributes certAttr;
    auto parseResult = DecodeCertificate(rawCert, certAttr);
    if (!parseResult.HasValue())
    {
        CLOG_ERROR("cannot decode certificate in storage");
        return ara::core::Result<bool>::FromError(parseResult.Error());
    }

    if (certQuery.GetIssuerDn())
    {
        // if all count bytes of lhs and rhs are equal.
        if (std::memcmp(certAttr.issuerDn.data(),
                        certQuery.GetIssuerDn()->data(),
                        certQuery.GetIssuerDn()->length()) != 0)
        {
            return false;
        }
    }
    if (certQuery.GetSubjectDn())
    {
        // if all count bytes of lhs and rhs are equal.
        if (std::memcmp(certAttr.subjectDn.data(),
                        certQuery.GetSubjectDn()->data(),
                        certQuery.GetSubjectDn()->length()) != 0)
        {
            return false;
        }
    }
    if (certQuery.GetAuthorityKeyId())
    {
        // if all count bytes of lhs and rhs are equal.
        if (std::memcmp(certAttr.authorityKeyId.data(),
                        certQuery.GetAuthorityKeyId()->data(),
                        certQuery.GetAuthorityKeyId()->size()) != 0)
        {
            return false;
        }
    }
    if (certQuery.GetSubjectKeyId())
    {
        // if all count bytes of lhs and rhs are equal.
        if (std::memcmp(certAttr.subjectKeyId.data(),
                        certQuery.GetSubjectKeyId()->data(),
                        certQuery.GetSubjectKeyId()->size()) != 0)
        {
            return false;
        }
    }
    if (certQuery.GetSerialNumber())
    {
        // if all count bytes of lhs and rhs are equal.
        if (std::memcmp(certAttr.serialNumber.data(),
                        certQuery.GetSerialNumber()->data(),
                        certQuery.GetSerialNumber()->size()) != 0)
        {
            return false;
        }
    }

    if (certQuery.GetValidityTimePoint())
    {
        if ((certAttr.startTime < *certQuery.GetValidityTimePoint()) ||
            (*certQuery.GetValidityTimePoint() > certAttr.endTime))
        {
            return false;
        }
    }

    CLOG_INFO("Certificate match found");

    return true;
}

ara::core::Result<std::size_t> wolfsslCertLib::decodeRsaPublicKeyLength(const byte* input,
                                                                        word32 len)
{
    // https://www.wolfssl.com/forums/topic317-how-can-i-get-the-exponent-and-modulus-of-rsa-public-key-with-wolssl.html
    // d) Use ParseCert() to process the DecodedCert object.  For an example of InitDecodedCert()
    // and ParseCert(), take a look at <cyassl_root>/ctaocrypt/test/test.c
    // iCertificateContainer.cppn the rsa_test() function.

    // e) Use RsaPublicKeyDecode() with cert.publicKey and cert.pubKeySize to create a RsaKey
    // object, where "cert" is your DecodedCert from step d).

    // f) At this point, you will have a RsaKey object for the peer.  Lets call this RsaKey object
    // "peerKey" to make things easy.  This object contains all the information specific to the
    // public RSA key of the peer.  You can use mp_to_unsigned_bin() and mp_unsigned_bin_size() with
    // peerKey.n (modulus) and peerKey.e (exponent) to get their sizes and convert them from a
    // mp_int datatype into a byte array.

    RsaKey rsaKey;
    int ret = wc_InitRsaKey(&rsaKey, NULL);
    if (ret != 0)
    {
        CLOG_ERROR("Invalid wc_InitRsaKey");
        return ara::core::Result<std::size_t>::FromError(
            ara::crypto::CryptoErrc::kInsufficientResource);
    }

    providers::wolfcrypt_provider::DeferCleanup<RsaKey*> rsaKeyCleaner{wc_FreeRsaKey, &rsaKey};

    word32 idx = 0U;
    ret = wc_RsaPublicKeyDecode(input, &idx, &rsaKey, len);
    if (ret != 0)
    {
        CLOG_ERROR("Invalid wc_RsaPublicKeyDecode");
        return ara::core::Result<std::size_t>::FromError(
            ara::crypto::CryptoErrc::kInsufficientResource);
    }
    const auto keyLength = 8 * mp_unsigned_bin_size(&(rsaKey.n));
    CLOG_INFO("public key algorithm RSA-%d", keyLength);
    return (keyLength);
}

ara::core::Result<std::int32_t> wolfsslCertLib::decodeEcdsaPublicKeyCurveId(const byte* input,
                                                                            word32 len)
{
    // Decode the ECC public key and get the curve identifier
    ecc_key eccKey;
    int ret = wc_ecc_init(&eccKey);
    if (ret != 0)
    {
        CLOG_ERROR("Invalid wc_IniteccKey");
        return ara::core::Result<std::int32_t>::FromError(
            ara::crypto::CryptoErrc::kInsufficientResource);
    }

    providers::wolfcrypt_provider::DeferCleanup<ecc_key*> eccKeyCleaner{wc_ecc_free, &eccKey};

    word32 idx = 0U;
    ret = wc_EccPublicKeyDecode(input, &idx, &eccKey, len);
    if (ret != 0)
    {
        CLOG_ERROR("Invalid wc_EccPublicKeyDecode");
        return ara::core::Result<std::int32_t>::FromError(
            ara::crypto::CryptoErrc::kInsufficientResource);
    }

    // Get the curve identifier from the decoded key
    auto curveId = static_cast<std::int32_t>(wc_ecc_get_curve_id_from_dp_params(eccKey.dp));
    CLOG_INFO("public key algorithm curve Name: %s - curve ID: %d",
              wc_ecc_get_name(curveId),
              curveId);
    return (curveId);
}

ara::core::Result<ara::crypto::CryptoAlgId>
wolfsslCertLib::decodePublicKeyAlgId(const DecodedCert& wolfsslCert)
{
    ara::crypto::CryptoAlgId algId;

    switch (static_cast<Key_Sum>(wolfsslCert.keyOID))
    {
    case RSAk:
    {
        auto lengthRes = decodeRsaPublicKeyLength(wolfsslCert.publicKey, wolfsslCert.pubKeySize);

        if (!lengthRes.HasValue())
        {
            return ara::core::Result<ara::crypto::CryptoAlgId>::FromError(lengthRes.Error());
        }

        if (lengthRes.Value() == 2048U)
        {
            algId = ara::crypto::KeyAlgId::kRsa2048;
        }
        else if (lengthRes.Value() == 3072U)
        {
            algId = ara::crypto::KeyAlgId::kRsa3072;
        }
        else if (lengthRes.Value() == 4096U)
        {
            algId = ara::crypto::KeyAlgId::kRsa4096;
        }
        else
        {
            CLOG_ERROR("Invalid key length algorithm:%zu", lengthRes.Value());
            return ara::core::Result<ara::crypto::CryptoAlgId>::FromError(
                ara::crypto::CryptoErrc::kInsufficientResource);
        }
    }
    break;
        // todo: other algorithms
    case DSAk:
    {
        CLOG_ERROR("Not supported key algorithm");
        return ara::core::Result<ara::crypto::CryptoAlgId>::FromError(
            ara::crypto::CryptoErrc::kUnsupported);
    }
    break;

    case ECDSAk:
    {
        // Decode the ECDSA public key
        auto curveId = decodeEcdsaPublicKeyCurveId(wolfsslCert.publicKey, wolfsslCert.pubKeySize);

        if (!curveId.HasValue())
        {
            return ara::core::Result<ara::crypto::CryptoAlgId>::FromError(curveId.Error());
        }

        if (curveId.Value() == ECC_SECP256R1)
        {
            algId = ara::crypto::KeyAlgId::kSecp256R1;
        }
        else
        {
            CLOG_ERROR("Unrecognized curve identifier : %d", curveId.Value());
            return ara::core::Result<ara::crypto::CryptoAlgId>::FromError(
                ara::crypto::CryptoErrc::kInsufficientResource);
        }
    }
    break;

    default:
    {
        CLOG_ERROR("Invalid key algorithm");
        return ara::core::Result<ara::crypto::CryptoAlgId>::FromError(
            ara::crypto::CryptoErrc::kInsufficientResource);
    }
    break;
    }
    return ara::core::Result<ara::crypto::CryptoAlgId>::FromValue(algId);
}

ara::core::Result<void>
wolfsslCertLib::decodePublicKeySigType(const DecodedCert& wolfsslCert,
                                       ara::crypto::ipc::certificateAttributes& decodedCert)
{
    switch (static_cast<Ctc_SigType>(wolfsslCert.signatureOID))
    {
    case CTC_SHA256wRSA:
    {
        // this is needed by GetRequiredHashAlgId()
        // according SWS, Get an ID of hash algorithm required by current signature algorithm.
        CLOG_INFO("Signature type : CTC_SHA256wRSA");
        switch (decodedCert.algId)
        {
        case ara::crypto::KeyAlgId::kRsa2048:
            decodedCert.signatureAlgId = ara::crypto::CtxAlgId::RSASSA_PKCS1_v1_5_SHA_256_RSA_2048;
            CLOG_INFO("KeyAlgId::kRsa2048");
            break;

        case ara::crypto::KeyAlgId::kRsa3072:
            decodedCert.signatureAlgId = ara::crypto::CtxAlgId::RSASSA_PKCS1_v1_5_SHA_256_RSA_3072;
            CLOG_INFO("KeyAlgId::kRsa3072");
            break;

        case ara::crypto::KeyAlgId::kRsa4096:
            decodedCert.signatureAlgId = ara::crypto::CtxAlgId::RSASSA_PKCS1_v1_5_SHA_256_RSA_4096;
            CLOG_INFO("KeyAlgId::kRsa4096");
            break;

        default:
        {
            CLOG_ERROR("Unrecognized RSA KeyAlgId");
            return ara::core::Result<void>::FromError(ara::crypto::CryptoErrc::kUnsupported);
        }
        break;
        }

        decodedCert.hashAlgId = ara::crypto::CtxAlgId::SHA_256;
        decodedCert.hashSize = 32U; // 256 bits in bytes
    }
    break;

    case CTC_SHA256wECDSA:
    {
        CLOG_INFO("Signature type : CTC_SHA256wECDSA");
        if (decodedCert.algId == ara::crypto::KeyAlgId::kSecp256R1)
        {
            decodedCert.signatureAlgId = ara::crypto::CtxAlgId::ECDSA_SECP256R1_SHA_256;
            CLOG_INFO("KeyAlgId::kSecp256R1");
        }
        else
        {
            CLOG_ERROR("Unrecognized ECDSA KeyAlgId");
            return ara::core::Result<void>::FromError(ara::crypto::CryptoErrc::kUnsupported);
        }
        decodedCert.hashAlgId = ara::crypto::CtxAlgId::SHA_256;
        decodedCert.hashSize = 32U; // 256 bits in bytes
    }
    break;

    // todo: other algorithms
    case CTC_ED25519:
    {
        CLOG_ERROR("Unsupported signature algorithm");
        return ara::core::Result<void>::FromError(ara::crypto::CryptoErrc::kUnsupported);
    }
    break;

    default:
    {
        CLOG_ERROR("Invalid signature algorithm");
        return ara::core::Result<void>::FromError(ara::crypto::CryptoErrc::kInsufficientResource);
    }
    break;
    }
    return ara::core::Result<void>();
}

ara::core::Result<void>
wolfsslCertLib::CheckCopyStringFields(const std::vector<CertStringField>& stringFields)
{
    // check if all items fit into the ipc memory structure and copy them if so
    for (auto& field: stringFields)
    {
        if ((field.srcString != nullptr) && ((field.srcStringSize > field.lowLimitSize) &&
                                             (field.highLimitSize >= field.srcStringSize)))
        {
            static_cast<void>(memcpy(field.targetString, field.srcString, field.srcStringSize));
            *(field.targetStringSizePtr) = field.srcStringSize;
        }
        else
        {
            CLOG_ERROR("Message %s length is invalid ", field.fieldName);
            CLOG_ERROR("srcString %p ", static_cast<const void*>(field.srcString));
            CLOG_ERROR("srcStringSize %lu ", field.srcStringSize);
            CLOG_ERROR("lowLimitSize %lu ", field.lowLimitSize);
            CLOG_ERROR("highLimitSize %lu ", field.highLimitSize);
            return ara::core::Result<void>::FromError(
                ara::crypto::CryptoErrc::kInsufficientResource);
        }
    }
    return {};
}

ara::core::Result<void> wolfsslCertLib::CheckCopyDateFields(
    const std::vector<svc::crypto::certstore::wolfsslCertLib::CertDateField>& dateFields)
{
    // check if all dates can be parsed, and copy them if so
    for (auto& field: dateFields)
    {
        const byte* datePtr;
        byte dateFormat;
        int dateLength;
        struct tm isoTime;

        // initialize tm to make valgrind happy
        static_cast<void>(memset(&isoTime, 0, sizeof(tm)));

        auto getDateRet =
            wc_GetDateInfo(field.srcDate, field.srcDateSize, &datePtr, &dateFormat, &dateLength);

        if (getDateRet != 0)
        {
            CLOG_ERROR("Error in getting %s Info.", field.fieldName);
            return ara::core::Result<void>::FromError(
                ara::crypto::CryptoErrc::kInsufficientResource);
        }

        // Validity period
        CLOG_INFO("certificate %s: %s",
                  field.fieldName,
                  api::utils::bytes::toHex(static_cast<const std::uint8_t*>(field.srcDate),
                                           static_cast<std::size_t>(field.srcDateSize))
                      .c_str());

        auto convertDateRet = wc_GetDateAsCalendarTime(datePtr, dateLength, dateFormat, &isoTime);

        if (convertDateRet != 0)
        {
            CLOG_ERROR("Error extracting the %s.", field.fieldName);
            return ara::core::Result<void>::FromError(
                ara::crypto::CryptoErrc::kInsufficientResource);
        }

        *(field.targetDatePtr) = timegm(&isoTime);
    }

    return {};
}

} // namespace certstore
} // namespace crypto
} // namespace svc
