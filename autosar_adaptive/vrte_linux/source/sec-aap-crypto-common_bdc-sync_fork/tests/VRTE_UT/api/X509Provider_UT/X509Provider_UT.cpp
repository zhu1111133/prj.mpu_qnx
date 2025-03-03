//*********************************************************************************************************************
//
//   _   _____  __________        (C) All rights reserved by ROBERT BOSCH GMBH, STUTTGART
//  | | / / _ \/_  __/ __/
//  | |/ / , _/ / / / _/          The reproduction, distribution and utilization of this document as
//  | | /   \   /  /  /_                  well as the
//  |___/_/|_| /_/ /___/          communication of its contents to others without explicit
//  authorization is prohibited.
//                                Offenders will be held liable for the payment of damages.
//                                All rights reserved in the event of the grant of a patent, utility
//                                model or design.
//
//*********************************************************************************************************************
/// @file
/// @brief     Unit test  for X509ProviderImpl class
/// @author    VRTE security team
/// @copyright 2022

#include <cstring>
#include <iostream>
#include <memory>
#include <utility>
#include <vector>

#include "AlgId.hpp"
#include "CertificateCreatorMock.hpp"
#include "IpcHelper.hpp"
#include "mem_region.h"
#include "x509/X509ProviderHandler.hpp"
#include "x509/X509ProviderImpl.hpp"
#include "gmock/gmock.h"
#include "gtest/gtest.h"

namespace ara
{
namespace crypto
{
namespace x509
{
namespace ut
{
using ::testing::NiceMock;
using ::testing::NotNull;
using ::testing::Pointee;

#define DEFAULT_BYTE_ARRAY ("1234567890")
#define ALTERNATIVE_BYTE_ARRAY ("24680")

ipc::certificateAttributes decodedCert{Serializable::kFormatDerEncoded,
                                       0,
                                       std::numeric_limits<time_t>::min(),
                                       std::numeric_limits<time_t>::min(),
                                       sizeof(DEFAULT_BYTE_ARRAY),
                                       sizeof(DEFAULT_BYTE_ARRAY),
                                       sizeof(DEFAULT_BYTE_ARRAY),
                                       sizeof(DEFAULT_BYTE_ARRAY),
                                       sizeof(DEFAULT_BYTE_ARRAY),
                                       sizeof(DEFAULT_BYTE_ARRAY),
                                       DEFAULT_BYTE_ARRAY,
                                       DEFAULT_BYTE_ARRAY,
                                       DEFAULT_BYTE_ARRAY,
                                       DEFAULT_BYTE_ARRAY,
                                       DEFAULT_BYTE_ARRAY,
                                       DEFAULT_BYTE_ARRAY,
                                       CtxAlgId::REC_RSA_4096,
                                       CtxAlgId::SHA_512,
                                       CtxAlgId::RSASSA_PKCS1_v1_5_SHA_256_RSA_4096,
                                       0,
                                       std::numeric_limits<size_t>::min(),
                                       0};

MATCHER_P(MatchCertificateAttributesStruct, targetStruct, "")
{
    if (arg.certFormat != targetStruct.certFormat)
        return false;
    if (arg.x509Version != targetStruct.x509Version)
        return false;
    if (arg.startTime != targetStruct.startTime)
        return false;
    if (arg.endTime != targetStruct.endTime)
        return false;
    if (arg.subjectDnSize != targetStruct.subjectDnSize)
        return false;
    if (arg.issuerDnSize != targetStruct.issuerDnSize)
        return false;
    if (arg.subjectKeyIdSize != targetStruct.subjectKeyIdSize)
        return false;
    if (arg.authorityKeyIdSize != targetStruct.authorityKeyIdSize)
        return false;
    if (arg.serialNumberSize != targetStruct.serialNumberSize)
        return false;
    if (arg.rawKeySize != targetStruct.rawKeySize)
        return false;

    if (memcmp(arg.subjectDn.data(), targetStruct.subjectDn.data(), targetStruct.subjectDnSize))
        return false;
    if (memcmp(arg.issuerDn.data(), targetStruct.issuerDn.data(), targetStruct.issuerDnSize))
        return false;
    if (memcmp(arg.subjectKeyId.data(),
               targetStruct.subjectKeyId.data(),
               targetStruct.subjectKeyIdSize))
        return false;
    if (memcmp(arg.authorityKeyId.data(),
               targetStruct.authorityKeyId.data(),
               targetStruct.authorityKeyIdSize))
        return false;
    if (memcmp(arg.serialNumber.data(),
               targetStruct.serialNumber.data(),
               targetStruct.serialNumberSize))
        return false;
    if (memcmp(arg.rawKey.data(), targetStruct.rawKey.data(), targetStruct.rawKeySize))
        return false;

    if (arg.algId != targetStruct.algId)
        return false;
    if (arg.hashAlgId != targetStruct.hashAlgId)
        return false;
    if (arg.signatureAlgId != targetStruct.signatureAlgId)
        return false;
    if (arg.hashSize != targetStruct.hashSize)
        return false;
    if (arg.signatureSize != targetStruct.signatureSize)
        return false;
    if (arg.certStatus != targetStruct.certStatus)
        return false;

    return true;
}

/// @brief Unit Test of class X509ProviderImpl
///
/// @defgroup X509Provider_Unit_Test X509Provider Unit Tests
/// @verbatim embed:rst:leading-slashes
///   .. test_spec:: X509Provider Unit Test
///      :id: TS_UNIT_X509PROVIDER
///      :status: accepted
///      :tests:
///      :satisfied_by: X509Provider_UT_Report
///
///      **Test Scope**
///
///      | Verify the behaviour of X509Provider. This tests all elements and methods of the class.
///
///      **Test Design**
///
///      Google test with interfaces for class X509ProviderImpl
///
/// @endverbatim

TEST(TestX509ProviderImpl, ParseCert_MakingIpcCallWithAppropriateRequestID)
{
    // Arrange
    ipc::ut::IpcHelper ipc{ipc::CtxID::Invalid};
    std::unique_ptr<X509ProviderImpl> lX509ProviderImpl =
        std::make_unique<X509ProviderImpl>(std::make_unique<NiceMock<CertificateCreatorMock>>(),
                                           ipc::Connection::Uptr{ipc.mMock});
    ReadOnlyMemRegion cert;
    Serializable::FormatId formatId = Serializable::kFormatDerEncoded;

    ipc.Send_ExpectOnceWithReqId(true, ipc::ReqID::X509ParseCertificate);

    // Act
    auto result = lX509ProviderImpl->ParseCert(cert, formatId);
}

TEST(TestX509ProviderImpl, ParseCert_IPCFail_RecvFails)
{
    // Arrange
    ipc::ut::IpcHelper ipc{ipc::CtxID::Invalid};
    std::unique_ptr<X509ProviderImpl> lX509ProviderImpl =
        std::make_unique<X509ProviderImpl>(std::make_unique<CertificateCreatorMock>(),
                                           ipc::Connection::Uptr{ipc.mMock});
    ON_CALL(*(ipc.mMock), Recv).WillByDefault(testing::Return(false));
    ReadOnlyMemRegion cert;
    Serializable::FormatId formatId = Serializable::kFormatDerEncoded;
    // Act
    auto result = lX509ProviderImpl->ParseCert(cert, formatId);
    // Assert
    ASSERT_FALSE(result.HasValue())
        << "when ipc Recv fails result should not have value , rather an error";
    ASSERT_TRUE(result.CheckError(CryptoErrc::kRuntimeFault))
        << "Error code must be set to an appropriate value";
}

TEST(TestX509ProviderImpl, ParseCert_IPCFail_SendFails)
{
    // Arrange
    ipc::ut::IpcHelper ipc{ipc::CtxID::Invalid};
    std::unique_ptr<X509ProviderImpl> lX509ProviderImpl =
        std::make_unique<X509ProviderImpl>(std::make_unique<CertificateCreatorMock>(),
                                           ipc::Connection::Uptr{ipc.mMock});
    ON_CALL(*(ipc.mMock), Send).WillByDefault(testing::Return(false));
    ReadOnlyMemRegion cert;
    Serializable::FormatId formatId = Serializable::kFormatDerEncoded;
    // Act
    auto result = lX509ProviderImpl->ParseCert(cert, formatId);
    // Assert
    ASSERT_FALSE(result.HasValue())
        << "when ipc Send fails result should not have value , rather an error";
    ASSERT_TRUE(result.CheckError(CryptoErrc::kRuntimeFault))
        << "Error code must be set to an appropriate value";
}
TEST(TestX509ProviderImpl, ParseCert_GetTargetMemFails)
{
    // Arrange
    ipc::ut::IpcHelper ipc{ipc::CtxID::Invalid};
    std::unique_ptr<X509ProviderImpl> lX509ProviderImpl =
        std::make_unique<X509ProviderImpl>(std::make_unique<CertificateCreatorMock>(),
                                           ipc::Connection::Uptr{ipc.mMock});
    ON_CALL(*(ipc.mMock), GetTargetMem).WillByDefault(testing::Return(nullptr));
    ReadOnlyMemRegion cert;
    Serializable::FormatId formatId = Serializable::kFormatDerEncoded;
    // Act
    auto result = lX509ProviderImpl->ParseCert(cert, formatId);
    // Assert
    ASSERT_FALSE(result.HasValue())
        << "when ipc Recv fails result should not have value , rather an error";
    ASSERT_TRUE(result.CheckError(CryptoErrc::kRuntimeFault))
        << "Error code must be set to an appropriate value";
}

TEST(TestX509ProviderImpl, ParseCert_InvalidArgumentErrorFromIPC)
{
    // Arrange
    ipc::ut::IpcHelper ipc{ipc::CtxID::Invalid};
    std::unique_ptr<X509ProviderImpl> lX509ProviderImpl =
        std::make_unique<X509ProviderImpl>(std::make_unique<CertificateCreatorMock>(),
                                           ipc::Connection::Uptr{ipc.mMock});

    ReadOnlyMemRegion cert;
    Serializable::FormatId formatId =
        Serializable::kFormatDerEncoded; // format does not matter for this test case

    // for all error codes other than no error case!
    // currently only 2 error codes are supported for ParseCert
    // refer SWS_CRYPT_40614
    ipc.mTargetMem->ErrorCode = CryptoErrc::kInvalidArgument;
    // Act
    auto result = lX509ProviderImpl->ParseCert(cert, formatId);
    // Assert
    ASSERT_FALSE(result.HasValue()) << "when an error code is set in CryptoDataType then "
                                       "result should not contain value , rather an error!";
    ASSERT_TRUE(result.CheckError(CryptoErrc::kInvalidArgument))
        << "Error code must be set to an appropriate value";
}
TEST(TestX509ProviderImpl, ParseCert_UnknownIdentifierErrorFromIPC)
{
    // Arrange
    ipc::ut::IpcHelper ipc{ipc::CtxID::Invalid};
    std::unique_ptr<X509ProviderImpl> lX509ProviderImpl =
        std::make_unique<X509ProviderImpl>(std::make_unique<CertificateCreatorMock>(),
                                           ipc::Connection::Uptr{ipc.mMock});

    ReadOnlyMemRegion cert;
    Serializable::FormatId formatId = Serializable::kFormatDerEncoded; // format does not matter for
                                                                       // this test case Act

    // for all error codes other than no error case!
    // currently only 2 error codes are supported for ParseCert
    // refer SWS_CRYPT_40614
    ipc.mTargetMem->ErrorCode = CryptoErrc::kUnknownIdentifier;
    auto result = lX509ProviderImpl->ParseCert(cert, formatId);
    // Assert
    ASSERT_FALSE(result.HasValue()) << "when an error code is set in CryptoDataType then "
                                       "result should not contain value , rather an error!";
    ASSERT_TRUE(result.CheckError(CryptoErrc::kUnknownIdentifier))
        << "Error code must be set to an appropriate value";
}

// should API forward call to daemon if invalid format is passed ?
TEST(TestX509ProviderImpl, ParseCert_InvalidFormatOfCertificate_DefaultFormat)
{
    // Arrange
    ipc::ut::IpcHelper ipc{ipc::CtxID::Invalid};
    std::unique_ptr<X509ProviderImpl> lX509ProviderImpl =
        std::make_unique<X509ProviderImpl>(std::make_unique<CertificateCreatorMock>(),
                                           ipc::Connection::Uptr{ipc.mMock});

    ReadOnlyMemRegion cert;
    Serializable::FormatId formatId = Serializable::kFormatDefault;

    auto result = lX509ProviderImpl->ParseCert(cert, formatId);
    // Assert
    ASSERT_FALSE(result.HasValue()) << "when an error code is set in CryptoDataType then "
                                       "result should not contain value , rather an error!";
    ASSERT_TRUE(result.CheckError(CryptoErrc::kUnknownIdentifier))
        << "Error code must be set to an appropriate value";
}

// should API forward call to daemon if invalid format is passed ?
TEST(TestX509ProviderImpl, ParseCert_InvalidFormatOfCertificate_FormatRawValueOnly)
{
    // Arrange
    ipc::ut::IpcHelper ipc{ipc::CtxID::Invalid};
    std::unique_ptr<X509ProviderImpl> lX509ProviderImpl =
        std::make_unique<X509ProviderImpl>(std::make_unique<CertificateCreatorMock>(),
                                           ipc::Connection::Uptr{ipc.mMock});

    ReadOnlyMemRegion cert;
    Serializable::FormatId formatId = Serializable::kFormatRawValueOnly;

    auto result = lX509ProviderImpl->ParseCert(cert, formatId);
    // Assert
    ASSERT_FALSE(result.HasValue()) << "when an error code is set in CryptoDataType then "
                                       "result should not contain value , rather an error!";
    ASSERT_TRUE(result.CheckError(CryptoErrc::kUnknownIdentifier))
        << "Error code must be set to an appropriate value";

    // todo : extend if formats are extended in the future
}

TEST(TestX509ProviderImpl, ParseCert)
{
    ipc::ut::IpcHelper ipcHelperCert{ipc::CtxID::X509CertProvider};
    X509Provider* x509Provider = nullptr;

    auto certImpl = core::Result<Certificate::Uptr>::FromValue(
        std::make_unique<CertificateImpl>(*x509Provider,
                                          ipc::Connection::Uptr{ipcHelperCert.mMock},
                                          0,
                                          decodedCert));
    auto rawPtrToManagedCert = certImpl.Value().get();

    const auto dummyCertHandleId = 123;
    auto certCreatorMock = std::make_unique<CertificateCreatorMock>();
    EXPECT_CALL(
        *certCreatorMock,
        CreateCertificate(_, dummyCertHandleId, MatchCertificateAttributesStruct(decodedCert)))
        .WillOnce(Return(ByMove(std::move(certImpl))));

    ipc::ut::IpcHelper ipcHelperProvider{ipc::CtxID::X509Provider};
    ipcHelperProvider.mTargetMem->certAttr = decodedCert;
    ipcHelperProvider.mTargetMem->KeyHandleId = dummyCertHandleId;
    ipcHelperProvider.Send_ExpectOnceWithReqId(true, ipc::ReqID::X509ParseCertificate);

    X509ProviderImpl x509ProviderImpl(std::move(certCreatorMock),
                                      ipc::Connection::Uptr{ipcHelperProvider.mMock});

    std::uint8_t certData[] = {0x01, 0x02, 0x03, 0x04};
    ReadOnlyMemRegion cert(certData, sizeof(certData));
    Serializable::FormatId formatId = Serializable::kFormatDerEncoded;
    auto result = x509ProviderImpl.ParseCert(cert, formatId);

    ASSERT_EQ(cert.size(), ipcHelperProvider.mTargetMem->buffType.inOutSz_1);
    ASSERT_TRUE(0 == memcmp(cert.data(),
                            ipcHelperProvider.mTargetMem->buffType.inOut_1.data(),
                            cert.size()));
    ASSERT_EQ(formatId, ipcHelperProvider.mTargetMem->certAttr.certFormat);

    ASSERT_TRUE(result.HasValue());
    ASSERT_EQ(rawPtrToManagedCert, result.Value().get());
}

TEST(TestX509ProviderImpl, ParseCert_CertificateObjectCreationFail)
{
    // Arrange
    ipc::ut::IpcHelper ipc{ipc::CtxID::Invalid};

    auto certImpl = core::Result<Certificate::Uptr>::FromError(CryptoErrc::kRuntimeFault);

    std::unique_ptr<ICertificateCreator> creator = std::make_unique<CertificateCreatorMock>();
    auto creatorRaw = creator.get();
    std::unique_ptr<X509ProviderImpl> lX509ProviderImpl =
        std::make_unique<X509ProviderImpl>(std::move(creator), ipc::Connection::Uptr{ipc.mMock});

    ReadOnlyMemRegion cert;
    Serializable::FormatId formatId = Serializable::kFormatDerEncoded;
    // Act
    ipc.mTargetMem->ErrorCode = CryptoErrc::kNoError;
    CertificateCreatorMock* creatorMock = dynamic_cast<CertificateCreatorMock*>(
        creatorRaw); // well this is test code not prduction code , dynamic_cast is fine!
    EXPECT_CALL(*creatorMock, CreateCertificate)
        .WillOnce(testing::Return(ByMove(std::move(certImpl))));
    auto result = lX509ProviderImpl->ParseCert(cert, formatId);
    ASSERT_FALSE(result.HasValue());
}

TEST(TestX509ProviderImpl, VerifyCert_MakingIpcCallSendFailure)
{
    // Arrange
    ipc::ut::IpcHelper ipc{ipc::CtxID::Invalid};
    std::unique_ptr<X509ProviderImpl> lX509ProviderImpl =
        std::make_unique<X509ProviderImpl>(std::make_unique<NiceMock<CertificateCreatorMock>>(),
                                           ipc::Connection::Uptr{ipc.mMock});
    ipc::ut::IpcHelper ipcCertA{ipc::CtxID::X509CertProvider};
    X509Provider* x509Provider = nullptr;
    CertificateImpl certificate(*x509Provider,
                                ipc::Connection::Uptr{ipcCertA.mMock},
                                0,
                                decodedCert);
    certificate.SetStatus(Certificate::Status::kValid);

    ipc::ut::IpcHelper ipcCertB{ipc::CtxID::X509CertProvider};
    CertificateImpl::Uptr root =
        std::make_unique<NiceMock<CertificateImpl>>(*x509Provider,
                                                    ipc::Connection::Uptr{ipcCertB.mMock},
                                                    0,
                                                    decodedCert);

    root->SetStatus(Certificate::Status::kValid);

    // Act
    ON_CALL(*(ipc.mMock), Send).WillByDefault(testing::Return(false));

    auto res = lX509ProviderImpl->VerifyCert(certificate, std::move(root));

    ASSERT_EQ(Certificate::Status::kUnknown, res);
}

TEST(TestX509ProviderImpl, VerifyCert_Error)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::Invalid};
    std::unique_ptr<X509ProviderImpl> lX509ProviderImpl =
        std::make_unique<X509ProviderImpl>(std::make_unique<NiceMock<CertificateCreatorMock>>(),
                                           ipc::Connection::Uptr{ipc.mMock});
    ipc::ut::IpcHelper ipcCertA{ipc::CtxID::X509CertProvider};
    X509Provider* x509Provider = nullptr;
    CertificateImpl certificate(*x509Provider,
                                ipc::Connection::Uptr{ipcCertA.mMock},
                                0,
                                decodedCert);
    certificate.SetStatus(Certificate::Status::kValid);

    ipc::ut::IpcHelper ipcCertB{ipc::CtxID::X509CertProvider};
    CertificateImpl::Uptr root =
        std::make_unique<NiceMock<CertificateImpl>>(*x509Provider,
                                                    ipc::Connection::Uptr{ipcCertB.mMock},
                                                    0,
                                                    decodedCert);

    root->SetStatus(Certificate::Status::kValid);
    ipc.mTargetMem->ErrorCode = CryptoErrc::kUnknownIdentifier;

    ON_CALL(*(ipc.mMock), Send).WillByDefault(testing::Return(true));

    auto res = lX509ProviderImpl->VerifyCert(certificate, std::move(root));

    ASSERT_EQ(Certificate::Status::kUnknown, res);
}

TEST(TestX509ProviderImpl, VerifyCert_NoError)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::Invalid};
    std::unique_ptr<X509ProviderImpl> lX509ProviderImpl =
        std::make_unique<X509ProviderImpl>(std::make_unique<NiceMock<CertificateCreatorMock>>(),
                                           ipc::Connection::Uptr{ipc.mMock});
    ipc::ut::IpcHelper ipcCertA{ipc::CtxID::X509CertProvider};
    const auto dummyIssuerCertHandleId = 123;
    X509Provider* x509Provider = nullptr;
    CertificateImpl certificate(*x509Provider,
                                ipc::Connection::Uptr{ipcCertA.mMock},
                                dummyIssuerCertHandleId,
                                decodedCert);

    certificate.SetStatus(Certificate::Status::kValid);

    ipc::ut::IpcHelper ipcCertB{ipc::CtxID::X509CertProvider};
    const auto dummyRootCertHandleId = 456;
    CertificateImpl::Uptr root =
        std::make_unique<NiceMock<CertificateImpl>>(*x509Provider,
                                                    ipc::Connection::Uptr{ipcCertB.mMock},
                                                    dummyRootCertHandleId,
                                                    decodedCert);

    root->SetStatus(Certificate::Status::kValid);

    ON_CALL(*(ipc.mMock), Send).WillByDefault(testing::Return(true));

    auto res = lX509ProviderImpl->VerifyCert(certificate, std::move(root));

    ASSERT_EQ(Certificate::Status::kValid, res);

    ASSERT_EQ(dummyIssuerCertHandleId, ipc.mTargetMem->KeyHandleId);
    ASSERT_EQ(dummyRootCertHandleId, ipc.mTargetMem->RefKeyHandleId);
}

TEST(TestX509ProviderImpl, VerifyCert_GetTargetMemFails)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::Invalid};
    std::unique_ptr<X509ProviderImpl> lX509ProviderImpl =
        std::make_unique<X509ProviderImpl>(std::make_unique<NiceMock<CertificateCreatorMock>>(),
                                           ipc::Connection::Uptr{ipc.mMock});
    ipc::ut::IpcHelper ipcCertA{ipc::CtxID::X509CertProvider};
    const auto dummyIssuerCertHandleId = 123;
    X509Provider* x509Provider = nullptr;
    CertificateImpl certificate(*x509Provider,
                                ipc::Connection::Uptr{ipcCertA.mMock},
                                dummyIssuerCertHandleId,
                                decodedCert);

    certificate.SetStatus(Certificate::Status::kValid);

    ipc::ut::IpcHelper ipcCertB{ipc::CtxID::X509CertProvider};
    const auto dummyRootCertHandleId = 456;
    CertificateImpl::Uptr root =
        std::make_unique<NiceMock<CertificateImpl>>(*x509Provider,
                                                    ipc::Connection::Uptr{ipcCertB.mMock},
                                                    dummyRootCertHandleId,
                                                    decodedCert);

    root->SetStatus(Certificate::Status::kValid);

    ON_CALL(*(ipc.mMock), GetTargetMem).WillByDefault(testing::Return(nullptr));

    auto res = lX509ProviderImpl->VerifyCert(certificate, std::move(root));

    ASSERT_EQ(Certificate::Status::kUnknown, res);
}

TEST(TestX509ProviderImpl, VerifyCert_WrongRoot)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::Invalid};
    std::unique_ptr<X509ProviderImpl> lX509ProviderImpl =
        std::make_unique<X509ProviderImpl>(std::make_unique<NiceMock<CertificateCreatorMock>>(),
                                           ipc::Connection::Uptr{ipc.mMock});
    ipc::ut::IpcHelper ipcCertA{ipc::CtxID::X509CertProvider};
    const auto dummyIssuerCertHandleId = 123;
    X509Provider* x509Provider = nullptr;
    CertificateImpl certificate(*x509Provider,
                                ipc::Connection::Uptr{ipcCertA.mMock},
                                dummyIssuerCertHandleId,
                                decodedCert);

    certificate.SetStatus(Certificate::Status::kValid);
    ipc::ut::IpcHelper ipcCertB{ipc::CtxID::X509CertProvider};
    const auto dummyRootCertHandleId = 456;
    CertificateImpl::Uptr root =
        std::make_unique<NiceMock<CertificateImpl>>(*x509Provider,
                                                    ipc::Connection::Uptr{ipcCertB.mMock},
                                                    dummyRootCertHandleId,
                                                    decodedCert);

    root->SetStatus(Certificate::Status::kValid);
    ON_CALL(*(ipc.mMock), Send).WillByDefault(testing::Return(true));

    // invalidate root cert
    root.reset(nullptr);
    auto res = lX509ProviderImpl->VerifyCert(certificate, std::move(root));

    ASSERT_EQ(Certificate::Status::kUnknown, res);
}
TEST(TestX509ProviderImpl, VerifyCert_WrongCertParameter)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::Invalid};
    std::unique_ptr<X509ProviderImpl> lX509ProviderImpl =
        std::make_unique<X509ProviderImpl>(std::make_unique<NiceMock<CertificateCreatorMock>>(),
                                           ipc::Connection::Uptr{ipc.mMock});
    X509Provider* x509Provider = nullptr;
    Certificate* certificate = nullptr;

    ipc::ut::IpcHelper ipcCertB{ipc::CtxID::X509CertProvider};
    const auto dummyRootCertHandleId = 456;
    CertificateImpl::Uptr root =
        std::make_unique<NiceMock<CertificateImpl>>(*x509Provider,
                                                    ipc::Connection::Uptr{ipcCertB.mMock},
                                                    dummyRootCertHandleId,
                                                    decodedCert);

    root->SetStatus(Certificate::Status::kValid);

    ON_CALL(*(ipc.mMock), Send).WillByDefault(testing::Return(true));

    auto res = lX509ProviderImpl->VerifyCert(*certificate, std::move(root));

    ASSERT_EQ(Certificate::Status::kUnknown, res);
}

// TODO : currently the status check at this stage  seems redundant as it is always kUnknown
TEST(TestX509ProviderImpl, DISABLED_VerifyCert_RootInvalid)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::Invalid};
    std::unique_ptr<X509ProviderImpl> lX509ProviderImpl =
        std::make_unique<X509ProviderImpl>(std::make_unique<NiceMock<CertificateCreatorMock>>(),
                                           ipc::Connection::Uptr{ipc.mMock});
    ipc::ut::IpcHelper ipcCertA{ipc::CtxID::X509CertProvider};
    X509Provider* x509Provider = nullptr;
    CertificateImpl certificate(*x509Provider,
                                ipc::Connection::Uptr{ipcCertA.mMock},
                                0,
                                decodedCert);
    certificate.SetStatus(Certificate::Status::kValid);

    ipc::ut::IpcHelper ipcCertB{ipc::CtxID::X509CertProvider};
    CertificateImpl::Uptr root =
        std::make_unique<NiceMock<CertificateImpl>>(*x509Provider,
                                                    ipc::Connection::Uptr{ipcCertB.mMock},
                                                    0,
                                                    decodedCert);

    root->SetStatus(Certificate::Status::kInvalid);

    ON_CALL(*(ipc.mMock), Send).WillByDefault(testing::Return(true));

    auto res = lX509ProviderImpl->VerifyCert(certificate, std::move(root));

    ASSERT_EQ(Certificate::Status::kUnknown, res);
}

TEST(TestX509ProviderImpl, VerifyCertChain_GetTargetMemFails)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::Invalid};
    std::unique_ptr<X509ProviderImpl> lX509ProviderImpl =
        std::make_unique<X509ProviderImpl>(std::make_unique<NiceMock<CertificateCreatorMock>>(),
                                           ipc::Connection::Uptr{ipc.mMock});
    ipc::ut::IpcHelper ipcCertA{ipc::CtxID::X509CertProvider};
    X509Provider* x509Provider = nullptr;
    CertificateImpl certificate(*x509Provider,
                                ipc::Connection::Uptr{ipcCertA.mMock},
                                0,
                                decodedCert);
    certificate.SetStatus(Certificate::Status::kValid);

    ipc::ut::IpcHelper ipcCertB{ipc::CtxID::X509CertProvider};
    ipc::ut::IpcHelper ipcCertC{ipc::CtxID::X509CertProvider};
    ipc::ut::IpcHelper ipcCertD{ipc::CtxID::X509CertProvider};
    CertificateImpl::Uptr root =
        std::make_unique<NiceMock<CertificateImpl>>(*x509Provider,
                                                    ipc::Connection::Uptr{ipcCertB.mMock},
                                                    0,
                                                    decodedCert);
    CertificateImpl::Uptr cert1 =
        std::make_unique<NiceMock<CertificateImpl>>(*x509Provider,
                                                    ipc::Connection::Uptr{ipcCertC.mMock},
                                                    0,
                                                    decodedCert);
    CertificateImpl::Uptr cert2 =
        std::make_unique<NiceMock<CertificateImpl>>(*x509Provider,
                                                    ipc::Connection::Uptr{ipcCertD.mMock},
                                                    0,
                                                    decodedCert);

    root->SetStatus(Certificate::Status::kValid);

    ON_CALL(*(ipc.mMock), GetTargetMem).WillByDefault(testing::Return(nullptr));

    std::vector<Certificate::Uptr> array;

    array.push_back(std::move(cert2));
    array.push_back(std::move(cert1));

    auto res = lX509ProviderImpl->VerifyCertChain(array, std::move(root));

    ASSERT_EQ(Certificate::Status::kUnknown, res);
}

TEST(TestX509ProviderImpl, VerifyCertChain_SendError)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::Invalid};
    std::unique_ptr<X509ProviderImpl> lX509ProviderImpl =
        std::make_unique<X509ProviderImpl>(std::make_unique<NiceMock<CertificateCreatorMock>>(),
                                           ipc::Connection::Uptr{ipc.mMock});
    ipc::ut::IpcHelper ipcCertA{ipc::CtxID::X509CertProvider};
    X509Provider* x509Provider = nullptr;
    CertificateImpl certificate(*x509Provider,
                                ipc::Connection::Uptr{ipcCertA.mMock},
                                0,
                                decodedCert);
    certificate.SetStatus(Certificate::Status::kValid);

    ipc::ut::IpcHelper ipcCertB{ipc::CtxID::X509CertProvider};
    ipc::ut::IpcHelper ipcCertC{ipc::CtxID::X509CertProvider};
    ipc::ut::IpcHelper ipcCertD{ipc::CtxID::X509CertProvider};
    CertificateImpl::Uptr root =
        std::make_unique<NiceMock<CertificateImpl>>(*x509Provider,
                                                    ipc::Connection::Uptr{ipcCertB.mMock},
                                                    0,
                                                    decodedCert);
    CertificateImpl::Uptr cert1 =
        std::make_unique<NiceMock<CertificateImpl>>(*x509Provider,
                                                    ipc::Connection::Uptr{ipcCertC.mMock},
                                                    0,
                                                    decodedCert);
    CertificateImpl::Uptr cert2 =
        std::make_unique<NiceMock<CertificateImpl>>(*x509Provider,
                                                    ipc::Connection::Uptr{ipcCertD.mMock},
                                                    0,
                                                    decodedCert);

    root->SetStatus(Certificate::Status::kValid);

    ON_CALL(*(ipc.mMock), Send).WillByDefault(testing::Return(false));
    std::vector<Certificate::Uptr> array;

    array.push_back(std::move(cert2));
    array.push_back(std::move(cert1));

    auto res = lX509ProviderImpl->VerifyCertChain(array, std::move(root));

    ASSERT_EQ(Certificate::Status::kUnknown, res);
}

TEST(TestX509ProviderImpl, VerifyCertChain_ErrorCode)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::Invalid};
    std::unique_ptr<X509ProviderImpl> lX509ProviderImpl =
        std::make_unique<X509ProviderImpl>(std::make_unique<NiceMock<CertificateCreatorMock>>(),
                                           ipc::Connection::Uptr{ipc.mMock});
    ipc::ut::IpcHelper ipcCertA{ipc::CtxID::X509CertProvider};
    X509Provider* x509Provider = nullptr;
    CertificateImpl certificate(*x509Provider,
                                ipc::Connection::Uptr{ipcCertA.mMock},
                                0,
                                decodedCert);
    certificate.SetStatus(Certificate::Status::kValid);

    ipc::ut::IpcHelper ipcCertB{ipc::CtxID::X509CertProvider};
    CertificateImpl::Uptr root =
        std::make_unique<NiceMock<CertificateImpl>>(*x509Provider,
                                                    ipc::Connection::Uptr{ipcCertB.mMock},
                                                    0,
                                                    decodedCert);

    ipc::ut::IpcHelper ipcCertC{ipc::CtxID::X509CertProvider};
    CertificateImpl::Uptr cert1 =
        std::make_unique<NiceMock<CertificateImpl>>(*x509Provider,
                                                    ipc::Connection::Uptr{ipcCertC.mMock},
                                                    0,
                                                    decodedCert);

    ipc::ut::IpcHelper ipcCertD{ipc::CtxID::X509CertProvider};
    CertificateImpl::Uptr cert2 =
        std::make_unique<NiceMock<CertificateImpl>>(*x509Provider,
                                                    ipc::Connection::Uptr{ipcCertD.mMock},
                                                    0,
                                                    decodedCert);

    root->SetStatus(Certificate::Status::kValid);

    ON_CALL(*(ipc.mMock), Send).WillByDefault(testing::Return(true));
    ipc.mTargetMem->ErrorCode = CryptoErrc::kUnknownIdentifier;

    std::vector<Certificate::Uptr> array;

    array.push_back(std::move(cert2));
    array.push_back(std::move(cert1));

    auto res = lX509ProviderImpl->VerifyCertChain(array, std::move(root));

    ASSERT_EQ(Certificate::Status::kUnknown, res);
}

TEST(TestX509ProviderImpl, VerifyCertChain)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::Invalid};
    std::unique_ptr<X509ProviderImpl> lX509ProviderImpl =
        std::make_unique<X509ProviderImpl>(std::make_unique<NiceMock<CertificateCreatorMock>>(),
                                           ipc::Connection::Uptr{ipc.mMock});

    const auto dummyRootCertHandleId = 123;
    X509Provider* x509Provider = nullptr;
    ipc::ut::IpcHelper ipcCertRoot{ipc::CtxID::X509CertProvider};
    CertificateImpl::Uptr rootCert =
        std::make_unique<NiceMock<CertificateImpl>>(*x509Provider,
                                                    ipc::Connection::Uptr{ipcCertRoot.mMock},
                                                    dummyRootCertHandleId,
                                                    decodedCert);
    rootCert->SetStatus(Certificate::Status::kValid);

    const auto dummyIntermediateCertHandleId = 456;
    ipc::ut::IpcHelper ipcCertInter{ipc::CtxID::X509CertProvider};
    CertificateImpl::Uptr intermediateCert =
        std::make_unique<NiceMock<CertificateImpl>>(*x509Provider,
                                                    ipc::Connection::Uptr{ipcCertInter.mMock},
                                                    dummyIntermediateCertHandleId,
                                                    decodedCert);

    const auto dummyLeafCertHandleId = 789;
    ipc::ut::IpcHelper ipcCertLeaf{ipc::CtxID::X509CertProvider};
    CertificateImpl::Uptr leafCert =
        std::make_unique<NiceMock<CertificateImpl>>(*x509Provider,
                                                    ipc::Connection::Uptr{ipcCertLeaf.mMock},
                                                    dummyLeafCertHandleId,
                                                    decodedCert);

    Expectation verifyInterAgainstRoot =
        EXPECT_CALL(*ipc.mMock, Send)
            .WillOnce(DoAll(
                [&]() {
                    EXPECT_EQ(dummyIntermediateCertHandleId, ipc.mTargetMem->KeyHandleId);
                    EXPECT_EQ(dummyRootCertHandleId, ipc.mTargetMem->RefKeyHandleId);
                    ipc.mTargetMem->ErrorCode = CryptoErrc::kNoError;
                    ipc.mTargetMem->certAttr.certStatus =
                        static_cast<std::uint8_t>(Certificate::Status::kValid);
                },
                Return(true)));
    EXPECT_CALL(*ipc.mMock, Send)
        .After(verifyInterAgainstRoot)
        .WillOnce(DoAll(
            [&]() {
                EXPECT_EQ(dummyLeafCertHandleId, ipc.mTargetMem->KeyHandleId);
                EXPECT_EQ(dummyIntermediateCertHandleId, ipc.mTargetMem->RefKeyHandleId);
                ipc.mTargetMem->ErrorCode = CryptoErrc::kNoError;
                ipc.mTargetMem->certAttr.certStatus =
                    static_cast<std::uint8_t>(Certificate::Status::kValid);
            },
            Return(true)));

    std::vector<Certificate::Uptr> array;

    array.push_back(std::move(intermediateCert));
    array.push_back(std::move(leafCert));

    auto res = lX509ProviderImpl->VerifyCertChain(array, std::move(rootCert));

    ASSERT_EQ(Certificate::Status::kValid, res);
}

TEST(TestX509ProviderImpl, VerifyCertChain_KInvalid)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::Invalid};
    std::unique_ptr<X509ProviderImpl> lX509ProviderImpl =
        std::make_unique<X509ProviderImpl>(std::make_unique<NiceMock<CertificateCreatorMock>>(),
                                           ipc::Connection::Uptr{ipc.mMock});
    ipc::ut::IpcHelper ipcCertA{ipc::CtxID::X509CertProvider};
    X509Provider* x509Provider = nullptr;
    CertificateImpl certificate(*x509Provider,
                                ipc::Connection::Uptr{ipcCertA.mMock},
                                0,
                                decodedCert);
    certificate.SetStatus(Certificate::Status::kValid);

    ipc::ut::IpcHelper ipcCertB{ipc::CtxID::X509CertProvider};
    CertificateImpl::Uptr root =
        std::make_unique<NiceMock<CertificateImpl>>(*x509Provider,
                                                    ipc::Connection::Uptr{ipcCertB.mMock},
                                                    0,
                                                    decodedCert);

    ipc::ut::IpcHelper ipcCertC{ipc::CtxID::X509CertProvider};
    CertificateImpl::Uptr cert1 =
        std::make_unique<NiceMock<CertificateImpl>>(*x509Provider,
                                                    ipc::Connection::Uptr{ipcCertC.mMock},
                                                    0,
                                                    decodedCert);

    ipc::ut::IpcHelper ipcCertD{ipc::CtxID::X509CertProvider};
    CertificateImpl::Uptr cert2 =
        std::make_unique<NiceMock<CertificateImpl>>(*x509Provider,
                                                    ipc::Connection::Uptr{ipcCertD.mMock},
                                                    0,
                                                    decodedCert);

    root->SetStatus(Certificate::Status::kValid);

    ON_CALL(*(ipc.mMock), Send).WillByDefault(testing::Return(true));
    ipc.mTargetMem->ErrorCode = CryptoErrc::kNoError;

    ipc.mTargetMem->certAttr.certStatus = static_cast<std::uint8_t>(Certificate::Status::kInvalid);
    std::vector<Certificate::Uptr> array;

    array.push_back(std::move(cert2));
    array.push_back(std::move(cert1));

    auto res = lX509ProviderImpl->VerifyCertChain(array, std::move(root));

    ASSERT_EQ(Certificate::Status::kInvalid, res);
}

TEST(TestX509ProviderImpl, CleanupVolatileStorage)
{
    ipc::ut::IpcHelper ipcHelperProvider{ipc::CtxID::X509Provider};
    ipcHelperProvider.Send_ExpectOnceWithReqId(true,
                                               ipc::ReqID::X509ProviderCleanupVolatileStorage);
    X509ProviderImpl x509ProviderImpl(std::make_unique<CertificateCreatorMock>(),
                                      ipc::Connection::Uptr{ipcHelperProvider.mMock});

    x509ProviderImpl.CleanupVolatileStorage();
}

TEST(TestX509ProviderImpl, CleanupVolatileStorage_GetTargetMemFails)
{
    ipc::ut::IpcHelper ipcHelperProvider{ipc::CtxID::X509Provider};

    X509ProviderImpl x509ProviderImpl(std::make_unique<CertificateCreatorMock>(),
                                      ipc::Connection::Uptr{ipcHelperProvider.mMock});

    ON_CALL(*(ipcHelperProvider.mMock), GetTargetMem).WillByDefault(testing::Return(nullptr));

    x509ProviderImpl.CleanupVolatileStorage();
}

TEST(TestX509ProviderImpl, CleanupVolatileStorage_ErrorCodeFromDaemon)
{
    ipc::ut::IpcHelper ipcHelperProvider{ipc::CtxID::X509Provider};
    ipcHelperProvider.mTargetMem->ErrorCode = CryptoErrc::kRuntimeFault;
    ipcHelperProvider.Send_ExpectOnceWithReqId(true,
                                               ipc::ReqID::X509ProviderCleanupVolatileStorage);
    X509ProviderImpl x509ProviderImpl(std::make_unique<CertificateCreatorMock>(),
                                      ipc::Connection::Uptr{ipcHelperProvider.mMock});

    x509ProviderImpl.CleanupVolatileStorage();
}

TEST(TestX509ProviderImpl, CleanupVolatileStorage_SendFailed)
{
    ipc::ut::IpcHelper ipcHelperProvider{ipc::CtxID::X509Provider};
    ipcHelperProvider.Send_ExpectOnceWithReqId(false,
                                               ipc::ReqID::X509ProviderCleanupVolatileStorage);
    X509ProviderImpl x509ProviderImpl(std::make_unique<CertificateCreatorMock>(),
                                      ipc::Connection::Uptr{ipcHelperProvider.mMock});

    x509ProviderImpl.CleanupVolatileStorage();
}

TEST(TestX509ProviderImpl, Remove)
{
    ipc::ut::IpcHelper ipcHelperProvider{ipc::CtxID::X509Provider};
    ipcHelperProvider.mTargetMem->flag_1 = true;
    ipcHelperProvider.Send_ExpectOnceWithReqId(true, ipc::ReqID::X509ProviderRemove);
    X509ProviderImpl x509ProviderImpl(std::make_unique<CertificateCreatorMock>(),
                                      ipc::Connection::Uptr{ipcHelperProvider.mMock});

    const auto dummyCertHandleId = 123;
    ipc::ut::IpcHelper ipcHelperCert{ipc::CtxID::X509CertProvider};
    X509Provider* x509Provider = nullptr;
    auto certImpl = std::make_unique<CertificateImpl>(*x509Provider,
                                                      ipc::Connection::Uptr{ipcHelperCert.mMock},
                                                      dummyCertHandleId,
                                                      decodedCert);

    auto res = x509ProviderImpl.Remove(std::move(certImpl));

    ASSERT_EQ(dummyCertHandleId, ipcHelperProvider.mTargetMem->KeyHandleId);
    ASSERT_TRUE(res);
}

TEST(TestX509ProviderImpl, Remove_GetTargetMemFails)
{
    ipc::ut::IpcHelper ipcHelperProvider{ipc::CtxID::X509Provider};
    ipcHelperProvider.mTargetMem->flag_1 = true;
    X509ProviderImpl x509ProviderImpl(std::make_unique<CertificateCreatorMock>(),
                                      ipc::Connection::Uptr{ipcHelperProvider.mMock});

    const auto dummyCertHandleId = 123;
    ipc::ut::IpcHelper ipcHelperCert{ipc::CtxID::X509CertProvider};
    X509Provider* x509Provider = nullptr;
    auto certImpl = std::make_unique<CertificateImpl>(*x509Provider,
                                                      ipc::Connection::Uptr{ipcHelperCert.mMock},
                                                      dummyCertHandleId,
                                                      decodedCert);

    EXPECT_CALL(*(ipcHelperProvider.mMock), GetTargetMem).WillOnce(testing::Return(nullptr));

    auto res = x509ProviderImpl.Remove(std::move(certImpl));

    ASSERT_FALSE(res);
}

TEST(TestX509ProviderImpl, Remove_ErrorCodeFromDaemon)
{
    ipc::ut::IpcHelper ipcHelperProvider{ipc::CtxID::X509Provider};
    ipcHelperProvider.mTargetMem->ErrorCode = CryptoErrc::kRuntimeFault;
    ipcHelperProvider.Send_ExpectOnceWithReqId(true, ipc::ReqID::X509ProviderRemove);
    X509ProviderImpl x509ProviderImpl(std::make_unique<CertificateCreatorMock>(),
                                      ipc::Connection::Uptr{ipcHelperProvider.mMock});

    const auto dummyCertHandleId = 123;
    ipc::ut::IpcHelper ipcHelperCert{ipc::CtxID::X509CertProvider};
    X509Provider* x509Provider = nullptr;
    auto certImpl = std::make_unique<CertificateImpl>(*x509Provider,
                                                      ipc::Connection::Uptr{ipcHelperCert.mMock},
                                                      dummyCertHandleId,
                                                      decodedCert);

    auto res = x509ProviderImpl.Remove(std::move(certImpl));

    ASSERT_FALSE(res);
}

TEST(TestX509ProviderImpl, Remove_SendFailed)
{
    ipc::ut::IpcHelper ipcHelperProvider{ipc::CtxID::X509Provider};
    ipcHelperProvider.Send_ExpectOnceWithReqId(false, ipc::ReqID::X509ProviderRemove);
    X509ProviderImpl x509ProviderImpl(std::make_unique<CertificateCreatorMock>(),
                                      ipc::Connection::Uptr{ipcHelperProvider.mMock});

    const auto dummyCertHandleId = 123;
    ipc::ut::IpcHelper ipcHelperCert{ipc::CtxID::X509CertProvider};
    X509Provider* x509Provider = nullptr;
    auto certImpl = std::make_unique<CertificateImpl>(*x509Provider,
                                                      ipc::Connection::Uptr{ipcHelperCert.mMock},
                                                      dummyCertHandleId,
                                                      decodedCert);

    auto res = x509ProviderImpl.Remove(std::move(certImpl));

    ASSERT_FALSE(res);
}

TEST(TestX509ProviderImpl, Import)
{
    ipc::ut::IpcHelper ipcHelperProvider{ipc::CtxID::X509Provider};
    ipcHelperProvider.Send_ExpectOnceWithReqId(true, ipc::ReqID::X509ProviderImport);
    X509ProviderImpl x509ProviderImpl(std::make_unique<CertificateCreatorMock>(),
                                      ipc::Connection::Uptr{ipcHelperProvider.mMock});

    const auto dummyCertHandleId = 123;
    ipc::ut::IpcHelper ipcHelperCert{ipc::CtxID::X509CertProvider};
    X509Provider* x509Provider = nullptr;
    CertificateImpl certImpl(*x509Provider,
                             ipc::Connection::Uptr{ipcHelperCert.mMock},
                             dummyCertHandleId,
                             decodedCert);

    ara::core::InstanceSpecifier targetISpec("importTarget");
    auto result = x509ProviderImpl.Import(certImpl, targetISpec);

    ASSERT_TRUE(result.HasValue());
    ASSERT_EQ(dummyCertHandleId, ipcHelperProvider.mTargetMem->KeyHandleId);
    ASSERT_EQ(targetISpec.ToString().size(), ipcHelperProvider.mTargetMem->buffType.inOutSz_2);
    ASSERT_EQ(targetISpec,
              ara::core::String(ipcHelperProvider.mTargetMem->buffType.inOut_2.data(),
                                ipcHelperProvider.mTargetMem->buffType.inOut_2.data() +
                                    ipcHelperProvider.mTargetMem->buffType.inOutSz_2));
}

TEST(TestX509ProviderImpl, Import_GetTargetMemFails)
{
    ipc::ut::IpcHelper ipcHelperProvider{ipc::CtxID::X509Provider};
    X509ProviderImpl x509ProviderImpl(std::make_unique<CertificateCreatorMock>(),
                                      ipc::Connection::Uptr{ipcHelperProvider.mMock});

    const auto dummyCertHandleId = 123;
    ipc::ut::IpcHelper ipcHelperCert{ipc::CtxID::X509CertProvider};
    X509Provider* x509Provider = nullptr;
    CertificateImpl certImpl(*x509Provider,
                             ipc::Connection::Uptr{ipcHelperCert.mMock},
                             dummyCertHandleId,
                             decodedCert);

    ara::core::InstanceSpecifier targetISpec("importTarget");

    EXPECT_CALL(*(ipcHelperProvider.mMock), GetTargetMem).WillOnce(testing::Return(nullptr));

    auto result = x509ProviderImpl.Import(certImpl, targetISpec);

    ASSERT_FALSE(result.HasValue());
    ASSERT_TRUE(result.CheckError(CryptoErrorDomain::Errc::kRuntimeFault));
}

TEST(TestX509ProviderImpl, ImportWrongParameter)
{
    ipc::ut::IpcHelper ipcHelperProvider{ipc::CtxID::X509Provider};
    X509ProviderImpl x509ProviderImpl(std::make_unique<CertificateCreatorMock>(),
                                      ipc::Connection::Uptr{ipcHelperProvider.mMock});

    Certificate* certImpl = nullptr;

    ara::core::InstanceSpecifier targetISpec("importTarget");
    auto result = x509ProviderImpl.Import(*certImpl, targetISpec);

    ASSERT_FALSE(result.HasValue());
}

TEST(TestX509ProviderImpl, Import_NoInstanceSpecifier)
{
    ipc::ut::IpcHelper ipcHelperProvider{ipc::CtxID::X509Provider};
    ipcHelperProvider.Send_ExpectOnceWithReqId(true, ipc::ReqID::X509ProviderImportVolatile);
    X509ProviderImpl x509ProviderImpl(std::make_unique<CertificateCreatorMock>(),
                                      ipc::Connection::Uptr{ipcHelperProvider.mMock});

    const auto dummyCertHandleId = 123;
    ipc::ut::IpcHelper ipcHelperCert{ipc::CtxID::X509CertProvider};
    X509Provider* x509Provider = nullptr;
    CertificateImpl certImpl(*x509Provider,
                             ipc::Connection::Uptr{ipcHelperCert.mMock},
                             dummyCertHandleId,
                             decodedCert);

    auto result = x509ProviderImpl.Import(certImpl, {});

    ASSERT_TRUE(result.HasValue());
    ASSERT_EQ(dummyCertHandleId, ipcHelperProvider.mTargetMem->KeyHandleId);
}

TEST(TestX509ProviderImpl, Import_ErrorCodeFromDaemon)
{
    ipc::ut::IpcHelper ipcHelperProvider{ipc::CtxID::X509Provider};
    ipcHelperProvider.mTargetMem->ErrorCode = CryptoErrc::kRuntimeFault;
    ipcHelperProvider.Send_ExpectOnceWithReqId(true, ipc::ReqID::X509ProviderImportVolatile);
    X509ProviderImpl x509ProviderImpl(std::make_unique<CertificateCreatorMock>(),
                                      ipc::Connection::Uptr{ipcHelperProvider.mMock});

    const auto dummyCertHandleId = 123;
    ipc::ut::IpcHelper ipcHelperCert{ipc::CtxID::X509CertProvider};
    X509Provider* x509Provider = nullptr;
    CertificateImpl certImpl(*x509Provider,
                             ipc::Connection::Uptr{ipcHelperCert.mMock},
                             dummyCertHandleId,
                             decodedCert);

    auto result = x509ProviderImpl.Import(certImpl, {});

    ASSERT_FALSE(result.HasValue());
}

TEST(TestX509ProviderImpl, Import_SendFailed)
{
    ipc::ut::IpcHelper ipcHelperProvider{ipc::CtxID::X509Provider};
    ipcHelperProvider.Send_ExpectOnceWithReqId(false, ipc::ReqID::X509ProviderImportVolatile);
    X509ProviderImpl x509ProviderImpl(std::make_unique<CertificateCreatorMock>(),
                                      ipc::Connection::Uptr{ipcHelperProvider.mMock});

    const auto dummyCertHandleId = 123;
    ipc::ut::IpcHelper ipcHelperCert{ipc::CtxID::X509CertProvider};
    X509Provider* x509Provider = nullptr;
    CertificateImpl certImpl(*x509Provider,
                             ipc::Connection::Uptr{ipcHelperCert.mMock},
                             dummyCertHandleId,
                             decodedCert);

    auto result = x509ProviderImpl.Import(certImpl, {});

    ASSERT_FALSE(result.HasValue());
    ASSERT_TRUE(result.CheckError(CryptoErrorDomain::Errc::kRuntimeFault));
}

TEST(TestX509ProviderImpl, LoadCertificate)
{
    ipc::ut::IpcHelper ipcHelperCert{ipc::CtxID::X509CertProvider};
    X509Provider* x509Provider = nullptr;

    auto certImplPtr = core::Result<Certificate::Uptr>::FromValue(
        std::make_unique<CertificateImpl>(*x509Provider,
                                          ipc::Connection::Uptr{ipcHelperCert.mMock},
                                          0,
                                          decodedCert));

    auto rawPtrToManagedCert = certImplPtr.Value().get();

    auto certCreatorMock = std::make_unique<CertificateCreatorMock>();
    const auto dummyCertHandleId = 123;
    EXPECT_CALL(
        *certCreatorMock,
        CreateCertificate(_, dummyCertHandleId, MatchCertificateAttributesStruct(decodedCert)))
        .WillOnce(Return(ByMove(std::move(certImplPtr))));

    ipc::ut::IpcHelper ipcHelperProvider{ipc::CtxID::X509Provider};
    ipcHelperProvider.mTargetMem->KeyHandleId = dummyCertHandleId;
    ipcHelperProvider.mTargetMem->certAttr = decodedCert;
    ipcHelperProvider.Send_ExpectOnceWithReqId(true, ipc::ReqID::X509ProviderLoadCertificate);

    X509ProviderImpl x509ProviderImpl(std::move(certCreatorMock),
                                      ipc::Connection::Uptr{ipcHelperProvider.mMock});

    ara::core::InstanceSpecifier targetISpec("importTarget");
    auto result = x509ProviderImpl.LoadCertificate(targetISpec);

    ASSERT_TRUE(result.HasValue());
    ASSERT_EQ(targetISpec.ToString().size(), ipcHelperProvider.mTargetMem->buffType.inOutSz_1);
    ASSERT_EQ(targetISpec,
              ara::core::String(ipcHelperProvider.mTargetMem->buffType.inOut_1.data(),
                                ipcHelperProvider.mTargetMem->buffType.inOut_1.data() +
                                    ipcHelperProvider.mTargetMem->buffType.inOutSz_1));

    ASSERT_EQ(rawPtrToManagedCert, result.Value().get());
}

TEST(TestX509ProviderImpl, LoadCertificate_GetTargetMemFails)
{
    ipc::ut::IpcHelper ipcHelperCert{ipc::CtxID::X509CertProvider};
    X509Provider* x509Provider = nullptr;

    auto certImplPtr = core::Result<Certificate::Uptr>::FromValue(
        std::make_unique<CertificateImpl>(*x509Provider,
                                          ipc::Connection::Uptr{ipcHelperCert.mMock},
                                          0,
                                          decodedCert));

    auto certCreatorMock = std::make_unique<CertificateCreatorMock>();

    ipc::ut::IpcHelper ipcHelperProvider{ipc::CtxID::X509Provider};

    X509ProviderImpl x509ProviderImpl(std::move(certCreatorMock),
                                      ipc::Connection::Uptr{ipcHelperProvider.mMock});

    ara::core::InstanceSpecifier targetISpec("importTarget");

    EXPECT_CALL(*(ipcHelperProvider.mMock), GetTargetMem).WillOnce(testing::Return(nullptr));

    auto result = x509ProviderImpl.LoadCertificate(targetISpec);

    ASSERT_FALSE(result.HasValue());
    ASSERT_TRUE(result.CheckError(CryptoErrorDomain::Errc::kRuntimeFault));
}

TEST(TestX509ProviderImpl, LoadCertificate_CreateCertificateFailed)
{
    auto certCreatorMock = std::make_unique<CertificateCreatorMock>();
    const auto dummyCertHandleId = 123;
    auto certImpl = core::Result<Certificate::Uptr>::FromError(CryptoErrc::kRuntimeFault);

    EXPECT_CALL(*certCreatorMock, CreateCertificate(_, dummyCertHandleId, _))
        .WillOnce(Return(ByMove(std::move(certImpl))));

    ipc::ut::IpcHelper ipcHelperProvider{ipc::CtxID::X509Provider};
    ipcHelperProvider.mTargetMem->KeyHandleId = dummyCertHandleId;
    ipcHelperProvider.Send_ExpectOnceWithReqId(true, ipc::ReqID::X509ProviderLoadCertificate);

    X509ProviderImpl x509ProviderImpl(std::move(certCreatorMock),
                                      ipc::Connection::Uptr{ipcHelperProvider.mMock});

    ara::core::InstanceSpecifier targetISpec("importTarget");
    auto result = x509ProviderImpl.LoadCertificate(targetISpec);

    ASSERT_FALSE(result.HasValue());
}

TEST(TestX509ProviderImpl, LoadCertificate_ErrorCodeFromDaemon)
{
    auto certCreatorMock = std::make_unique<CertificateCreatorMock>();

    ipc::ut::IpcHelper ipcHelperProvider{ipc::CtxID::X509Provider};
    ipcHelperProvider.mTargetMem->ErrorCode = CryptoErrc::kRuntimeFault;
    ipcHelperProvider.Send_ExpectOnceWithReqId(true, ipc::ReqID::X509ProviderLoadCertificate);

    X509ProviderImpl x509ProviderImpl(std::move(certCreatorMock),
                                      ipc::Connection::Uptr{ipcHelperProvider.mMock});

    ara::core::InstanceSpecifier targetISpec("importTarget");
    auto result = x509ProviderImpl.LoadCertificate(targetISpec);

    ASSERT_FALSE(result.HasValue());
}

TEST(TestX509ProviderImpl, LoadCertificate_SendFailed)
{
    auto certCreatorMock = std::make_unique<CertificateCreatorMock>();

    ipc::ut::IpcHelper ipcHelperProvider{ipc::CtxID::X509Provider};
    ipcHelperProvider.Send_ExpectOnceWithReqId(false, ipc::ReqID::X509ProviderLoadCertificate);

    X509ProviderImpl x509ProviderImpl(std::move(certCreatorMock),
                                      ipc::Connection::Uptr{ipcHelperProvider.mMock});

    ara::core::InstanceSpecifier targetISpec("importTarget");
    auto result = x509ProviderImpl.LoadCertificate(targetISpec);

    ASSERT_FALSE(result.HasValue());
}

TEST(TestX509ProviderImpl, FindCertBySn)
{
    ipc::ut::IpcHelper ipcHelperCert{ipc::CtxID::X509CertProvider};
    X509Provider* x509Provider = nullptr;

    auto certImplPtr = core::Result<Certificate::Uptr>::FromValue(
        std::make_unique<CertificateImpl>(*x509Provider,
                                          ipc::Connection::Uptr{ipcHelperCert.mMock},
                                          0,
                                          decodedCert));

    auto rawPtrToManagedCert = certImplPtr.Value().get();

    auto certCreatorMock = std::make_unique<CertificateCreatorMock>();
    const auto dummyCertHandleId = 123;
    EXPECT_CALL(
        *certCreatorMock,
        CreateCertificate(_, dummyCertHandleId, MatchCertificateAttributesStruct(decodedCert)))
        .WillOnce(Return(ByMove(std::move(certImplPtr))));

    ipc::ut::IpcHelper ipcHelperProvider{ipc::CtxID::X509Provider};
    ipcHelperProvider.mTargetMem->KeyHandleId = dummyCertHandleId;

    std::uint8_t serialBuffer[] = {0x01, 0x02, 0x03};
    ReadOnlyMemRegion serial(serialBuffer, sizeof(serialBuffer));
    const ara::core::String dnString("testDn");
    // The content of ipcHelperProvider.mTargetMem->certAttr will be modified twice and needs to be
    // checked twice.
    // 1. Before Send is called the parameters are copied into the buffer by the Unit under Test
    // 2. After Send was called, the Daemon will put new values into the buffer, which the Unit
    // under Test processes further
    // 1. Will be validated by a custom action of the Send call
    // 2. Will be validated separatly at the end of the test case
    EXPECT_CALL(*ipcHelperProvider.mMock,
                Send(MatcherCast<const void*>(
                         SafeMatcherCast<const ipc::ReqID*>(Pointee(ipc::ReqID::X509FindCertBySN))),
                     sizeof(ipc::IPCRequest)))
        .WillOnce(DoAll(
            [&]() {
                ASSERT_EQ(serial.size(), ipcHelperProvider.mTargetMem->certAttr.serialNumberSize);
                ASSERT_TRUE(0 ==
                            std::memcmp(serial.data(),
                                        ipcHelperProvider.mTargetMem->certAttr.serialNumber.data(),
                                        serial.size()));

                ASSERT_EQ(dnString.size(), ipcHelperProvider.mTargetMem->certAttr.issuerDnSize);
                ASSERT_EQ(
                    dnString,
                    ara::core::String(ipcHelperProvider.mTargetMem->certAttr.issuerDn.data(),
                                      ipcHelperProvider.mTargetMem->certAttr.issuerDn.data() +
                                          ipcHelperProvider.mTargetMem->certAttr.issuerDnSize));

                ipcHelperProvider.mTargetMem->certAttr = decodedCert;
            },
            Return(true)));

    X509ProviderImpl x509ProviderImpl(std::move(certCreatorMock),
                                      ipc::Connection::Uptr{ipcHelperProvider.mMock});

    X509DNImpl dn(*x509Provider);
    dn.SetDn(dnString.c_str());
    auto result = x509ProviderImpl.FindCertBySn(serial, dn);

    ASSERT_TRUE(result.HasValue());

    ASSERT_EQ(rawPtrToManagedCert, result.Value().get());
}

TEST(TestX509ProviderImpl, FindCertBySn_CreateCertificateFailed)
{
    X509Provider* x509Provider = nullptr;

    auto certImplPtr = core::Result<Certificate::Uptr>::FromError(CryptoErrc::kRuntimeFault);

    auto certCreatorMock = std::make_unique<CertificateCreatorMock>();
    const auto dummyCertHandleId = 123;
    EXPECT_CALL(*certCreatorMock, CreateCertificate(_, dummyCertHandleId, _))
        .WillOnce(Return(ByMove(std::move(certImplPtr))));

    ipc::ut::IpcHelper ipcHelperProvider{ipc::CtxID::X509Provider};
    ipcHelperProvider.mTargetMem->KeyHandleId = dummyCertHandleId;
    ipcHelperProvider.Send_ExpectOnceWithReqId(true, ipc::ReqID::X509FindCertBySN);

    X509ProviderImpl x509ProviderImpl(std::move(certCreatorMock),
                                      ipc::Connection::Uptr{ipcHelperProvider.mMock});

    std::uint8_t serialBuffer[] = {0x01, 0x02, 0x03};
    ReadOnlyMemRegion serial(serialBuffer, sizeof(serialBuffer));
    const ara::core::String dnString("testDn");
    X509DNImpl dn(*x509Provider);
    dn.SetDn(dnString.c_str());
    auto result = x509ProviderImpl.FindCertBySn(serial, dn);

    ASSERT_FALSE(result.HasValue());
}

TEST(TestX509ProviderImpl, FindCertBySn_ErrorCodeFromDaemon)
{
    ipc::ut::IpcHelper ipcHelperCert{ipc::CtxID::X509CertProvider};
    X509Provider* x509Provider = nullptr;
    auto certImplPtr = std::make_unique<CertificateImpl>(*x509Provider,
                                                         ipc::Connection::Uptr{ipcHelperCert.mMock},
                                                         0,
                                                         decodedCert);

    auto certCreatorMock = std::make_unique<CertificateCreatorMock>();

    ipc::ut::IpcHelper ipcHelperProvider{ipc::CtxID::X509Provider};
    ipcHelperProvider.mTargetMem->ErrorCode = CryptoErrc::kRuntimeFault;

    X509ProviderImpl x509ProviderImpl(std::move(certCreatorMock),
                                      ipc::Connection::Uptr{ipcHelperProvider.mMock});

    std::uint8_t serialBuffer[] = {0x01, 0x02, 0x03};
    ReadOnlyMemRegion serial(serialBuffer, sizeof(serialBuffer));
    const ara::core::String dnString("testDn");
    X509DNImpl dn(*x509Provider);
    dn.SetDn(dnString.c_str());
    auto result = x509ProviderImpl.FindCertBySn(serial, dn);

    ASSERT_FALSE(result.HasValue());
}

TEST(TestX509ProviderImpl, FindCertBySn_SendFailed)
{
    ipc::ut::IpcHelper ipcHelperCert{ipc::CtxID::X509CertProvider};
    X509Provider* x509Provider = nullptr;
    auto certImplPtr = std::make_unique<CertificateImpl>(*x509Provider,
                                                         ipc::Connection::Uptr{ipcHelperCert.mMock},
                                                         0,
                                                         decodedCert);

    auto certCreatorMock = std::make_unique<CertificateCreatorMock>();

    ipc::ut::IpcHelper ipcHelperProvider{ipc::CtxID::X509Provider};
    ipcHelperProvider.Send_ExpectOnceWithReqId(false, ipc::ReqID::X509FindCertBySN);

    X509ProviderImpl x509ProviderImpl(std::move(certCreatorMock),
                                      ipc::Connection::Uptr{ipcHelperProvider.mMock});

    std::uint8_t serialBuffer[] = {0x01, 0x02, 0x03};
    ReadOnlyMemRegion serial(serialBuffer, sizeof(serialBuffer));
    const ara::core::String dnString("testDn");
    X509DNImpl dn(*x509Provider);
    dn.SetDn(dnString.c_str());
    auto result = x509ProviderImpl.FindCertBySn(serial, dn);

    ASSERT_FALSE(result.HasValue());
}

TEST(TestX509ProviderImpl, FindCertBySn_GetTargetMemFails)
{
    ipc::ut::IpcHelper ipcHelperCert{ipc::CtxID::X509CertProvider};
    X509Provider* x509Provider = nullptr;
    auto certImplPtr = std::make_unique<CertificateImpl>(*x509Provider,
                                                         ipc::Connection::Uptr{ipcHelperCert.mMock},
                                                         0,
                                                         decodedCert);

    auto certCreatorMock = std::make_unique<CertificateCreatorMock>();

    ipc::ut::IpcHelper ipcHelperProvider{ipc::CtxID::X509Provider};

    X509ProviderImpl x509ProviderImpl(std::move(certCreatorMock),
                                      ipc::Connection::Uptr{ipcHelperProvider.mMock});

    std::uint8_t serialBuffer[] = {0x01, 0x02, 0x03};
    ReadOnlyMemRegion serial(serialBuffer, sizeof(serialBuffer));
    const ara::core::String dnString("testDn");
    X509DNImpl dn(*x509Provider);
    dn.SetDn(dnString.c_str());

    EXPECT_CALL(*(ipcHelperProvider.mMock), GetTargetMem).WillOnce(testing::Return(nullptr));

    auto result = x509ProviderImpl.FindCertBySn(serial, dn);

    ASSERT_FALSE(result.HasValue());
}

TEST(TestX509ProviderImpl, CreateEmptyDn)
{
    ipc::ut::IpcHelper ipcHelperProvider{ipc::CtxID::X509Provider};
    X509ProviderImpl x509ProviderImpl(nullptr, ipc::Connection::Uptr{ipcHelperProvider.mMock});

    auto dummyCapacity = 123;
    auto result = x509ProviderImpl.CreateEmptyDn(dummyCapacity);

    ASSERT_TRUE(result.HasValue());
    ASSERT_NE(nullptr, result.Value());
}

TEST(TestX509ProviderImpl, BuildDn)
{
    ipc::ut::IpcHelper ipcHelperProvider{ipc::CtxID::X509Provider};
    X509ProviderImpl x509ProviderImpl(nullptr, ipc::Connection::Uptr{ipcHelperProvider.mMock});

    ara::core::String dnStringToParse = "CN=abc";
    auto result = x509ProviderImpl.BuildDn(dnStringToParse);

    ASSERT_TRUE(result.HasValue());
    ASSERT_NE(nullptr, result.Value());

    auto resultAttribute = result.Value()->GetAttribute(X509DN::AttributeId::kCommonName);
    ASSERT_TRUE(resultAttribute.HasValue());
    ASSERT_EQ("abc", resultAttribute.Value());
}

TEST(TestX509ProviderImpl, DecodeDn)
{
    ipc::ut::IpcHelper ipcHelperProvider{ipc::CtxID::X509Provider};
    X509ProviderImpl x509ProviderImpl(nullptr, ipc::Connection::Uptr{ipcHelperProvider.mMock});

    std::uint8_t dnStringToParse[] = "CN=abc";
    auto result = x509ProviderImpl.DecodeDn(dnStringToParse, Serializable::kFormatDefault);

    ASSERT_TRUE(result.HasValue());
    ASSERT_NE(nullptr, result.Value());

    auto resultAttribute = result.Value()->GetAttribute(X509DN::AttributeId::kCommonName);
    ASSERT_TRUE(resultAttribute.HasValue());
    ASSERT_EQ("abc", resultAttribute.Value());
}

/* UTs for currently limited API */
TEST(TestX509ProviderImpl, VerifyCertChain_WithMyRootNullptr)
{
    X509ProviderImpl x509ProviderImpl(nullptr, nullptr);

    auto result = x509ProviderImpl.VerifyCertChain({}, nullptr);

    ASSERT_EQ(Certificate::Status::kUnknown, result);
}

/* UTs for unsupported APIs */
TEST(TestX509ProviderImpl, CountCertsInChain_Unsupported)
{
    X509ProviderImpl x509ProviderImpl(nullptr, nullptr);

    auto result = x509ProviderImpl.CountCertsInChain({}, Serializable::kFormatDefault);

    ASSERT_FALSE(result.HasValue());
    ASSERT_EQ(CryptoErrc::kUnsupported, result.Error());
}

TEST(TestX509ProviderImpl, ParseCertChain_Unsupported)
{
    X509ProviderImpl x509ProviderImpl(nullptr, nullptr);
    core::Vector<Certificate::Uptr> emptyCertVector;
    ReadOnlyMemRegion emptyRegion;

    auto result =
        x509ProviderImpl.ParseCertChain(emptyCertVector, emptyRegion, Serializable::kFormatDefault);

    ASSERT_FALSE(result.HasValue());
    ASSERT_EQ(CryptoErrc::kUnsupported, result.Error());
}

TEST(TestX509ProviderImpl, ParseCertChain_VectorOfMemRegions_Unsupported)
{
    X509ProviderImpl x509ProviderImpl(nullptr, nullptr);
    core::Vector<Certificate::Uptr> emptyCertVector;
    core::Vector<ReadOnlyMemRegion> emptyRegionVector;

    auto result = x509ProviderImpl.ParseCertChain(emptyCertVector,
                                                  emptyRegionVector,
                                                  Serializable::kFormatDefault);

    ASSERT_FALSE(result.HasValue());
    ASSERT_EQ(CryptoErrc::kUnsupported, result.Error());
}

TEST(TestX509ProviderImpl, ImportCrl_Unsupported)
{
    X509ProviderImpl x509ProviderImpl(nullptr, nullptr);

    auto result = x509ProviderImpl.ImportCrl({});

    ASSERT_FALSE(result.HasValue());
    ASSERT_EQ(CryptoErrc::kUnsupported, result.Error());
}

TEST(TestX509ProviderImpl, SetAsRootOfTrust_Unsupported)
{
    X509ProviderImpl x509ProviderImpl(nullptr, nullptr);
    X509Provider* x509Provider = nullptr;
    CertificateImpl emtpyCert(*x509Provider, nullptr, 0, decodedCert);

    auto result = x509ProviderImpl.SetAsRootOfTrust(emtpyCert);

    ASSERT_FALSE(result.HasValue());
    ASSERT_EQ(CryptoErrc::kUnsupported, result.Error());
}

TEST(TestX509ProviderImpl, CreateOcspRequest_Unsupported)
{
    X509ProviderImpl x509ProviderImpl(nullptr, nullptr);
    X509Provider* x509Provider = nullptr;
    CertificateImpl emtpyCert(*x509Provider, nullptr, 0, decodedCert);

    auto result = x509ProviderImpl.CreateOcspRequest(emtpyCert, {});

    ASSERT_FALSE(result.HasValue());
    ASSERT_EQ(CryptoErrc::kUnsupported, result.Error());
}

TEST(TestX509ProviderImpl, CreateOcspRequest_CertVector_Unsupported)
{
    X509ProviderImpl x509ProviderImpl(nullptr, nullptr);
    core::Vector<const Certificate*> emptyCertVector;

    auto result = x509ProviderImpl.CreateOcspRequest(emptyCertVector, {});

    ASSERT_FALSE(result.HasValue());
    ASSERT_EQ(CryptoErrc::kUnsupported, result.Error());
}

TEST(TestX509ProviderImpl, ParseOcspResponse_Unsupported)
{
    X509ProviderImpl x509ProviderImpl(nullptr, nullptr);

    auto result = x509ProviderImpl.ParseOcspResponse({});

    // Expecting Nullptr, since this method does not return an ara::core::Result
    ASSERT_EQ(nullptr, result);
}

TEST(TestX509ProviderImpl, FindCertByDn_Unsupported)
{
    X509ProviderImpl x509ProviderImpl(nullptr, nullptr);
    X509Provider* x509Provider = nullptr;
    X509DNImpl emptyDn(*x509Provider);

    auto result = x509ProviderImpl.FindCertByDn(emptyDn, emptyDn, {});

    // Expecting empty Vector, since this method does not return an ara::core::Result
    ASSERT_EQ(0, result.size());
}

TEST(TestX509ProviderImpl, FindCertByKeyIds_Unsupported)
{
    X509ProviderImpl x509ProviderImpl(nullptr, nullptr);

    auto result = x509ProviderImpl.FindCertByKeyIds({}, {});

    // Expecting empty Vector, since this method does not return an ara::core::Result
    ASSERT_EQ(0, result.size());
}

TEST(TestX509ProviderImpl, ParseCertSignRequest_Unsupported)
{
    X509ProviderImpl x509ProviderImpl(nullptr, nullptr);

    auto result = x509ProviderImpl.ParseCertSignRequest({}, false);

    ASSERT_FALSE(result.HasValue());
    ASSERT_EQ(CryptoErrc::kUnsupported, result.Error());
}

TEST(TestX509ProviderImpl, CreateEmptyExtensions_Unsupported)
{
    X509ProviderImpl x509ProviderImpl(nullptr, nullptr);

    auto result = x509ProviderImpl.CreateEmptyExtensions(0);

    ASSERT_FALSE(result.HasValue());
    ASSERT_EQ(CryptoErrc::kUnsupported, result.Error());
}

TEST(TestX509ProviderImpl, UpdateCrlOnline_Unsupported)
{
    X509ProviderImpl x509ProviderImpl(nullptr, nullptr);
    X509Provider* x509Provider = nullptr;
    CertificateImpl emtpyCert(*x509Provider, nullptr, 0, decodedCert);

    auto result = x509ProviderImpl.UpdateCrlOnline(emtpyCert);

    ASSERT_FALSE(result.HasValue());
    ASSERT_EQ(CryptoErrc::kUnsupported, result.Error());
}

TEST(TestX509ProviderImpl, ParseCustomCertExtensions_Unsupported)
{
    X509ProviderImpl x509ProviderImpl(nullptr, nullptr);
    X509Provider* x509Provider = nullptr;
    CertificateImpl emtpyCert(*x509Provider, nullptr, 0, decodedCert);

    auto result = x509ProviderImpl.ParseCustomCertExtensions(emtpyCert, nullptr);

    ASSERT_FALSE(result.HasValue());
    ASSERT_EQ(CryptoErrc::kUnsupported, result.Error());
}

TEST(TestX509ProviderImpl, ParseCustomCertExtensions_WithOid_Unsupported)
{
    X509ProviderImpl x509ProviderImpl(nullptr, nullptr);
    X509Provider* x509Provider = nullptr;
    CertificateImpl emtpyCert(*x509Provider, nullptr, 0, decodedCert);

    auto result = x509ProviderImpl.ParseCustomCertExtensions(emtpyCert, nullptr, "");

    ASSERT_FALSE(result.HasValue());
    ASSERT_EQ(CryptoErrc::kUnsupported, result.Error());
}

TEST(TestX509ProviderImpl, CreateCertSignRequest_Unsupported)
{
    X509ProviderImpl x509ProviderImpl(nullptr, nullptr);

    auto result = x509ProviderImpl.CreateCertSignRequest(nullptr, {}, {}, 0);

    ASSERT_FALSE(result.HasValue());
    ASSERT_EQ(CryptoErrc::kUnsupported, result.Error());
}

TEST(TestX509ProviderImpl, CheckCertStatusOnline_Unsupported)
{
    X509ProviderImpl x509ProviderImpl(nullptr, nullptr);
    X509Provider* x509Provider = nullptr;
    CertificateImpl emtpyCert(*x509Provider, nullptr, 0, decodedCert);

    auto result = x509ProviderImpl.CheckCertStatusOnline(emtpyCert);

    ASSERT_FALSE(result.HasValue());
    ASSERT_EQ(CryptoErrc::kUnsupported, result.Error());
}

} // namespace ut
} // namespace x509
} // namespace crypto
} // namespace ara
