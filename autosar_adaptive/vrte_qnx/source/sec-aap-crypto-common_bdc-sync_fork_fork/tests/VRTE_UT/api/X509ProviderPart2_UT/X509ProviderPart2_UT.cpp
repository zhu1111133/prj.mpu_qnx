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
#include "DummyCertificate.hpp"
#include "IpcHelper.hpp"
#include "MockCertSignRequest.hpp"
#include "MockLoadCertificate.hpp"
#include "MockOcspResponse.hpp"
#include "MockX509DnImpl.hpp"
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
                                       CtxAlgId::KEM_RSA_4096,
                                       CtxAlgId::SHA_512,
                                       CtxAlgId::RSASSA_PKCS1_v1_5_SHA_256_RSA_4096,
                                       0,
                                       std::numeric_limits<size_t>::min(),
                                       0};

class TestX509ProviderImpl : public ::testing::Test
{
protected:
    void SetUp() override
    {
        ara::crypto::GlobalMemoryPool::get().initialize(10000);
    }

    void TearDown() override
    {
        ara::crypto::GlobalMemoryPool::get().deinitialize();
    }
};

TEST_F(TestX509ProviderImpl, VerifyCert_CertificateStatusEqualkNoTrust)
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
    Certificate::Uptr root =
        std::make_unique<CertificateImpl>(*x509Provider,
                                          ipc::Connection::Uptr{ipcCertB.mMock},
                                          0,
                                          decodedCert);

    test::p_MockLoadCertificate = new ara::crypto::x509::test::MockLoadCertificate;

    auto tempRoot = dynamic_cast<CertificateImpl*>(root.get());
    ASSERT_NE(tempRoot, nullptr);
    tempRoot->SetStatus(Certificate::Status::kNoTrust);

    EXPECT_CALL(*test::p_MockLoadCertificate, LoadCertificate)
        .WillOnce(::testing::Return(ByMove(std::move(root))));

    auto res = lX509ProviderImpl->VerifyCert(certificate, std::move(nullptr));

    delete test::p_MockLoadCertificate;

    ASSERT_EQ(Certificate::Status::kNoTrust, res);
}

TEST_F(TestX509ProviderImpl, VerifyCert_downcastCertificateFailsWithRoot)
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

    Certificate::Uptr root = std::make_unique<DummyCertificate>();

    test::p_MockLoadCertificate = new ara::crypto::x509::test::MockLoadCertificate;

    EXPECT_CALL(*test::p_MockLoadCertificate, LoadCertificate)
        .WillOnce(::testing::Return(ByMove(std::move(root))));

    auto res = lX509ProviderImpl->VerifyCert(certificate, std::move(nullptr));

    delete test::p_MockLoadCertificate;

    ASSERT_EQ(Certificate::Status::kUnknown, res);
}

TEST_F(TestX509ProviderImpl, VerifyCertChain_CertificateStatusEqualkNoTrust)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::Invalid};
    std::unique_ptr<X509ProviderImpl> lX509ProviderImpl =
        std::make_unique<X509ProviderImpl>(std::make_unique<NiceMock<CertificateCreatorMock>>(),
                                           ipc::Connection::Uptr{ipc.mMock});

    X509Provider* x509Provider = nullptr;

    ipc::ut::IpcHelper ipcCertC{ipc::CtxID::X509CertProvider};
    ipc::ut::IpcHelper ipcCertD{ipc::CtxID::X509CertProvider};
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
    ipc::ut::IpcHelper ipcCertB{ipc::CtxID::X509CertProvider};
    Certificate::Uptr root =
        std::make_unique<CertificateImpl>(*x509Provider,
                                          ipc::Connection::Uptr{ipcCertB.mMock},
                                          0,
                                          decodedCert);
    std::vector<Certificate::Uptr> array;

    array.push_back(std::move(cert2));
    array.push_back(std::move(cert1));
    test::p_MockLoadCertificate = new ara::crypto::x509::test::MockLoadCertificate;

    auto tempRoot = dynamic_cast<CertificateImpl*>(root.get());
    ASSERT_NE(tempRoot, nullptr);
    tempRoot->SetStatus(Certificate::Status::kNoTrust);

    EXPECT_CALL(*test::p_MockLoadCertificate, LoadCertificate)
        .WillOnce(::testing::Return(ByMove(std::move(root))));

    auto res = lX509ProviderImpl->VerifyCertChain(array, std::move(nullptr));

    delete test::p_MockLoadCertificate;

    ASSERT_EQ(Certificate::Status::kNoTrust, res);
}
TEST_F(TestX509ProviderImpl, VerifyCertChain_downcastCertificateFailsWithRoot)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::Invalid};
    std::unique_ptr<X509ProviderImpl> lX509ProviderImpl =
        std::make_unique<X509ProviderImpl>(std::make_unique<NiceMock<CertificateCreatorMock>>(),
                                           ipc::Connection::Uptr{ipc.mMock});

    X509Provider* x509Provider = nullptr;

    ipc::ut::IpcHelper ipcCertC{ipc::CtxID::X509CertProvider};
    ipc::ut::IpcHelper ipcCertD{ipc::CtxID::X509CertProvider};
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

    Certificate::Uptr root = std::make_unique<DummyCertificate>();

    std::vector<Certificate::Uptr> array;
    array.push_back(std::move(cert2));
    array.push_back(std::move(cert1));

    test::p_MockLoadCertificate = new ara::crypto::x509::test::MockLoadCertificate;

    EXPECT_CALL(*test::p_MockLoadCertificate, LoadCertificate)
        .WillOnce(::testing::Return(ByMove(std::move(root))));

    auto res = lX509ProviderImpl->VerifyCertChain(array, std::move(nullptr));

    delete test::p_MockLoadCertificate;

    ASSERT_EQ(Certificate::Status::kUnknown, res);
}

} // namespace ut
} // namespace x509
} // namespace crypto
} // namespace ara
