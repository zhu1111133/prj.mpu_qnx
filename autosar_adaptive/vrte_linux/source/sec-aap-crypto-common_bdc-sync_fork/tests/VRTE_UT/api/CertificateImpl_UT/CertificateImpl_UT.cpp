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
/// @file       CertificateImpl_UT.cpp
/// @brief      Unit test for CertificateImpl_UT.cpp
/// @author     VRTE security team
/// @copyright  2022
///

#include "AlgId.hpp"
#include "CertificateCreatorMock.hpp"
#include "HashFunctionCtxImpl.hpp"
#include "IpcHelper.hpp"
#include "ara/core/optional.h"
#include "x509/CertificateHandler.hpp"
#include "x509/CertificateImpl.hpp"
#include "x509/X509DNImpl.hpp"
#include "gmock/gmock.h"
#include "gtest/gtest.h"
#include <memory>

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

ara::crypto::ipc::certificateAttributes decodedCert{ara::crypto::Serializable::kFormatDerEncoded,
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
                                                    std::numeric_limits<uint8_t>::min()};

ara::crypto::ipc::certificateAttributes decodedCert2{ara::crypto::Serializable::kFormatDerEncoded,
                                                     3,
                                                     std::numeric_limits<time_t>::max(),
                                                     std::numeric_limits<time_t>::max(),
                                                     sizeof(ALTERNATIVE_BYTE_ARRAY),
                                                     sizeof(ALTERNATIVE_BYTE_ARRAY),
                                                     sizeof(ALTERNATIVE_BYTE_ARRAY),
                                                     sizeof(ALTERNATIVE_BYTE_ARRAY),
                                                     sizeof(ALTERNATIVE_BYTE_ARRAY),
                                                     sizeof(ALTERNATIVE_BYTE_ARRAY),
                                                     ALTERNATIVE_BYTE_ARRAY,
                                                     ALTERNATIVE_BYTE_ARRAY,
                                                     ALTERNATIVE_BYTE_ARRAY,
                                                     ALTERNATIVE_BYTE_ARRAY,
                                                     ALTERNATIVE_BYTE_ARRAY,
                                                     ALTERNATIVE_BYTE_ARRAY,
                                                     KeyAlgId::kRsa2048,
                                                     CtxAlgId::SHA_256,
                                                     CtxAlgId::RSASSA_PKCS1_v1_5_SHA_256_RSA_2048,
                                                     32,
                                                     std::numeric_limits<size_t>::max(),
                                                     std::numeric_limits<uint8_t>::max()};

TEST(TestCertificateImpl, constructor)
{
    {
        ipc::ut::IpcHelper ipc{ipc::CtxID::Invalid};
        X509Provider* x509Provider = nullptr;
        CertificateImpl certificate(*x509Provider,
                                    ipc::Connection::Uptr{ipc.mMock},
                                    0,
                                    decodedCert);

        std::vector<ara::core::Byte> byteVector;
        byteVector.resize(sizeof(DEFAULT_BYTE_ARRAY));
        std::memcpy(byteVector.data(), DEFAULT_BYTE_ARRAY, sizeof(DEFAULT_BYTE_ARRAY));

        auto subjectKeyIdRes = certificate.SubjectKeyId();
        ASSERT_TRUE(
            api::utils::bytes::eq(reinterpret_cast<const uint8_t*>(subjectKeyIdRes.Value().data()),
                                  subjectKeyIdRes.Value().size(),
                                  reinterpret_cast<const uint8_t*>(byteVector.data()),
                                  byteVector.size()));

        auto authorityKeyIdRes = certificate.AuthorityKeyId();
        ASSERT_TRUE(api::utils::bytes::eq(
            reinterpret_cast<const uint8_t*>(authorityKeyIdRes.Value().data()),
            authorityKeyIdRes.Value().size(),
            reinterpret_cast<const uint8_t*>(byteVector.data()),
            byteVector.size()));

        auto serialNumberRes = certificate.SerialNumber();
        ASSERT_TRUE(
            api::utils::bytes::eq(reinterpret_cast<const uint8_t*>(serialNumberRes.Value().data()),
                                  serialNumberRes.Value().size(),
                                  reinterpret_cast<const uint8_t*>(byteVector.data()),
                                  byteVector.size()));

        auto startTime = certificate.StartTime();
        ASSERT_EQ(startTime, std::numeric_limits<time_t>::min());

        auto endTime = certificate.EndTime();
        ASSERT_EQ(endTime, std::numeric_limits<time_t>::min());

        auto x509Version = certificate.X509Version();
        ASSERT_EQ(x509Version, 0);

        /*auto status = */ certificate.GetStatus();
    }
    {
        ipc::ut::IpcHelper ipc{ipc::CtxID::Invalid};
        X509Provider* x509Provider = nullptr;
        CertificateImpl certificate(*x509Provider,
                                    ipc::Connection::Uptr{ipc.mMock},
                                    0,
                                    decodedCert2);

        std::vector<ara::core::Byte> byteVector;
        byteVector.resize(sizeof(ALTERNATIVE_BYTE_ARRAY));
        std::memcpy(byteVector.data(), ALTERNATIVE_BYTE_ARRAY, sizeof(ALTERNATIVE_BYTE_ARRAY));

        auto subjectKeyIdRes = certificate.SubjectKeyId();
        ASSERT_TRUE(
            api::utils::bytes::eq(reinterpret_cast<const uint8_t*>(subjectKeyIdRes.Value().data()),
                                  subjectKeyIdRes.Value().size(),
                                  reinterpret_cast<const uint8_t*>(byteVector.data()),
                                  byteVector.size()));

        auto authorityKeyIdRes = certificate.AuthorityKeyId();
        ASSERT_TRUE(api::utils::bytes::eq(
            reinterpret_cast<const uint8_t*>(authorityKeyIdRes.Value().data()),
            authorityKeyIdRes.Value().size(),
            reinterpret_cast<const uint8_t*>(byteVector.data()),
            byteVector.size()));

        auto serialNumberRes = certificate.SerialNumber();
        ASSERT_TRUE(
            api::utils::bytes::eq(reinterpret_cast<const uint8_t*>(serialNumberRes.Value().data()),
                                  serialNumberRes.Value().size(),
                                  reinterpret_cast<const uint8_t*>(byteVector.data()),
                                  byteVector.size()));

        auto startTime = certificate.StartTime();
        ASSERT_EQ(startTime, std::numeric_limits<time_t>::max());

        auto endTime = certificate.EndTime();
        ASSERT_EQ(endTime, std::numeric_limits<time_t>::max());

        auto x509Version = certificate.X509Version();
        ASSERT_EQ(x509Version, 3);

        /*auto status =*/certificate.GetStatus();
    }
}

TEST(TestCertificateImpl, Status)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::Invalid};
    X509Provider* x509Provider = nullptr;
    CertificateImpl certificate(*x509Provider, ipc::Connection::Uptr{ipc.mMock}, 0, decodedCert);

    certificate.SetStatus(Certificate::Status::kValid);
    auto status = certificate.GetStatus();
    ASSERT_EQ(status, Certificate::Status::kValid);

    certificate.SetStatus(Certificate::Status::kInvalid);
    status = certificate.GetStatus();
    ASSERT_EQ(status, Certificate::Status::kInvalid);
}

TEST(TestCertificateImpl, DISABLED_VerifyMe)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::Invalid};
    X509Provider* x509Provider = nullptr;
    CertificateImpl certificate(*x509Provider, ipc::Connection::Uptr{ipc.mMock}, 0, decodedCert);

    auto caCert = Certificate::Uptr{
        (new CertificateImpl(*x509Provider, ipc::Connection::Uptr{ipc.mMock}, 0, decodedCert))};
    ara::core::Optional<const Certificate::Uptr> caCertOpt;
    caCertOpt.emplace(std::move(caCert));

    // TODO: how can VerifyMe be called at all??? all move operators have been disabled in
    // core::Optional? is this a bug in core, or in the ARA spec?

    // auto verification = certificate.VerifyMe(caCertOpt);
    // auto verification =certificate.VerifyMe(std::move(caCertOpt));
    // auto verification = certificate.VerifyMe(caCert);
    // auto verification = certificate.VerifyMe(std::move(caCert));
}

TEST(TestCertificateImpl, GettersReturningAraObjects)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::Invalid};
    X509Provider* x509Provider = nullptr;
    CertificateImpl certificate(*x509Provider, ipc::Connection::Uptr{ipc.mMock}, 0, decodedCert);

    /*const ara::crypto::x509::X509PublicKeyInfo& subjectPubKey =*/certificate.SubjectPubKey();
    /*const ara::crypto::x509::X509DN& subjectDn =*/certificate.SubjectDn();
    /*const ara::crypto::x509::X509DN& issuerDN = */ certificate.IssuerDn();
}

TEST(TestCertificateImpl, CertificateHandler_ReleaseCertInterface_mComClient_Failure)
{
    X509Provider* x509Provider = nullptr;
    CertificateImpl certificate(*x509Provider, nullptr, 0, decodedCert);
    // Release is sent in the destructor of the certificate. nothing to be asserted
}

TEST(TestCertificateImpl, CertificateHandler_ReleaseCertInterface_send_Send_Failure)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::Invalid};
    X509Provider* x509Provider = nullptr;
    CertificateImpl certificate(*x509Provider, ipc::Connection::Uptr{ipc.mMock}, 0, decodedCert);

    EXPECT_CALL(*(ipc.mMock), Send).WillOnce(Return(false));

    // Release is sent in the destructor of the certificate. nothing to be asserted
}

TEST(TestCertificateImpl, CertificateHandler_ReleaseCertInterface_GetTargetMem_Failure)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::Invalid};
    X509Provider* x509Provider = nullptr;
    CertificateImpl certificate(*x509Provider, ipc::Connection::Uptr{ipc.mMock}, 0, decodedCert);

    EXPECT_CALL(*(ipc.mMock), GetTargetMem).WillOnce(Return(nullptr));

    // Release is sent in the destructor of the certificate. nothing to be asserted
}
TEST(TestCertificateImpl, CertificateHandler_ReleaseCertInterface_send_Recv_Failure)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::Invalid};
    X509Provider* x509Provider = nullptr;
    CertificateImpl certificate(*x509Provider, ipc::Connection::Uptr{ipc.mMock}, 0, decodedCert);

    EXPECT_CALL(*(ipc.mMock), Send).WillOnce(Return(true));
    EXPECT_CALL(*(ipc.mMock), Recv).WillOnce(Return(false));

    // Release is sent in the destructor of the certificate. nothing to be asserted
}

ACTION_P(SetArg0ToIPCResponse, value)
{
    *static_cast<ipc::IPCResponse*>(arg0) = value;
}

TEST(TestCertificateImpl, CertificateHandler_ReleaseCertInterface_returnCode_Failure)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::Invalid};
    X509Provider* x509Provider = nullptr;
    CertificateImpl certificate(*x509Provider, ipc::Connection::Uptr{ipc.mMock}, 0, decodedCert);

    EXPECT_CALL(*(ipc.mMock), Send).WillOnce(Return(true));

    ipc::IPCResponse rsp{ipc::IPCReturnCode::ERROR_CODE_MAX};

    EXPECT_CALL(*(ipc.mMock), Recv).WillOnce(DoAll(SetArg0ToIPCResponse(rsp), Return(true)));

    // Release is sent in the destructor of the certificate. nothing to be asserted
}

TEST(TestCertificateImpl, notImplementedApisOnlyCoverage)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::Invalid};
    X509Provider* x509Provider = nullptr;
    CertificateImpl certificate(*x509Provider, ipc::Connection::Uptr{ipc.mMock}, 0, decodedCert);

    ipc::ut::IpcHelper ipcHash{ipc::CtxID::HashFuncCtx};
    cryp::HashFunctionCtxImpl hashCtx{CtxAlgId::SHA_256,
                                      nullptr,
                                      ipc::Connection::Uptr{ipcHash.mMock}};
    /*X509Provider& provider = */ certificate.MyProvider();
    auto exportPubliclyRes = certificate.ExportPublicly();
    /*auto isRoot = */ certificate.IsRoot();
    /*auto isCa = */ certificate.IsCa();
    /*auto constraints = */ certificate.GetConstraints();
    /*auto pathLimit = */ certificate.GetPathLimit();

    std::uint8_t buffer[sizeof(DEFAULT_BYTE_ARRAY)];
    ReadWriteMemRegion fingerprint(buffer, sizeof(buffer));

    auto fingerprintRes = certificate.GetFingerprint(fingerprint, hashCtx);
    /*auto interfaceHandle = */ certificate.GetCertInterfaceHandle();

    // todo: how to pass nullopt here
    // auto verified = certificate.VerifyMe(ara::core::nullopt);
}

} // namespace ut
} // namespace x509
} // namespace crypto
} // namespace ara
