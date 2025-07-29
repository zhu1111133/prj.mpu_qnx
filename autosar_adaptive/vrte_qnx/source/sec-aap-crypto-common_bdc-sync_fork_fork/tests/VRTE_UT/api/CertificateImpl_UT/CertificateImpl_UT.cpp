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
#include "MockCryptoProvider.hpp"
#include "MockICryptoProviderRegistry.hpp"
#include "MockX509DnImpl.hpp"
#include "ObjectAllocator.hpp"
#include "ObjectLimits.hpp"
#include "ara/core/optional.h"
#include "ara/crypto/common/entry_point.h"
#include "entrypoint/CryptoProviderRegistryFactory.hpp"
#include "x509/CertificateHandler.hpp"
#include "x509/CertificateImpl.hpp"
#include "x509/X509DNImpl.hpp"
#include "x509/X509ProviderImpl.hpp"
#include "gmock/gmock.h"
#include "gtest/gtest.h"
#include <memory>

namespace ara
{
namespace crypto
{

static NiceMock<ut::MockICryptoProviderRegistry> registry;
ICryptoProviderRegistry& CryptoProviderRegistryFactory::GetInstance()
{
    return registry;
}
namespace x509
{
namespace ut
{
using ::testing::NiceMock;
using ::testing::NotNull;
using ::testing::Pointee;
constexpr size_t kCapacityPool{128UL};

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
                                                    CtxAlgId::KEM_RSA_4096,
                                                    CtxAlgId::SHA_512,
                                                    CtxAlgId::RSASSA_PKCS1_v1_5_SHA_256_RSA_4096,
                                                    0,
                                                    std::numeric_limits<size_t>::min(),
                                                    std::numeric_limits<uint8_t>::min(),
                                                    0};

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
                                                     std::numeric_limits<uint8_t>::max(),
                                                     1};

class TestCertificateImpl : public ::testing::Test
{
protected:
    void* mMem{nullptr};

    void SetUp() override
    {
        mMem = malloc(GetObjectAllocator().GetNeededSize());
        GetObjectAllocator().Init(mMem, GetObjectAllocator().GetNeededSize());
        GlobalMemoryPool::get().initialize(kCapacityPool);
    }

    void TearDown() override
    {
        free(mMem);
        GlobalMemoryPool::get().deinitialize();
    }
};

TEST_F(TestCertificateImpl, constructor)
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

        auto IsCa = certificate.IsCa();
        ASSERT_EQ(IsCa, 0);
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

        auto IsCa = certificate.IsCa();
        ASSERT_EQ(IsCa, 1);
    }
}

TEST_F(TestCertificateImpl, Status)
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


TEST_F(TestCertificateImpl, SkipValidityDateCheck)
{
    ipc::ut::IpcHelper ipcCertA{ipc::CtxID::X509Provider};
    
    ipc::ut::IpcHelper ipc{ipc::CtxID::X509CertProvider};

    std::unique_ptr<X509Provider> lX509Provider =
        std::make_unique<X509ProviderImpl>(std::make_unique<NiceMock<CertificateCreatorMock>>(),
                                           ipc::Connection::Uptr{ipcCertA.mMock});

    CertificateImpl certificate(*lX509Provider,
                                ipc::Connection::Uptr{ipc.mMock},
                                0,
                                decodedCert);

    certificate.skipValidityDateCheck("");
    auto status = certificate.GetSkipValidityDateCheck();
    ASSERT_EQ(status, 0);
}


TEST_F(TestCertificateImpl, CertUseTimeValue)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::Invalid};
    X509Provider* x509Provider = nullptr;
    CertificateImpl certificate(*x509Provider, ipc::Connection::Uptr{ipc.mMock}, 0, decodedCert);

    certificate.CertUseTimeValue(0);
    auto userTime = certificate.GetCertUseTimeValue();
    ASSERT_EQ(userTime, 0);
}

TEST_F(TestCertificateImpl, ResetSkipCheckTimeValidation)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::Invalid};
    X509Provider* x509Provider = nullptr;
    CertificateImpl certificate(*x509Provider, ipc::Connection::Uptr{ipc.mMock}, 0, decodedCert);

    certificate.ResetSkipCheckTimeValidation();
}


TEST_F(TestCertificateImpl, VerifyMe)
{
    ipc::ut::IpcHelper ipcA{ipc::CtxID::Invalid};
    ipc::ut::IpcHelper ipcB{ipc::CtxID::Invalid};
    X509Provider* x509Provider = nullptr;
    CertificateImpl certificate(*x509Provider, ipc::Connection::Uptr{ipcA.mMock}, 0, decodedCert);

    auto caCert = Certificate::Uptr{
        (new CertificateImpl(*x509Provider, ipc::Connection::Uptr{ipcB.mMock}, 0, decodedCert))};
    certificate.VerifyMe(std::move(caCert));
}

TEST_F(TestCertificateImpl, GettersReturningAraObjects)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::Invalid};
    X509Provider* x509Provider = nullptr;
    CertificateImpl certificate(*x509Provider, ipc::Connection::Uptr{ipc.mMock}, 0, decodedCert);

    /*const ara::crypto::x509::X509PublicKeyInfo& subjectPubKey =*/certificate.SubjectPubKey();
    /*const ara::crypto::x509::X509DN& subjectDn =*/certificate.SubjectDn();
    /*const ara::crypto::x509::X509DN& issuerDN = */ certificate.IssuerDn();
}

TEST_F(TestCertificateImpl, IfCryptoProviderIsNullptr_NewIpcConnectionFails)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::Invalid};
    X509Provider* x509Provider = nullptr;
    CertificateImpl certificate(*x509Provider, ipc::Connection::Uptr{ipc.mMock}, 0, decodedCert);
    ipc::ut::IpcConnectionFactoryWillReturnNull obj;
    auto res = certificate.SubjectPubKey();
    ASSERT_FALSE(res);
    ASSERT_TRUE(res.CheckError(CryptoErrc::kRuntimeFault));
}

TEST_F(TestCertificateImpl, CallSubjectPubKeyWithCryptoProvider)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::Invalid};
    X509Provider* x509Provider = nullptr;
    CertificateImpl certificate(*x509Provider, ipc::Connection::Uptr{ipc.mMock}, 0, decodedCert);

    EXPECT_CALL(registry, GetProviderId)
        .WillOnce(Return(core::Result<ipc::crypto_providers::CryptoProviderId>::FromValue(
    ipc::crypto_providers::WOLFCRYPT_PROVIDER)));

    auto provider = LoadCryptoProvider(core::InstanceSpecifier{"dummy"});

    auto res = certificate.SubjectPubKey(std::move(provider));
    ASSERT_TRUE(res);
}

TEST_F(TestCertificateImpl, SubjectDnHasNoValue)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::Invalid};
    X509Provider* x509Provider = nullptr;

    // This object will be destructed via "certificate" object
    ara::crypto::x509::X509DN* obj = new ara::crypto::x509::ut::MockX509DnImpl();

    HelperCertificateImpl certificate(obj,
                                      *x509Provider,
                                      ipc::Connection::Uptr{ipc.mMock},
                                      0,
                                      decodedCert);

    auto resPtr = dynamic_cast<ara::crypto::x509::ut::MockX509DnImpl*>(obj);
    ASSERT_NE(resPtr, nullptr);

    EXPECT_CALL(*resPtr, GetDnString)
        .WillOnce(::testing::Return(
            ara::core::Result<ara::core::String>::FromError(CryptoErrc::kRuntimeFault)));

    certificate.SubjectDn();
}

TEST_F(TestCertificateImpl, CertificateHandler_ReleaseCertInterface_mComClient_Failure)
{
    X509Provider* x509Provider = nullptr;
    CertificateImpl certificate(*x509Provider, nullptr, 0, decodedCert);
    // Release is sent in the destructor of the certificate. nothing to be asserted
}

TEST_F(TestCertificateImpl, CertificateHandler_ReleaseCertInterface_send_Send_Failure)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::Invalid};
    X509Provider* x509Provider = nullptr;
    CertificateImpl certificate(*x509Provider, ipc::Connection::Uptr{ipc.mMock}, 0, decodedCert);

    EXPECT_CALL(*(ipc.mMock), Send).WillOnce(Return(false));

    // Release is sent in the destructor of the certificate. nothing to be asserted
}

TEST_F(TestCertificateImpl, CertificateHandler_ReleaseCertInterface_GetTargetMem_Failure)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::Invalid};
    X509Provider* x509Provider = nullptr;
    CertificateImpl certificate(*x509Provider, ipc::Connection::Uptr{ipc.mMock}, 0, decodedCert);

    EXPECT_CALL(*(ipc.mMock), GetTargetMem).WillOnce(Return(nullptr));

    // Release is sent in the destructor of the certificate. nothing to be asserted
}
TEST_F(TestCertificateImpl, CertificateHandler_ReleaseCertInterface_send_Recv_Failure)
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

TEST_F(TestCertificateImpl, CertificateHandler_ReleaseCertInterface_returnCode_Failure)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::Invalid};
    X509Provider* x509Provider = nullptr;
    CertificateImpl certificate(*x509Provider, ipc::Connection::Uptr{ipc.mMock}, 0, decodedCert);

    EXPECT_CALL(*(ipc.mMock), Send).WillOnce(Return(true));

    ipc::IPCResponse rsp{ipc::IPCReturnCode::ERROR_CODE_MAX};

    EXPECT_CALL(*(ipc.mMock), Recv).WillOnce(DoAll(SetArg0ToIPCResponse(rsp), Return(true)));

    // Release is sent in the destructor of the certificate. nothing to be asserted
}

TEST_F(TestCertificateImpl, ExportPublicly_UnsupportedFormat_FormatDefault)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::Invalid};
    X509Provider* x509Provider = nullptr;
    CertificateImpl certificate(*x509Provider, ipc::Connection::Uptr{ipc.mMock}, 0, decodedCert);

    auto res = certificate.ExportPublicly(Serializable::kFormatDefault);

   ASSERT_TRUE(res.CheckError(CryptoErrc::kUnsupportedFormat)); 
}

TEST_F(TestCertificateImpl, ExportPublicly_UnsupportedFormat_FormatRawValueOnly)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::Invalid};
    X509Provider* x509Provider = nullptr;
    CertificateImpl certificate(*x509Provider, ipc::Connection::Uptr{ipc.mMock}, 0, decodedCert);

    auto res = certificate.ExportPublicly(Serializable::kFormatRawValueOnly);

    ASSERT_TRUE(res.CheckError(CryptoErrc::kUnsupportedFormat));
}

TEST_F(TestCertificateImpl, ExportPublicly_UnknownIdentifier)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::Invalid};
    X509Provider* x509Provider = nullptr;
    CertificateImpl certificate(*x509Provider, ipc::Connection::Uptr{ipc.mMock}, 0, decodedCert);

    auto res = certificate.ExportPublicly(4U);

    ASSERT_TRUE(res.CheckError(CryptoErrc::kUnknownIdentifier));
}

TEST_F(TestCertificateImpl,  CertificateHandler_ExportPublicly_TargetMemFailure)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::X509CertProvider};
    X509Provider* x509Provider = nullptr;

    ON_CALL(*(ipc.mMock), GetTargetMem).WillByDefault(testing::Return(nullptr));
    
    CertificateImpl certificate(*x509Provider, ipc::Connection::Uptr{ipc.mMock}, 0, decodedCert);

    auto res = certificate.ExportPublicly(Serializable::kFormatPemEncoded);

    ASSERT_TRUE(res.CheckError(CryptoErrc::kRuntimeFault));
}

TEST_F(TestCertificateImpl,  CertificateHandler_ExportPublicly_MakingIpcCallSendFailure)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::X509CertProvider};
    X509Provider* x509Provider = nullptr;

    ON_CALL(*(ipc.mMock), Send).WillByDefault(testing::Return(false));
    
    CertificateImpl certificate(*x509Provider, ipc::Connection::Uptr{ipc.mMock}, 0, decodedCert);

    auto res = certificate.ExportPublicly(Serializable::kFormatPemEncoded);

    ASSERT_TRUE(res.CheckError(CryptoErrc::kRuntimeFault));
}


TEST_F(TestCertificateImpl,  CertificateHandler_ExportPublicly_InvalidArgumentErrorFromIPC)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::X509CertProvider};
    X509Provider* x509Provider = nullptr;
    ipc.mTargetMem->ErrorCode = CryptoErrc::kInvalidArgument;
    
    CertificateImpl certificate(*x509Provider, ipc::Connection::Uptr{ipc.mMock}, 0, decodedCert);

    auto res = certificate.ExportPublicly(Serializable::kFormatPemEncoded);

    ASSERT_TRUE(res.CheckError(CryptoErrc::kInvalidArgument));
}

TEST_F(TestCertificateImpl,  CertificateHandler_ExportPublicly)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::X509CertProvider};
    X509Provider* x509Provider = nullptr;
    
    CertificateImpl certificate(*x509Provider, ipc::Connection::Uptr{ipc.mMock}, 0, decodedCert);

    const std::vector<std::uint8_t> expected{0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15};
    ipc.mTargetMem->buffType.inOutSz_1 = expected.size();
    memcpy(ipc.mTargetMem->buffType.inOut_1.data(), expected.data(), expected.size());
    
    auto res = certificate.ExportPublicly(Serializable::kFormatPemEncoded);
    ASSERT_TRUE(res.HasValue());
    auto& wrappedObj = res.Value();

    ASSERT_TRUE(api::utils::bytes::eq(wrappedObj, expected));
}

TEST_F(TestCertificateImpl, notImplementedApisOnlyCoverage)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::Invalid};
    X509Provider* x509Provider = nullptr;
    CertificateImpl certificate(*x509Provider, ipc::Connection::Uptr{ipc.mMock}, 0, decodedCert);

    ipc::ut::IpcHelper ipcHash{ipc::CtxID::HashFuncCtx};
    cryp::HashFunctionCtxImpl hashCtx{CtxAlgId::SHA_256,
                                      nullptr,
                                      ipc::Connection::Uptr{ipcHash.mMock}};
    /*X509Provider& provider = */ certificate.MyProvider();
    //auto exportPubliclyRes = certificate.ExportPublicly();
    /*auto isRoot = */ certificate.IsRoot();
    ///*auto isCa = */ certificate.IsCa();
    /*auto constraints = */ certificate.GetConstraints();
    /*auto pathLimit = */ certificate.GetPathLimit();

    std::uint8_t buffer[sizeof(DEFAULT_BYTE_ARRAY)];
    ReadWriteMemRegion fingerprint(buffer, sizeof(buffer));

    auto fingerprintRes = certificate.GetFingerprint(fingerprint, hashCtx);
    /*auto interfaceHandle = */ certificate.GetCertInterfaceHandle();

    // todo: how to pass nullopt here
    // auto verified = certificate.VerifyMe(ara::core::nullopt);
}

TEST_F(TestCertificateImpl, SubjectPubKeyAllocFails)
{
    ipc::ut::IpcHelper ipc{ipc::CtxID::Invalid};
    X509Provider* x509Provider = nullptr;
    CertificateImpl certificate(*x509Provider, ipc::Connection::Uptr{ipc.mMock}, 0, decodedCert);

    core::InstanceSpecifier ispec{"dummy"};
    
    std::vector<std::reference_wrapper<const X509PublicKeyInfo>> x509Providers;

    for (size_t i = 0; i < kCryptoX509ImplCount; i++)
    {
        auto provider = std::make_unique<NiceMock<cryp::ut::MockCryptoProvider>>();
        auto c = certificate.SubjectPubKey(std::move(provider));
        ASSERT_TRUE(c) << c.Error().Message();

        x509Providers.push_back(std::move(c).Value());
    }

    auto provider = std::make_unique<NiceMock<cryp::ut::MockCryptoProvider>>();
    auto c = certificate.SubjectPubKey(std::move(provider));
    ASSERT_FALSE(c);
    ASSERT_TRUE(c.CheckError(CryptoErrc::kBusyResource)) << c.Error().Message();
}

} // namespace ut
} // namespace x509
} // namespace crypto
} // namespace ara
