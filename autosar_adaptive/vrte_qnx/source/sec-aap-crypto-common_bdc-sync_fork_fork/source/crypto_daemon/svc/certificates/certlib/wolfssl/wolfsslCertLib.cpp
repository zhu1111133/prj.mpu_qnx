#include "wolfsslCertLib.hpp"
#include "AlgId.hpp"
#include "CryptoLog.hpp"
#include "providers/wolfcrypt_provider/util/Helpers.hpp"
#include <wolfssl/ssl.h>

namespace svc
{
namespace crypto
{
namespace certstore
{
 
validaityCheck timeCheck;
time_t wolfsslCertLib::myTimeCB(time_t* t)
{
    // custom time function
    time_t currentTime = timeCheck.customTime;
    if(t != NULL)
    {
        *t = currentTime;   
    }
    return currentTime;
}

int wolfsslCertLib::verifyCB(int preverify, WOLFSSL_X509_STORE_CTX* store)
{
    LOG_INFO << "preverify" << preverify;
    LOG_INFO << "store->error" << store->error;

    // check if the error is ASN_AFTER_DATE_E
    if ((preverify == 0 && store->error == ASN_AFTER_DATE_E) ||
        (preverify == 0 && store->error == ASN_BEFORE_DATE_E))
    {
       return SSL_SUCCESS;
    }

    return preverify;
}

std::vector<CustomCertOidExtension> CertificateExtension;
// RULECHECKER_comment(1, 1, check_max_parameters, "Cannot reduce the number any further", true)
int wolfsslCertLib::myCustomExtCallback(const word16* oid,
                                        word32 oidSz,
                                        int crit,
                                        const unsigned char* der,
                                        word32 derSz)
{
    CustomCertOidExtension m_CustomCertOidExtension;

    for (std::uint32_t i = 0U; i < oidSz; ++i)
    {
        m_CustomCertOidExtension.oid.push_back(oid[i]);
    }
    for (std::uint32_t i = 0U; i < derSz; ++i)
    {
        m_CustomCertOidExtension.data.push_back(der[i]);
    }
    m_CustomCertOidExtension.crit = crit;

    CertificateExtension.push_back(m_CustomCertOidExtension);

    return {};
}

ara::crypto::x509::Certificate::Status
wolfsslCertLib::VerifyCert(ara::crypto::ReadOnlyMemRegion cert,
                           ara::crypto::ReadOnlyMemRegion rootCert,
                           bool skipFlag,
                           time_t rootCertCustomTime,
                           time_t userCertCustomTime,
                           ara::crypto::Serializable::FormatId formatId) const
{
    // translate the format id
    int wolfsslFormat;
    switch (formatId)
    {
    case ara::crypto::Serializable::kFormatDerEncoded:
        wolfsslFormat = WOLFSSL_FILETYPE_ASN1;
        break;

    case ara::crypto::Serializable::kFormatPemEncoded:
    {
        LOG_ERROR << "Unsupported format id: " << formatId;
        return ara::crypto::x509::Certificate::Status::kUnknown;
    }

    default:
    {
        LOG_ERROR << "Unsupported format id: " << formatId;
        return ara::crypto::x509::Certificate::Status::kUnknown;
    }
    }

    // create wolfssl context
    // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
    auto wolfCertContext = wolfSSL_CertManagerNew();
    if (wolfCertContext == nullptr)
    {
        LOG_ERROR << "Wolfssl in not initialized properly";
        return ara::crypto::x509::Certificate::Status::kUnknown;
    }

    std::unique_ptr<WOLFSSL_CERT_MANAGER, void (*)(WOLFSSL_CERT_MANAGER*)> wolfsslCertCleaner{
        wolfCertContext,
        &wolfSSL_CertManagerFree};

    if(rootCertCustomTime != 0)
    {
        timeCheck.customTime = rootCertCustomTime;

        auto ret_cb = wc_SetTimeCb(myTimeCB);
        if (ret_cb != 0)
        {
           LOG_ERROR << "wc_SetTimeCb failed";
           return ara::crypto::x509::Certificate::Status::kUnknown;
        }
    }
    // Design decision: keeping the certificate for long duration inside wolfssl buffer may not be
    // secure. So, its decided to load certificate each time we need to verify. After verification
    // is complete, it will be removed from wolfssl ram. The runtime concerns for VerifyCertChain()
    // is known and its decided to live with this compromise.
    // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
    auto ret = wolfSSL_CertManagerLoadCABuffer(wolfCertContext,
                                               rootCert.data(),
                                               static_cast<long>(rootCert.size()),
                                               wolfsslFormat);
    if(rootCertCustomTime != 0)
    {                                    
        rootCertCustomTime = 0;
        timeCheck.customTime = 0;
        auto ret_cb = wc_SetTimeCb(NULL);
        if (ret_cb != 0)
        {
            LOG_ERROR << "wc_SetTimeCb failed";
            return ara::crypto::x509::Certificate::Status::kUnknown;
        }
    }
    if (ret != static_cast<int32_t>(SSL_SUCCESS))
    {
        LOG_ERROR << "Error in loading root certificate: " << static_cast<int>(ret);
        return ara::crypto::x509::Certificate::Status::kNoTrust;
    }

    if(userCertCustomTime != 0)
    {
        timeCheck.customTime = userCertCustomTime;

        auto ret_cb = wc_SetTimeCb(myTimeCB);
        if (ret_cb != 0)
        {
           LOG_ERROR << "wc_SetTimeCb failed";
           return ara::crypto::x509::Certificate::Status::kUnknown;
        }
    }

    if(skipFlag == 1)
    {
        LOG_ERROR << "skipFlag called";
        wolfSSL_CertManagerSetVerify(wolfCertContext,verifyCB);
        skipFlag = 0;
    }

    ret = wolfSSL_CertManagerVerifyBuffer(wolfCertContext,
                                          cert.data(),
                                          static_cast<long>(cert.size()),
                                          wolfsslFormat);

    if(userCertCustomTime != 0)
    {                                    
        userCertCustomTime = 0;
        timeCheck.customTime = 0;
        auto ret_cb = wc_SetTimeCb(NULL);
        if (ret_cb != 0)
        {
            LOG_ERROR << "wc_SetTimeCb failed";
            return ara::crypto::x509::Certificate::Status::kUnknown;
        }
    }

    switch (ret)
    {
    case SSL_SUCCESS:
    {
        LOG_INFO << "Valid certificate";
        return ara::crypto::x509::Certificate::Status::kValid;
    }

    case ASN_SIG_CONFIRM_E:
    {
        LOG_INFO << "this sertificate has ASN sig error ";
        return ara::crypto::x509::Certificate::Status::kInvalid;
    }

    case CRL_CERT_REVOKED:
    {
        LOG_INFO << "this certificate has been revoked";
        return ara::crypto::x509::Certificate::Status::kInvalid;
    }

    case ASN_AFTER_DATE_E:
    {
        LOG_INFO << "this certificate has expired";
        return ara::crypto::x509::Certificate::Status::kExpired;
    }

    case ASN_BEFORE_DATE_E:
    {
        LOG_INFO << "this certificate is before date";
        return ara::crypto::x509::Certificate::Status::kFuture;
    }

    // not every error in wolfssl lib /include/wolfssl/wolfcrypt/error-crypt.h has an equivalent
    // error in ara 21-11 inc/ara/crypto/x509/certificate.h
    // we send kUnknown for all these
    default:
    {
        LOG_ERROR << "wolfssl return error : " << static_cast<int>(ret) << ":"
                  << "\n";
        return ara::crypto::x509::Certificate::Status::kUnknown;
    }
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
        LOG_ERROR << "rawCert size too large";
        return ara::core::Result<void>::FromError(ara::crypto::CryptoErrc::kInsufficientResource);
    }
    InitDecodedCert(&wolfsslCert, rawCert.data(), static_cast<word32>(rawCert.size()), nullptr);

    // use RAII to cleanup wolfsslCert once function returns
    std::unique_ptr<DecodedCert, void (*)(DecodedCert*)> wolfsslCertCleaner{&wolfsslCert,
                                                                            &FreeDecodedCert};

    int ret{ParseCert(&wolfsslCert, CERT_TYPE, NO_VERIFY, nullptr)};
    if (ret != 0)
    {
        LOG_ERROR << "ParseCert failed: " << ret;
        return ara::core::Result<void>::FromError(ara::crypto::CryptoErrc::kInvalidArgument);
    }

    LOG_INFO << "cert.subjectCN = " << wolfsslCert.subjectCN;

    // subject KeyID
    std::size_t SubjectKeyIDSize{
        sizeof(wolfsslCert.extSubjKeyId) / sizeof(wolfsslCert.extSubjKeyId[0])};

    // Authority KeyID
    std::size_t AuthKeyIDSize{
        sizeof(wolfsslCert.extAuthKeyId) / sizeof(wolfsslCert.extAuthKeyId[0])};

    std::string subject{wolfsslCert.subject};
    LOG_INFO << "cert.subject = " << subject.c_str();

    std::string issuer{wolfsslCert.issuer};
    LOG_INFO << "cert.issuer = " << issuer.c_str();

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
    // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
    auto checkStringFieldsRes = CheckCopyStringFields(stringFields);
    if (!checkStringFieldsRes.HasValue())
    {
        return ara::core::Result<void>::FromError(checkStringFieldsRes.Error());
    }

    std::vector<CertDateField> dateFields{
        {"BeforeDate", wolfsslCert.beforeDate, wolfsslCert.beforeDateLen, &decodedCert.startTime},
        {"AfterDate", wolfsslCert.afterDate, wolfsslCert.afterDateLen, &decodedCert.endTime},
    };
    // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
    auto checkDateFieldsRes = CheckCopyDateFields(dateFields);
    if (!checkDateFieldsRes.HasValue())
    {
        return ara::core::Result<void>::FromError(checkDateFieldsRes.Error());
    }

    // check if version ok and copy if so
    LOG_INFO << "cert.version = " << wolfsslCert.version;

    if (wolfsslCert.version >= 0)
    {
        decodedCert.x509Version = static_cast<uint32_t>(wolfsslCert.version);
    }
    else
    {
        LOG_ERROR << "Invalid Version";
        return ara::core::Result<void>::FromError(ara::crypto::CryptoErrc::kInsufficientResource);
    }

    // check key algorithm validity and copy it if so
    // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
    auto publicKeyKeyAlgIdRet = decodePublicKeyAlgId(wolfsslCert);
    if (!publicKeyKeyAlgIdRet.HasValue())
    {
        return ara::core::Result<void>::FromError(publicKeyKeyAlgIdRet.Error());
    }

    decodedCert.algId = publicKeyKeyAlgIdRet.Value();

    // check signature algorithm validity and copy it if so
    // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
    auto checkSigType = decodePublicKeySigType(wolfsslCert, decodedCert);
    if (!checkSigType.HasValue())
    {
        return ara::core::Result<void>::FromError(checkSigType.Error());
    }

    // copy signature size
    decodedCert.signatureSize = wolfsslCert.sigLength;
    decodedCert.isCA = wolfsslCert.isCA;

    return {};
}

ara::core::Result<std::vector<uint8_t>>
wolfsslCertLib::CertificatePemToDer(ara::crypto::ReadOnlyMemRegion rawPemCert) const
{
    std::vector<std::uint8_t> rawDerData{};
    rawDerData.resize(rawPemCert.size());
    int derSize{wc_CertPemToDer(rawPemCert.data(),
                                   // coverity[autosar_cpp14_a4_7_1_violation] -> data loss not possible buffer size cannot be > int max
                                   static_cast<int>(rawPemCert.size()),
                                   rawDerData.data(),
                                   // coverity[autosar_cpp14_a4_7_1_violation] -> data loss not possible buffer size cannot be > int max
                                   static_cast<int>(rawDerData.size()),
                                   CERT_TYPE)};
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

//Convert DER to PEM
ara::core::Result<std::vector<uint8_t>>
wolfsslCertLib::CertificateDerToPem(ara::crypto::ReadOnlyMemRegion rawDerCert) const
{
    std::vector<std::uint8_t> rawPemData{};
    // Read Stored Certificate Size
    int pemSize{wc_DerToPem(rawDerCert.data(),
                            static_cast<word32>(rawDerCert.size()),
                            NULL,
                            0,
                            CERT_TYPE)};
    if (pemSize <= 0)
    {
        return ara::core::Result<std::vector<uint8_t>>::FromError(
            ara::crypto::CryptoErrc::kInsufficientResource);
    }
    else
    {
        rawPemData.resize(pemSize);
        // Convert actual certificate from DER to PEM
        int Size{wc_DerToPem(rawDerCert.data(),
                             // coverity[autosar_cpp14_a4_7_1_violation] -> data loss not possible buffer size cannot be > int max
                             static_cast<word32>(rawDerCert.size()),
                             rawPemData.data(),
                             // coverity[autosar_cpp14_a4_7_1_violation] -> data loss not possible buffer size cannot be > int max
                             static_cast<word32>(pemSize),
                             CERT_TYPE)};
        if (Size <= 0)
        {
            return ara::core::Result<std::vector<uint8_t>>::FromError(
                ara::crypto::CryptoErrc::kInsufficientResource);
        }
        rawPemData.resize(static_cast<std::size_t>(Size));
    }

    return rawPemData;
}


ara::core::Result<bool>
wolfsslCertLib::MatchCertificateAttributes(ara::crypto::ReadOnlyMemRegion rawCert,
                                           const CertQuery& certQuery) const
{
    ara::crypto::ipc::certificateAttributes certAttr{};
    // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
    auto parseResult = DecodeCertificate(rawCert, certAttr);
    if (!parseResult.HasValue())
    {
        LOG_ERROR << "cannot decode certificate in storage";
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

    LOG_INFO << "Certificate match found";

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
    int ret{wc_InitRsaKey(&rsaKey, NULL)};
    if (ret != 0)
    {
        LOG_ERROR << "Invalid wc_InitRsaKey";
        return ara::core::Result<std::size_t>::FromError(
            ara::crypto::CryptoErrc::kInsufficientResource);
    }

    std::unique_ptr<RsaKey, int (*)(RsaKey*)> rsaKeyCleaner{&rsaKey, &wc_FreeRsaKey};

    word32 idx{0U};
    ret = wc_RsaPublicKeyDecode(input, &idx, &rsaKey, len);
    if (ret != 0)
    {
        LOG_ERROR << "Invalid wc_RsaPublicKeyDecode";
        return ara::core::Result<std::size_t>::FromError(
            ara::crypto::CryptoErrc::kInsufficientResource);
    }
    // coverity[autosar_cpp14_a4_7_1_violation] Data loss not possible , length cannot be > int max
    const int keyLength{8 * mp_unsigned_bin_size(&(rsaKey.n))};
    LOG_INFO << "public key algorithm RSA-" << keyLength;
    return (keyLength);
}

ara::core::Result<std::int32_t> wolfsslCertLib::decodeEcdsaPublicKeyCurveId(const byte* input,
                                                                            word32 len)
{
    // Decode the ECC public key and get the curve identifier
    ecc_key eccKey;
    int ret{wc_ecc_init(&eccKey)};
    if (ret != 0)
    {
        LOG_ERROR << "Invalid wc_IniteccKey";
        return ara::core::Result<std::int32_t>::FromError(
            ara::crypto::CryptoErrc::kInsufficientResource);
    }

    std::unique_ptr<ecc_key, int (*)(ecc_key*)> eccKeyCleaner{&eccKey, &wc_ecc_free};

    word32 idx{0U};
    ret = wc_EccPublicKeyDecode(input, &idx, &eccKey, len);
    if (ret != 0)
    {
        LOG_ERROR << "Invalid wc_EccPublicKeyDecode";
        return ara::core::Result<std::int32_t>::FromError(
            ara::crypto::CryptoErrc::kInsufficientResource);
    }

    // Get the curve identifier from the decoded key
    int curveId{static_cast<std::int32_t>(wc_ecc_get_curve_id_from_dp_params(eccKey.dp))};
    LOG_INFO << "public key algorithm curve Name: " << wc_ecc_get_name(curveId)
             << "- curve ID: " << curveId;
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
        // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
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
            LOG_ERROR << "Invalid key length algorithm: " << lengthRes.Value();
            return ara::core::Result<ara::crypto::CryptoAlgId>::FromError(
                ara::crypto::CryptoErrc::kInsufficientResource);
        }
    }
    break;
        // todo: other algorithms
    case DSAk:
    {
        LOG_ERROR << "Not supported key algorithm";
        return ara::core::Result<ara::crypto::CryptoAlgId>::FromError(
            ara::crypto::CryptoErrc::kUnsupported);
    }

    case ECDSAk:
    {
        // Decode the ECDSA public key
        ara::core::Result<std::int32_t> curveId{decodeEcdsaPublicKeyCurveId(wolfsslCert.publicKey, wolfsslCert.pubKeySize)};

        if (!curveId.HasValue())
        {
            return ara::core::Result<ara::crypto::CryptoAlgId>::FromError(curveId.Error());
        }

        if (curveId.Value() == static_cast<int32_t>(ECC_SECP256R1))
        {
            algId = ara::crypto::KeyAlgId::kSecp256R1;
        }
        else
        {
            LOG_ERROR << "Unrecognized curve identifier : " << curveId.Value();
            return ara::core::Result<ara::crypto::CryptoAlgId>::FromError(
                ara::crypto::CryptoErrc::kInsufficientResource);
        }
    }
    break;

    default:
    {
        LOG_ERROR << "Invalid key algorithm";
        return ara::core::Result<ara::crypto::CryptoAlgId>::FromError(
            ara::crypto::CryptoErrc::kInsufficientResource);
    }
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
        LOG_INFO << "Signature type : CTC_SHA256wRSA";
        switch (decodedCert.algId)
        {
        case ara::crypto::KeyAlgId::kRsa2048:
            decodedCert.signatureAlgId = ara::crypto::CtxAlgId::RSASSA_PKCS1_v1_5_SHA_256_RSA_2048;
            LOG_INFO << "KeyAlgId::kRsa2048";
            break;

        case ara::crypto::KeyAlgId::kRsa3072:
            decodedCert.signatureAlgId = ara::crypto::CtxAlgId::RSASSA_PKCS1_v1_5_SHA_256_RSA_3072;
            LOG_INFO << "KeyAlgId::kRsa3072";
            break;

        case ara::crypto::KeyAlgId::kRsa4096:
            decodedCert.signatureAlgId = ara::crypto::CtxAlgId::RSASSA_PKCS1_v1_5_SHA_256_RSA_4096;
            LOG_INFO << "KeyAlgId::kRsa4096";
            break;

        default:
        {
            LOG_ERROR << "Unrecognized RSA KeyAlgId";
            return ara::core::Result<void>::FromError(ara::crypto::CryptoErrc::kUnsupported);
        }
        }

        decodedCert.hashAlgId = ara::crypto::CtxAlgId::SHA_256;
        decodedCert.hashSize = 32U; // 256 bits in bytes
    }
    break;

    case CTC_SHA256wECDSA:
    {
        LOG_INFO << "Signature type : CTC_SHA256wECDSA";
        if (decodedCert.algId == ara::crypto::KeyAlgId::kSecp256R1)
        {
            decodedCert.signatureAlgId = ara::crypto::CtxAlgId::ECDSA_SECP256R1_SHA_256;
            LOG_INFO << "KeyAlgId::kSecp256R1";
        }
        else
        {
            LOG_ERROR << "Unrecognized ECDSA KeyAlgId";
            return ara::core::Result<void>::FromError(ara::crypto::CryptoErrc::kUnsupported);
        }
        decodedCert.hashAlgId = ara::crypto::CtxAlgId::SHA_256;
        decodedCert.hashSize = 32U; // 256 bits in bytes
    }
    break;

    // todo: other algorithms
    case CTC_ED25519:
    {
        LOG_ERROR << "Unsupported signature algorithm";
        return ara::core::Result<void>::FromError(ara::crypto::CryptoErrc::kUnsupported);
    }

    default:
    {
        LOG_ERROR << "Invalid signature algorithm";
        return ara::core::Result<void>::FromError(ara::crypto::CryptoErrc::kInsufficientResource);
    }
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
            LOG_ERROR << "Message " << field.fieldName << "length is invalid ";
            LOG_ERROR << "srcString  " << static_cast<const void*>(field.srcString);
            LOG_ERROR << "srcStringSize  " << field.srcStringSize;
            LOG_ERROR << "lowLimitSize  " << field.lowLimitSize;
            LOG_ERROR << "highLimitSize " << field.highLimitSize;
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
        // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
        auto getDateRet =
            wc_GetDateInfo(field.srcDate, field.srcDateSize, &datePtr, &dateFormat, &dateLength);

        if (getDateRet != 0)
        {
            LOG_ERROR << "Error in getting" << field.fieldName << "Info.";
            return ara::core::Result<void>::FromError(
                ara::crypto::CryptoErrc::kInsufficientResource);
        }

        // Validity period
        LOG_INFO << "certificate " << field.fieldName << ":"
                 << api::utils::bytes::toHex(static_cast<const std::uint8_t*>(field.srcDate),
                                             static_cast<std::size_t>(field.srcDateSize))
                        .c_str();
        // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
        auto convertDateRet = wc_GetDateAsCalendarTime(datePtr, dateLength, dateFormat, &isoTime);

        if (convertDateRet != 0)
        {
            LOG_ERROR << "Error extracting the " << field.fieldName;
            return ara::core::Result<void>::FromError(
                ara::crypto::CryptoErrc::kInsufficientResource);
        }

        *(field.targetDatePtr) = timegm(&isoTime);
    }

    return {};
}

ara::core::Result<void>
wolfsslCertLib::ParseCustomCertExtensions(ara::crypto::ReadOnlyMemRegion rawCert,
                                          ara::crypto::ipc::BuffInOut_t& buffExtensionOid) const
{
    /* RULECHECKER_comment(4, 1, check_union_object,
    "DecodedCert is a tagged union defined in external wolfssl header ash.h. \
    According AUTOSAR_RS_CPP14Guidelines.pdf, it is allowed to use tagged unions \
    until std::variant is available in the C++ Standard Library (C++17) ", false) */
    DecodedCert wolfsslCert;

    //  initialize DecodedCert with DER cert
    if ((rawCert.size() > std::numeric_limits<word32>::max()) || (rawCert.size() == 0U))
    {
        LOG_ERROR << "rawCert size too large";
        return ara::core::Result<void>::FromError(ara::crypto::CryptoErrc::kInsufficientResource);
    }

    InitDecodedCert(&wolfsslCert, rawCert.data(), static_cast<word32>(rawCert.size()), nullptr);

    // use RAII to cleanup wolfsslCert once function returns
    std::unique_ptr<DecodedCert, void (*)(DecodedCert*)> wolfsslCertCleaner{&wolfsslCert,
                                                                            &FreeDecodedCert};

    int status{wc_SetUnknownExtCallback(&wolfsslCert, myCustomExtCallback)};
    if (status != 0)
    {
        LOG_ERROR << "ParseCert failed: " << status;
        return ara::core::Result<void>::FromError(ara::crypto::CryptoErrc::kInvalidArgument);
    }
    
    int ret{ParseCert(&wolfsslCert, CERT_TYPE, NO_VERIFY, nullptr)};
    if (ret != 0)
    {
        LOG_ERROR << "ParseCert failed: " << ret;
        return ara::core::Result<void>::FromError(ara::crypto::CryptoErrc::kInvalidArgument);
    }

    // clear the buffer before adding custom oid extension data
    buffExtensionOid.inOutSz_1 = 0U;
    buffExtensionOid.inOut_1.fill(0U);

    // Add custom oid extension data from CertificateExtension vector to buffer
    for (const auto& extension : CertificateExtension) {
        // Serialize OID data length
        buffExtensionOid.inOut_1[buffExtensionOid.inOutSz_1++] = 
        static_cast<std::uint8_t>(extension.oid.size() >> 8); // High byte
        buffExtensionOid.inOut_1[buffExtensionOid.inOutSz_1++] = 
        static_cast<std::uint8_t>(extension.oid.size() & 0xFFU); // Low byte

        // Serialize OID data
        for (const auto& oidElement : extension.oid) {
            buffExtensionOid.inOut_1[buffExtensionOid.inOutSz_1++] = 
            static_cast<std::uint8_t>(oidElement >> 8); // High byte
            buffExtensionOid.inOut_1[buffExtensionOid.inOutSz_1++] = 
            static_cast<std::uint8_t>(oidElement & 0xFFU); // Low byte
        }

        // Serialize DER data length
        buffExtensionOid.inOut_1[buffExtensionOid.inOutSz_1++] = 
        static_cast<std::uint8_t>(extension.data.size() >> 8); // High byte
        buffExtensionOid.inOut_1[buffExtensionOid.inOutSz_1++] = 
        static_cast<std::uint8_t>(extension.data.size() & 0xFFU); // Low byte

        // Serialize DER data
        for (const auto& derByte : extension.data) {
            buffExtensionOid.inOut_1[buffExtensionOid.inOutSz_1++] = derByte;
        }

        // Serialize critical flag
        buffExtensionOid.inOut_1[buffExtensionOid.inOutSz_1++] = 
        static_cast<std::uint8_t>(extension.crit);
    }

    // clear the CertificateExtension vector
    for (auto& extension : CertificateExtension) {
        extension.oid.clear();
        extension.data.clear();
        extension.crit = 0;
    }
    CertificateExtension.clear();

    return {};
}

} // namespace certstore
} // namespace crypto
} // namespace svc
