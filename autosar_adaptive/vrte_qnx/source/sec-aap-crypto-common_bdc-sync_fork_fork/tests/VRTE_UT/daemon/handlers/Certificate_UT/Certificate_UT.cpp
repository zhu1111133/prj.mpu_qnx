//*********************************************************************************************************************
//
//   _   _____  __________        (C) All rights reserved by ROBERT BOSCH GMBH, STUTTGART
//  | | / / _ \/_  __/ __/
//  | |/ / , _/ / / / _/          The reproduction, distribution and utilization of this document as
//  well as the
//  |___/_/|_| /_/ /___/          communication of its contents to others without explicit
//  authorization is prohibited.
//                                Offenders will be held liable for the payment of damages.
//                                All rights reserved in the event of the grant of a patent, utility
//                                model or design.
//
//*********************************************************************************************************************
/// @file	   Certificate_UT.cpp
/// @brief     Unit test for Certificate class
/// @author    VRTE security team
/// @copyright 2022
///

#include "MockCertificateContainer.hpp"
#include "MockCertificateIOIHandleIdUtils.hpp"
#include "ara/crypto/common/crypto_error_domain.h"
#include "handlers/x509/Certificate.hpp"
#include "gtest/gtest.h"
#include <memory>

namespace ara
{
namespace crypto
{
namespace daemon
{
namespace test
{
using namespace svc::crypto;
using namespace svc::crypto::certstore;

using ::testing::NiceMock;
using ::testing::Return;

class TestCertificate : public ::testing::Test
{
public:
protected:
    // class under test
    std::unique_ptr<handlers::Certificate> mCertificate;

    // mocks of dependencies
    certstore::MockCertificateContainer m_mockCertContainer;
    std::shared_ptr<NiceMock<MockCertificateIOIHandleIdUtils>> m_mockIOIUtils;

    // for test data
    ara::crypto::ipc::CryptoDataType* mShmObj;

    virtual void SetUp()
    {
        mShmObj = new ara::crypto::ipc::CryptoDataType();
        m_mockIOIUtils = std::make_shared<NiceMock<MockCertificateIOIHandleIdUtils>>();
        mCertificate =
            std::make_unique<handlers::Certificate>(m_mockCertContainer, mShmObj, *m_mockIOIUtils);
    }
    virtual void TearDown()
    {
        delete mShmObj;
    }
};

TEST_F(TestCertificate, UnknownReq)
{
    // arrange
    ara::crypto::ipc::IPCRequest ipc_req;
    ipc_req.reqId = ipc::ReqID::INVALID_REQ_ID;
    // act
    auto ret = mCertificate->handleClientRequest(ipc_req);

    // assert
    ASSERT_EQ(ipc::IPCReturnCode::DAEMON_UNKNOWN_REQ, ret)
        << " unknown/invalid  request should result in ipc error code DAEMON_UNKNOWN_REQ";
}

TEST_F(TestCertificate, exportPublicly_error)
{
    // arrange
    ara::crypto::ipc::IPCRequest ipc_req;
    ipc_req.reqId = ipc::ReqID::ExportPublicly;
    mShmObj->KeyHandleId = 123;
    mShmObj->Id_3 = Serializable::kFormatDerEncoded;

    std::vector<std::uint8_t> SerialNumber{0x02};
    const ara::core::String NistTrustAnchorSN{"/C=US/O=Test Certificates 2011/CN=Trust Anchor"};

    std::copy(SerialNumber.begin(),
              SerialNumber.end(),
              mShmObj->certAttr.serialNumber.data());
    mShmObj->certAttr.serialNumberSize = SerialNumber.size();
    
    std::copy(NistTrustAnchorSN.begin(), NistTrustAnchorSN.end(), mShmObj->certAttr.issuerDn.data());
    mShmObj->certAttr.issuerDnSize = NistTrustAnchorSN.size();

    EXPECT_CALL(m_mockCertContainer, ExportPublicly)
        .Times(1)
        .WillOnce(Return(ara::core::Result<std::size_t>::FromError(CryptoErrc::kRuntimeFault)));
    
    auto retVal = mCertificate->handleClientRequest(ipc_req);
    ASSERT_EQ(retVal, ipc::IPCReturnCode::NO_ERROR);
    ASSERT_EQ(mShmObj->ErrorCode, CryptoErrc::kRuntimeFault);
}

TEST_F(TestCertificate, exportPublicly)
{
    // arrange
    ara::crypto::ipc::IPCRequest ipc_req;
    ipc_req.reqId = ipc::ReqID::ExportPublicly;
    mShmObj->KeyHandleId = 123;
    mShmObj->Id_3 = Serializable::kFormatDerEncoded;
    std::vector<std::uint8_t> SerialNumber{0x02};
    const ara::core::String NistTrustAnchorSN{"/C=US/O=Test Certificates 2011/CN=Trust Anchor"};

    std::copy(SerialNumber.begin(),
              SerialNumber.end(),
              mShmObj->certAttr.serialNumber.data());
    mShmObj->certAttr.serialNumberSize = SerialNumber.size();
    
    std::copy(NistTrustAnchorSN.begin(), NistTrustAnchorSN.end(), mShmObj->certAttr.issuerDn.data());
    mShmObj->certAttr.issuerDnSize = NistTrustAnchorSN.size();

    EXPECT_CALL(m_mockCertContainer, ExportPublicly)
        .Times(1)
        .WillOnce(Return(ara::core::Result<std::size_t>::FromValue()));
    
    auto retVal = mCertificate->handleClientRequest(ipc_req);
    ASSERT_EQ(retVal, ipc::IPCReturnCode::NO_ERROR);
    ASSERT_EQ(mShmObj->ErrorCode, CryptoErrc::kNoError); 
}

TEST_F(TestCertificate, X509CloseCertInterface_volatile)
{
    // arrange
    ara::crypto::ipc::IPCRequest ipc_req;
    ipc_req.reqId = ipc::ReqID::X509CloseCertInterface;

    EXPECT_CALL(*m_mockIOIUtils, CertificateHandleIsVolatile).Times(1).WillOnce(Return(true));
    EXPECT_CALL(m_mockCertContainer, ReleaseCertVolatile)
        .Times(1)
        .WillOnce(Return(ara::core::Result<void>::FromValue()));
    // act
    /*auto ret = */ mCertificate->handleClientRequest(ipc_req);
    // assert
}

TEST_F(TestCertificate, X509CloseCertInterface_persistent)
{
    // arrange
    ara::crypto::ipc::IPCRequest ipc_req;
    ipc_req.reqId = ipc::ReqID::X509CloseCertInterface;

    EXPECT_CALL(*m_mockIOIUtils, CertificateHandleIsVolatile).Times(1).WillOnce(Return(false));
    EXPECT_CALL(m_mockCertContainer, ReleaseCertSlot)
        .Times(1)
        .WillOnce(Return(ara::core::Result<void>::FromValue()));
    // act
    /*auto ret = */ mCertificate->handleClientRequest(ipc_req);
    // assert
}

} // namespace test
} // namespace daemon
} // namespace crypto
} // namespace ara
