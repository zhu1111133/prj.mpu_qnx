#include "x509/X509ProviderImpl.hpp"
#include "CryptoLog.hpp"
#include "ara/core/optional.h"
#include "x509/CertificateImpl.hpp"
#include "x509/X509DNImpl.hpp"
#include "ActualInstanceSpecifier.hpp"
#include "ObjectAllocator.hpp"

namespace ara
{
namespace crypto
{
namespace x509
{
/* RULECHECKER_comment(4, 2, check_expensive_to_copy_in_parameter,
"X509ProviderImpl has to take ownership of the unique_ptrs created by the factory in \
entry_point.cpp. For better performance, X509ProviderImpl is not passing ownership of these \
unique_ptrs to other layers, but just references.", true) */
X509ProviderImpl::X509ProviderImpl(std::unique_ptr<ICertificateCreator> creator,
                                   ipc::Connection::Uptr conn):
    X509Provider{},
    mCertCreator{std::move(creator)},
    mConn{std::move(conn)},
    m_handler{*mCertCreator, *mConn}
{
}

core::Result<X509DN::Uptr> X509ProviderImpl::CreateEmptyDn(std::size_t capacity) noexcept
{
    static_cast<void>(capacity);
    return X509DN::Uptr{std::make_unique<X509DNImpl>(*this)};
}

core::Result<X509DN::Uptrc> X509ProviderImpl::BuildDn(core::StringView dn) noexcept
{
    // clang-format off
// RULECHECKER_comment(3, 1, check_function_return_unused, "Cannot get the return value ", true)
    // clang-format on
    // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
    auto dnPtr = std::make_unique<X509DNImpl>(*this);
    dnPtr->SetDn(dn);
    return X509DN::Uptrc{move(dnPtr)};
}

// clang-format off
// RULECHECKER_comment(2, 1, check_function_return_unused, "Function return is not used.", true)
// clang-format on
core::Result<X509DN::Uptrc> X509ProviderImpl::DecodeDn(ReadOnlyMemRegion dn,
                                                       Serializable::FormatId formatId) noexcept
{
    static_cast<void>(formatId);
    // TODO: first decode dn based on formatId and then set into X509DN
    // clang-format off
// RULECHECKER_comment(3, 1, check_reinterpret_cast_extended, "fine because the memory region being casted is a POD array of bytes containing DER/PEM-encoded representation of the Distinguished Name.", true)
    // clang-format on
    // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
    auto dnPtr = reinterpret_cast<const char*>(dn.data());
    return BuildDn(core::StringView{dnPtr, dn.size()});
}

core::Result<Certificate::Uptr>
X509ProviderImpl::ParseCert(ReadOnlyMemRegion cert, Serializable::FormatId formatId) noexcept
{
    return m_handler.ParseCert(this, cert, formatId);
}

core::Result<std::size_t>
X509ProviderImpl::CountCertsInChain(ReadOnlyMemRegion certChain,
                                    Serializable::FormatId formatId) const noexcept
{
    static_cast<void>(certChain);
    static_cast<void>(formatId);

    return core::Result<std::size_t>::FromError(ara::crypto::CryptoErrc::kUnsupported);
}

core::Result<void> X509ProviderImpl::ParseCertChain(core::Vector<Certificate::Uptr>& outcome,
                                                    ReadOnlyMemRegion certChain,
                                                    Serializable::FormatId formatId) noexcept
{
    static_cast<void>(outcome);
    static_cast<void>(certChain);
    static_cast<void>(formatId);
    return core::Result<void>::FromError(ara::crypto::CryptoErrc::kUnsupported);
}

core::Result<void>
X509ProviderImpl::ParseCertChain(core::Vector<Certificate::Uptr>& outcome,
                                 const core::Vector<ReadOnlyMemRegion>& certChain,
                                 Serializable::FormatId formatId) noexcept
{
    static_cast<void>(outcome);
    static_cast<void>(certChain);
    static_cast<void>(formatId);
    return core::Result<void>::FromError(ara::crypto::CryptoErrc::kUnsupported);
}

/* RULECHECKER_comment(3, 1, check_expensive_to_copy_in_parameter,
"Cannot change parameter due to compliance with ar21-11", true) */
Certificate::Status X509ProviderImpl::VerifyCert(Certificate& cert,
                                                 Certificate::Uptr myRoot) noexcept
{
    // TODO: return previous verification status if certificate has not expired.
    // If myRoot is nullptr, use machine root certificates
    if ((myRoot == nullptr))
    {
        LOG_ERROR << "Inside myRoot == nullptr";

        // Load the machine root certificate using LoadCertificate function
        core::InstanceSpecifier MachineRootOfTrustInstancespecifier{"CryptoQTExecutable/RSCP_CryptoQTUser/RP_MachineRoot_2048"};
        // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
        auto machineRoot = LoadCertificate(MachineRootOfTrustInstancespecifier);

        if (!machineRoot.HasValue())
        {
            LOG_ERROR << "Inside machineRoot.HasValue";
            // Failed to load the machine root certificate
            return Certificate::Status::kUnknown;
        }

        // Set myRoot to the machine root certificate
        myRoot = std::move(machineRoot).Value();
    }
    // for an invalid root, status is always kNoTrust
    // if root is invalid , then there is no point sending request to the daemon again.
    if (myRoot->GetStatus() == Certificate::Status::kNoTrust)
    {
        LOG_ERROR << "Root Status is not valid, hence returning error kNoTrust ";
        return Certificate::Status::kNoTrust;
    }

    LOG_ERROR << "Status of Root certificate is : "<<  static_cast<int>(myRoot->GetStatus());

    // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
    auto eeCertImpl = downcastCertificate(&cert);
    if (!eeCertImpl.HasValue())
    {
        return Certificate::Status::kUnknown;
    }
    // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
    auto rootCertImpl = downcastCertificate(myRoot.get());
    if (!rootCertImpl.HasValue())
    {
        return Certificate::Status::kUnknown;
    }
    return m_handler.VerifyCert(*eeCertImpl.Value(), *rootCertImpl.Value());
}

/* RULECHECKER_comment(4, 1, check_expensive_to_copy_in_parameter,
"Cannot change parameter due to compliance with ar21-11", true) */
Certificate::Status
X509ProviderImpl::VerifyCertChain(ara::core::Span<const Certificate::Uptr> chain,
                                  Certificate::Uptr myRoot) const noexcept
{
    PmrVector<CertificateImpl*> chainImpl{{GlobalMemoryPool::get().get_memory_resource()}};
    for (const auto& eeCert: chain)
    {
        // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
        auto eeCertImpl = downcastCertificate(eeCert.get());
        if (!eeCertImpl.HasValue())
        {
            return Certificate::Status::kUnknown;
        }
        chainImpl.push_back(eeCertImpl.Value());
    }

    if (chainImpl.empty())
    {
        // Chain is empty, return kUnknown status
        LOG_ERROR << "Chain is empty";
        return Certificate::Status::kUnknown;
    }
    // If myRoot is nullptr, use machine root certificates
    if ((myRoot == nullptr))
    {
        LOG_ERROR << "Inside myRoot == nullptr";
        // Load the machine root certificate using LoadCertificate function
        ara::core::InstanceSpecifier MachineRootOfTrustInstancespecifier{
            "CryptoQTExecutable/RSCP_CryptoQTUser/RP_MachineRoot_2048"};
    
        // clang-format off
        // RULECHECKER_comment(3, 1, check_pointer_qualifier_cast_const, "Unable to call non-const member function LoadCertificate from within const member function VerifyCertChain. VerifyCertChain is a const member function and we cannot modify it", true)
        // clang-format on
        // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
        auto machineRoot = const_cast<X509ProviderImpl*>(this)->LoadCertificate(MachineRootOfTrustInstancespecifier);

        if (!machineRoot.HasValue())
        {
            LOG_ERROR << "Inside machineRoot.HasValue";
            // Failed to load the machine root certificate
            return Certificate::Status::kUnknown;
        }
        // Set myRoot to the machine root certificate
        myRoot = std::move(machineRoot).Value();
    }
    // for an invalid root, status is always kNoTrust
    // if root is invalid , then there is no point sending request to the daemon again.
    if (myRoot->GetStatus() == Certificate::Status::kNoTrust)
    {
        LOG_ERROR << "Root Status is not valid, hence returning error kNoTrust ";
        return Certificate::Status::kNoTrust;
    }

    LOG_ERROR << "Status of Root certificate is : "<<  static_cast<int>(myRoot->GetStatus());

    // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
    auto myRootImpl = downcastCertificate(myRoot.get());
    if (!myRootImpl.HasValue())
    {
        return Certificate::Status::kUnknown;
    }

    return m_handler.VerifyCertChain(chainImpl, *myRootImpl.Value());
}

core::Result<bool> X509ProviderImpl::ImportCrl(ReadOnlyMemRegion crl) noexcept
{
    static_cast<void>(crl);
    return core::Result<bool>::FromError(ara::crypto::CryptoErrc::kUnsupported);
}

/* RULECHECKER_comment(4, 1, check_expensive_to_copy_in_parameter,
"Cannot change parameter due to compliance with ar21-11", true) */
core::Result<void>
X509ProviderImpl::Import(const Certificate& cert,
                         core::Optional<core::InstanceSpecifier> iSpecify) noexcept
{
    if (iSpecify.has_value())
    {
        // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
        auto actualIspecResult = CreateActualInstanceSpecifier(*iSpecify);
        if (!actualIspecResult)
        {
            return core::Result<void>::FromError(actualIspecResult.Error());
        }
        // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
        iSpecify = core::InstanceSpecifier{std::move(actualIspecResult).Value()};
    }

    // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
    auto certImpl = downcastConstCertificate(&cert);
    if (!certImpl.HasValue())
    {
        return core::Result<void>::FromError(ara::crypto::CryptoErrc::kInvalidArgument);
    }

    return m_handler.Import(*certImpl.Value(), iSpecify);
}

/* RULECHECKER_comment(4, 1, check_expensive_to_copy_in_parameter,
"Cannot change parameter due to compliance with ar21-11", true) */
core::Result<void>
X509ProviderImpl::Import(const Certificate& cert,
                         core::Optional<core::InstanceSpecifier> iSpecify, FunctionalCluster fc) noexcept
{
    if (fc == FunctionalCluster::kAraCom)
    {
        // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
        auto certImpl = downcastConstCertificate(&cert);
        if (!certImpl.HasValue())
        {
            return core::Result<void>::FromError(ara::crypto::CryptoErrc::kInvalidArgument);
        }
        // send Import request to the daemon with the InstanceSpecifier
        // given by the user without prepending the ProcessIdentifier
        return m_handler.Import(*certImpl.Value(), iSpecify);
    }
    else
    {
        LOG_ERROR << "the given FunctionalCluster is not supported";
        return core::Result<void>::FromError(ara::crypto::CryptoErrc::kUnsupported);
    }
}

// coverity[autosar_cpp14_a8_4_11_violation] Cannot change since fun prototype is already specified (SWS_CRYPT_40622) by the autosar(ar21-11)
bool X509ProviderImpl::Remove(Certificate::Uptrc&& cert) noexcept
{
    // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
    auto certImpl = downcastConstCertificate(cert.get());
    if (!certImpl.HasValue())
    {
        // invalid parameter. cert won't be removed
        return false;
    }
    // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
    auto ret = m_handler.Remove(*certImpl.Value());

    // make astree happy: try to get rid of check_consume_parameter: check failed (violates
    // AUTOSAR.8.4.5A-required)
    // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
    auto sinkCert = std::move(cert);

    return ret;
}

core::Result<void> X509ProviderImpl::SetPendingStatus(const CertSignRequest& request) noexcept
{
    static_cast<void>(request);
    return core::Result<void>::FromError(ara::crypto::CryptoErrc::kUnsupported);
}

core::Result<void> X509ProviderImpl::SetAsRootOfTrust(const Certificate& caCert) noexcept
{
    static_cast<void>(caCert);
    return core::Result<void>::FromError(ara::crypto::CryptoErrc::kUnsupported);
}

/* RULECHECKER_comment(4, 1, check_expensive_to_copy_in_parameter,
"Cannot change parameter due to compliance with ar21-11", true) */
core::Result<OcspRequest::Uptrc> X509ProviderImpl::CreateOcspRequest(
    const Certificate& cert,
    core::Optional<const cryp::SignerPrivateCtx::Uptr> signer) noexcept
{
    static_cast<void>(cert);
    static_cast<void>(signer);
    return core::Result<OcspRequest::Uptrc>::FromError(ara::crypto::CryptoErrc::kUnsupported);
}

/* RULECHECKER_comment(4, 1, check_expensive_to_copy_in_parameter,
"Cannot change parameter due to compliance with ar21-11", true) */
core::Result<OcspRequest::Uptrc> X509ProviderImpl::CreateOcspRequest(
    const core::Vector<const Certificate*>& certList,
    core::Optional<const cryp::SignerPrivateCtx::Uptr> signer) noexcept
{
    static_cast<void>(certList);
    static_cast<void>(signer);
    return core::Result<OcspRequest::Uptrc>::FromError(ara::crypto::CryptoErrc::kUnsupported);
}

OcspResponse::Uptrc X509ProviderImpl::ParseOcspResponse(ReadOnlyMemRegion response) const noexcept
{
    static_cast<void>(response);
    return nullptr;
}

core::Result<bool>
X509ProviderImpl::CheckCertStatus(Certificate& cert,
                                  const OcspResponse& ocspResponse) const noexcept
{
    static_cast<void>(cert);
    static_cast<void>(ocspResponse);
    return core::Result<bool>::FromError(ara::crypto::CryptoErrc::kUnsupported);
}

core::Result<bool>
X509ProviderImpl::CheckCertStatus(const core::Vector<Certificate*>& certList,
                                  const OcspResponse& ocspResponse) const noexcept
{
    static_cast<void>(certList);
    static_cast<void>(ocspResponse);

    return core::Result<bool>::FromError(ara::crypto::CryptoErrc::kUnsupported);
}

ara::core::Vector<Certificate::Uptrc>
X509ProviderImpl::FindCertByDn(const X509DN& subjectDn,
                               const X509DN& issuerDn,
                               time_t validityTimePoint) noexcept

{
    static_cast<void>(subjectDn);
    static_cast<void>(issuerDn);
    static_cast<void>(validityTimePoint);
    /*DEF_FUN_LOG;
    auto subject = subjectDn.GetDnString().Value();
    auto issuer = issuerDn.GetDnString().Value();

    // TODO certIndex?!
    const ReadOnlyMemRegion memSubject(reinterpret_cast<const unsigned char*>(subject.data()),
                                       subject.size());
    const ReadOnlyMemRegion memIssuer(reinterpret_cast<const unsigned char*>(issuer.data()),
                                      issuer.size());

    std::size_t outPubSize;
    std::uint32_t keyId;
    ara::crypto::Guid generator;
    std::uint64_t version;

    auto err = m_handler->findCertByDn(memIssuer,
                                       memSubject,
                                       validityTimePoint,
                                       keyId,
                                       generator,
                                       version,
                                       outPubSize,
                                       Certificate::kFormatDerEncoded);
    if (err != CryptoErrc::kNoError)
    {
        LOG_ERROR << "find failed: " <<  err.Message();
        return Certificate::Uptr{};
    }

    CertificateImpl* pImpCert = new CertificateImpl(this);

    X509DNImpl issuerDnImp{this};
    auto resultDn = issuerDn.GetDnString().Value();
    issuerDnImp.SetDn(resultDn);
    pImpCert->setIssuerDn(issuerDnImp);

    X509DNImpl subjectDnImpl{this};
    resultDn = subjectDn.GetDnString().Value();
    subjectDnImpl.SetDn(resultDn);
    pImpCert->setSubjectDn(subjectDnImpl);

    CryptoObjectUid couid;
    couid.mGeneratorUid = generator;
    couid.mVersionStamp = version;
    pImpCert->getX509PubKeyInfo().setCOIdentifier({CryptoObjectType::kPublicKey, couid, keyId});
    pImpCert->getX509PubKeyInfo().setPubSize(outPubSize);*/

    return {};
}

/* RULECHECKER_comment(4, 1, check_expensive_to_copy_in_parameter,
"Cannot change parameter due to compliance with ar21-11", true) */
ara::core::Vector<Certificate::Uptrc>
X509ProviderImpl::FindCertByKeyIds(ReadOnlyMemRegion subjectKeyId,
                                   ara::core::Optional<ReadOnlyMemRegion> authorityKeyId) noexcept
{
    static_cast<void>(subjectKeyId);
    static_cast<void>(authorityKeyId);

    /* DEF_FUN_LOG

     std::uint32_t keyId;
     ara::crypto::Guid generator;
     std::uint64_t version;
     std::size_t outPubSize;
     std::unique_ptr<std::uint8_t[]> outDNSubject(new (std::nothrow) std::uint8_t[CERT_MAX_NAME]);
     size_t outDNSubSize;
     std::unique_ptr<std::uint8_t[]> outDNIssuer(new (std::nothrow) std::uint8_t[CERT_MAX_NAME]);
     size_t outDNIssSize;

     auto err = m_handler->findCertByKeyIds(subjectKeyId,
                                            authorityKeyId,
                                            outDNSubject.get(),
                                            outDNSubSize,
                                            outDNIssuer.get(),
                                            outDNIssSize,
                                            keyId,
                                            generator,
                                            version,
                                            outPubSize,
                                            Certificate::kFormatDerEncoded);
     if (err != CryptoErrc::kNoError)
     {
         LOG_ERROR << "find failed: " <<  err.Message();
         return Certificate::Uptr{};
     }

     CertificateImpl* pImpCert = new CertificateImpl(this);

     std::string outSub(outDNSubject.get(), outDNSubject.get() + outDNSubSize);
     std::string outIss(outDNIssuer.get(), outDNIssuer.get() + outDNIssSize);

     LOG_INFO << __func__ << " SubjectDn = " << outSub;
     LOG_INFO << __func__ << " IssuerDn = " <<  outIss;

     X509DNImpl aSubDn{this};
     X509DNImpl anIssDn{this};
     aSubDn.SetDn(outSub.c_str());
     anIssDn.SetDn(outIss.c_str());
     pImpCert->setSubjectDn(aSubDn);
     pImpCert->setIssuerDn(anIssDn);

     CryptoObjectUid couid;
     couid.mGeneratorUid = generator;
     couid.mVersionStamp = version;
     pImpCert->getX509PubKeyInfo().setCOIdentifier({CryptoObjectType::kPublicKey, couid, keyId});
     pImpCert->getX509PubKeyInfo().setPubSize(outPubSize);*/

    return {};
}

ara::core::Result<Certificate::Uptrc>
X509ProviderImpl::FindCertBySn(ReadOnlyMemRegion sn, const X509DN& issuerDn) noexcept
{
    static_cast<void>(sn);
    static_cast<void>(issuerDn);
    return m_handler.FindCertBySn(this, sn, issuerDn);
}

core::Result<CertSignRequest::Uptrc>
X509ProviderImpl::ParseCertSignRequest(ReadOnlyMemRegion csr, bool withMetaData) noexcept
{
    static_cast<void>(csr);
    static_cast<void>(withMetaData);
    return core::Result<CertSignRequest::Uptrc>::FromError(ara::crypto::CryptoErrc::kUnsupported);
}

void X509ProviderImpl::CleanupVolatileStorage() noexcept
{
    m_handler.CleanupVolatileStorage();
}

core::Result<X509Extensions::Uptr>
X509ProviderImpl::CreateEmptyExtensions(std::size_t capacity) noexcept
{
    static_cast<void>(capacity);
    return core::Result<X509Extensions::Uptr>::FromError(ara::crypto::CryptoErrc::kUnsupported);
}

ara::core::Result<bool> X509ProviderImpl::UpdateCrlOnline(const Certificate& caCert) noexcept
{
    static_cast<void>(caCert);
    return ara::core::Result<bool>::FromError(ara::crypto::CryptoErrc::kUnsupported);
}

ara::core::Result<void> X509ProviderImpl::SendRequest(const CertSignRequest& request,
                                                      bool toVolatile) noexcept
{
    static_cast<void>(request);
    static_cast<void>(toVolatile);
    return ara::core::Result<void>::FromError(ara::crypto::CryptoErrc::kUnsupported);
}

ara::core::Result<Certificate::Status>
X509ProviderImpl::CheckCertStatusOnline(Certificate& cert) noexcept
{
    static_cast<void>(cert);
    return ara::core::Result<Certificate::Status>::FromError(ara::crypto::CryptoErrc::kUnsupported);
}

/* RULECHECKER_comment(5, 1, check_expensive_to_copy_in_parameter,
"Cannot change parameter due to compliance with ar21-11", true) */
// coverity[autosar_cpp14_a8_4_11_violation] Cannot change since fun prototype is already specified (SWS_CRYPT_40914) by the autosar(ar21-11)
ara::core::Result<void> X509ProviderImpl::ParseCustomCertExtensions(
    const Certificate& cert,
    std::unique_ptr<X509CustomExtensionsParser> customExtensionsParser) const noexcept
{
    auto certImpl = downcastConstCertificate(&cert);
    if (!certImpl.HasValue())
    {
        return core::Result<void>::FromError(ara::crypto::CryptoErrc::kInvalidArgument);
    }
    return m_handler.ParseCustomCertExtensions(*certImpl.Value(), std::move(customExtensionsParser));
}

/* RULECHECKER_comment(5, 1, check_expensive_to_copy_in_parameter,
"Cannot change parameter due to compliance with ar21-11", true) */
// coverity[autosar_cpp14_a8_4_11_violation] Cannot change since fun prototype is already specified (SWS_CRYPT_40915) by the autosar(ar21-11)
ara::core::Result<void> X509ProviderImpl::ParseCustomCertExtensions(
    const Certificate& cert,
    std::unique_ptr<X509CustomExtensionsParser> customExtensionsParser,
    X509CustomExtensionsParser::Oid oid) const noexcept
{
    auto certImpl = downcastConstCertificate(&cert);
    if (!certImpl.HasValue())
    {
        return core::Result<void>::FromError(ara::crypto::CryptoErrc::kInvalidArgument);
    }
    return m_handler.ParseCustomCertExtensions(*certImpl.Value(), std::move(customExtensionsParser), oid);
}

/* RULECHECKER_comment(5, 1, check_expensive_to_copy_in_parameter,
"Cannot change parameter due to compliance with ar21-11", true) */
// coverity[autosar_cpp14_a8_4_11_violation] Cannot change since fun prototype is already specified (SWS_CRYPT_40915) by the autosar(ar21-11)
ara::core::Result<bool> X509ProviderImpl::skipValidityDateCheck(
    X509CustomExtensionsParser::Oid oid)  noexcept
{
    return m_handler.skipValidityDateCheck(oid);
}

/* RULECHECKER_comment(5, 1, check_max_parameters,
"Cannot change parameter due to compliance with ar21-11", true) */
/* RULECHECKER_comment(3, 1, check_expensive_to_copy_in_parameter,
"Cannot change parameter due to compliance with ar21-11", true) */
core::Result<CertSignRequest::Uptrc>
X509ProviderImpl::CreateCertSignRequest(cryp::SignerPrivateCtx::Uptr signerCtx,
                                        ReadOnlyMemRegion derSubjectDN,
                                        ReadOnlyMemRegion x509Extensions,
                                        unsigned version) const noexcept
{
    static_cast<void>(signerCtx);
    static_cast<void>(derSubjectDN);
    static_cast<void>(x509Extensions);
    static_cast<void>(version);
    return core::Result<CertSignRequest::Uptrc>::FromError(ara::crypto::CryptoErrc::kUnsupported);
}

core::Result<Certificate::Uptr>
X509ProviderImpl::LoadCertificate(core::InstanceSpecifier& iSpecify) noexcept
{
     // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    auto actualIspecResult = CreateActualInstanceSpecifier(iSpecify);
    if (!actualIspecResult)
    {
        return core::Result<Certificate::Uptr>::FromError(actualIspecResult.Error());
    }
    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    auto actualIspec = core::InstanceSpecifier{std::move(actualIspecResult).Value()};

    return m_handler.LoadCertificate(this, actualIspec);
}

core::Result<Certificate::Uptr>
X509ProviderImpl::LoadCertificate(core::InstanceSpecifier& iSpecify, FunctionalCluster fc) noexcept
{
    if (fc == FunctionalCluster::kAraCom)
    {
        static_cast<void>(iSpecify);
        // send LoadCertificate request to the daemon with the InstanceSpecifier
        // given by the user without prepending the ProcessIdentifier
        return m_handler.LoadCertificate(this, iSpecify);
    }
    else
    {
        LOG_ERROR << "the given FunctionalCluster is not supported";
        return core::Result<Certificate::Uptr>::FromError(ara::crypto::CryptoErrc::kUnsupported);
    }
}

/* RULECHECKER_comment(5, 1, check_polymorphic_downcast,
"Safe here because Certificate is an abstract class. The only concrete class derived from it in \
VRTE is CertificateImpl. We need to downcast to access concrete class' members", true) */
core::Result<CertificateImpl*> X509ProviderImpl::downcastCertificate(Certificate* baseCert)
{
    // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
    auto ptr = dynamic_cast<CertificateImpl*>(baseCert);
    if (ptr != nullptr)
    {
        // cast is successful
        return ptr;
    }
    else
    {
        return core::Result<CertificateImpl*>::FromError(ara::crypto::CryptoErrc::kInvalidArgument);
    }
}

/* RULECHECKER_comment(6, 1, check_polymorphic_downcast,
"Safe here because Certificate is an abstract class. The only concrete class derived from it in \
VRTE is CertificateImpl. We need to downcast to access concrete class' members", true) */
core::Result<const CertificateImpl*>
X509ProviderImpl::downcastConstCertificate(const Certificate* baseCert)
{
    // coverity[autosar_cpp14_a8_5_2_violation] A variable of type auto shall not be initialized using {} as per A8-5-3
    auto ptr = dynamic_cast<const CertificateImpl*>(baseCert);
    if (ptr != nullptr)
    {
        // cast is successful
        return ptr;
    }
    else
    {
        return core::Result<const CertificateImpl*>::FromError(
            ara::crypto::CryptoErrc::kInvalidArgument);
    }
}

// coverity[autosar_cpp14_a18_5_9_violation:FALSE] see #64289
// coverity[cert_mem55_cpp_violation:FALSE] see #64289
void* X509ProviderImpl::operator new(std::size_t count) noexcept
{
    return GetObjectAllocator().AllocCryptoX509Impl(count);
}

void X509ProviderImpl::operator delete(void* ptr) noexcept
{
    GetObjectAllocator().FreeCryptoX509Impl(ptr);
}

} // namespace x509
} // namespace crypto
} // namespace ara
