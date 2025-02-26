//=====================================================================================
//// C O P Y R I G H T
////-------------------------------------------------------------------------------------
//// © 2023 Robert Bosch GmbH/ETAS GmbH
////
//// The reproduction, distribution and utilization of this file as
//// well as the communication of its contents to others without express
//// authorization is prohibited. Offenders will be held liable for the
//// payment of damages. All rights reserved in the event of the grant
//// of a patent, utility model or design.
////=====================================================================================
//
#include "MockCertificateContainer.hpp"
#include "ara/crypto/common/crypto_error_domain.h"
#include "certificates/ICertificateContainer.hpp"
#include "handlers/x509/X509Provider.hpp"
#include "gtest/gtest.h"
#include <utility>
namespace ara
{
namespace crypto
{
namespace daemon
{
namespace test
{
using namespace svc::crypto;
using namespace ara::crypto;
using namespace testing;
/// @brief Unit Test of class TestX509Provider
///////
/////// @defgroup TestX509Provider_Unit_Test TestX509Provider Unit Tests
/////// @verbatim embed:rst:leading-slashes
///////   .. test_spec:: TestX509Provider Unit Test
///////      :id: TS_UNIT_X509Provider
///////      :status: accepted
///////      :tests:
///////      :satisfied_by: UT_TESTFILE_X509Provider
///////
///////      **Test Scope**
///////
///////      | Verify the behaviour of X509Provider. This tests all elements and methods of the
/// class.
///////
///////      **Test Design**
///////
///////      Google test with interfaces for X509Provider.
///////
/////// @endverbatim
class TestX509Provider : public ::testing::Test
{
public:
    virtual void SetUp()
    {
        m_x509Handler =
            std::make_unique<handlers::X509Provider>(m_mock_certificate_cont, &m_shm_obj);
    }
    virtual void TearDown()
    {
    }

protected:
    ipc::CryptoDataType m_shm_obj;

    NiceMock<certstore::MockCertificateContainer> m_mock_certificate_cont;
    // class under test
    std::unique_ptr<handlers::X509Provider> m_x509Handler;
};

TEST_F(TestX509Provider, UnknownReq)
{
    // arrange
    ara::crypto::ipc::IPCRequest ipc_req;
    ipc_req.reqId = ipc::ReqID::INVALID_REQ_ID;
    // act
    auto retVal = m_x509Handler->handleClientRequest(ipc_req);

    // assert
    ASSERT_EQ(ipc::IPCReturnCode::DAEMON_UNKNOWN_REQ, retVal)
        << " unknown/invalid  request should result in ipc error code DAEMON_UNKNOWN_REQ";
}

TEST_F(TestX509Provider, ValidRequests)
{
    std::vector<ipc::ReqID> requestIds{ipc::ReqID::X509ParseCertificate,
                                       ipc::ReqID::X509ProviderImport,
                                       ipc::ReqID::X509ProviderImportVolatile,
                                       ipc::ReqID::X509ProviderLoadCertificate,
                                       ipc::ReqID::X509ProviderCleanupVolatileStorage,
                                       ipc::ReqID::X509ProviderRemove,
                                       ipc::ReqID::X509FindCertByDn,
                                       ipc::ReqID::X509FindCertByKeyId,
                                       ipc::ReqID::X509FindCertBySN,
                                       ipc::ReqID::X509VerifyCert};
    for (auto reqId: requestIds)
    {
        auto rc = m_x509Handler->handleClientRequest(ipc::IPCRequest{reqId});
        ASSERT_EQ(rc, ipc::IPCReturnCode::NO_ERROR) << "failed for " << ipc::ReqID_toString(reqId);
    }
}
TEST_F(TestX509Provider, WrongReqId)
{
    auto retValValue =
        m_x509Handler->handleClientRequest(ipc::IPCRequest{ipc::ReqID::INVALID_REQ_ID});
    ASSERT_EQ(retValValue, ipc::IPCReturnCode::DAEMON_UNKNOWN_REQ);
}
TEST_F(TestX509Provider, X509ParseReq_Success)
{
    ara::crypto::ipc::IPCRequest ipc_req;
    ipc_req.reqId = ipc::ReqID::X509ParseCertificate;

    EXPECT_CALL(m_mock_certificate_cont,
                ParseCertificate(testing::_, testing::_, m_shm_obj.KeyHandleId));

    auto retVal = m_x509Handler->handleClientRequest(ipc_req);
    ASSERT_EQ(m_shm_obj.ErrorCode, CryptoErrc::kNoError);
    ASSERT_EQ(retVal, ipc::IPCReturnCode::NO_ERROR);
}
TEST_F(TestX509Provider, X509ParseReq_Failure)
{
    ara::crypto::ipc::IPCRequest ipc_req;
    ipc_req.reqId = ipc::ReqID::X509ParseCertificate;

    EXPECT_CALL(m_mock_certificate_cont,
                ParseCertificate(testing::_, testing::_, m_shm_obj.KeyHandleId))
        .WillOnce(Return(ByMove(core::Result<void>::FromError(CryptoErrc::kInvalidArgument))));

    auto retVal = m_x509Handler->handleClientRequest(ipc_req);
    ASSERT_EQ(m_shm_obj.ErrorCode, CryptoErrc::kInvalidArgument);
    ASSERT_EQ(retVal, ipc::IPCReturnCode::NO_ERROR);
}
TEST_F(TestX509Provider, X509ImportReq_Success)
{
    ara::crypto::ipc::IPCRequest ipc_req;
    ipc_req.reqId = ipc::ReqID::X509ProviderImport;

    std::string instanceSpecifier{"instance/specifier"};
    memcpy(m_shm_obj.buffType.inOut_2.data(), instanceSpecifier.data(), instanceSpecifier.size());
    m_shm_obj.buffType.inOutSz_2 = instanceSpecifier.size();

    EXPECT_CALL(m_mock_certificate_cont, ImportPersistent);

    auto retValValue = m_x509Handler->handleClientRequest(ipc_req);
    ASSERT_EQ(m_shm_obj.ErrorCode, CryptoErrc::kNoError);
    ASSERT_EQ(retValValue, ipc::IPCReturnCode::NO_ERROR);
}

TEST_F(TestX509Provider, X509ImportReq_Failure)
{
    ara::crypto::ipc::IPCRequest ipc_req;
    ipc_req.reqId = ipc::ReqID::X509ProviderImport;

    std::string instanceSpecifier{"instance/specifier"};
    memcpy(m_shm_obj.buffType.inOut_2.data(), instanceSpecifier.data(), instanceSpecifier.size());
    m_shm_obj.buffType.inOutSz_2 = instanceSpecifier.size();

    EXPECT_CALL(m_mock_certificate_cont, ImportPersistent)
        .WillOnce(Return(ByMove(core::Result<void>::FromError(CryptoErrc::kAccessViolation))));

    auto retValValue = m_x509Handler->handleClientRequest(ipc_req);
    ASSERT_EQ(m_shm_obj.ErrorCode, CryptoErrc::kAccessViolation);
    ASSERT_EQ(retValValue, ipc::IPCReturnCode::NO_ERROR);
}

TEST_F(TestX509Provider, X509ImportVolatile_Success)
{
    ara::crypto::ipc::IPCRequest ipc_req;
    ipc_req.reqId = ipc::ReqID::X509ProviderImportVolatile;

    EXPECT_CALL(m_mock_certificate_cont, ImportVolatile(m_shm_obj.KeyHandleId));
    auto retValVal = m_x509Handler->handleClientRequest(ipc_req);
    ASSERT_EQ(m_shm_obj.ErrorCode, CryptoErrc::kNoError);
    ASSERT_EQ(retValVal, ipc::IPCReturnCode::NO_ERROR);
}
TEST_F(TestX509Provider, X509ImportVolatile_Failure)
{
    ara::crypto::ipc::IPCRequest ipc_req;
    ipc_req.reqId = ipc::ReqID::X509ProviderImportVolatile;

    EXPECT_CALL(m_mock_certificate_cont, ImportVolatile(m_shm_obj.KeyHandleId))
        .WillOnce(Return(ByMove(core::Result<void>::FromError(CryptoErrc::kResourceFault))));
    auto retValVal = m_x509Handler->handleClientRequest(ipc_req);
    ASSERT_EQ(m_shm_obj.ErrorCode, CryptoErrc::kResourceFault);
    ASSERT_EQ(retValVal, ipc::IPCReturnCode::NO_ERROR);
}
TEST_F(TestX509Provider, X509LoadCertificate_Success)
{
    ara::crypto::ipc::IPCRequest ipc_req;
    ipc_req.reqId = ipc::ReqID::X509ProviderLoadCertificate;

    std::string instanceSpecifier{"instance/specifier"};
    memcpy(m_shm_obj.buffType.inOut_1.data(), instanceSpecifier.data(), instanceSpecifier.size());
    m_shm_obj.buffType.inOutSz_1 = instanceSpecifier.size();

    EXPECT_CALL(m_mock_certificate_cont, LoadCertificate);
    auto retVal = m_x509Handler->handleClientRequest(ipc_req);
    ASSERT_EQ(m_shm_obj.ErrorCode, CryptoErrc::kNoError);
    ASSERT_EQ(retVal, ipc::IPCReturnCode::NO_ERROR);
}
TEST_F(TestX509Provider, TestX509Provider_X509LoadCertificate_Failure)
{
    ara::crypto::ipc::IPCRequest ipc_req;
    ipc_req.reqId = ipc::ReqID::X509ProviderLoadCertificate;

    std::string instanceSpecifier{"instance/specifier"};
    memcpy(m_shm_obj.buffType.inOut_1.data(), instanceSpecifier.data(), instanceSpecifier.size());
    m_shm_obj.buffType.inOutSz_1 = instanceSpecifier.size();

    EXPECT_CALL(m_mock_certificate_cont, LoadCertificate)
        .WillOnce(Return(ByMove(core::Result<void>::FromError(CryptoErrc::kUnsupportedFormat))));
    auto retVal = m_x509Handler->handleClientRequest(ipc_req);
    ASSERT_EQ(m_shm_obj.ErrorCode, CryptoErrc::kUnsupportedFormat);
    ASSERT_EQ(retVal, ipc::IPCReturnCode::NO_ERROR);
}
TEST_F(TestX509Provider, X509CleanVolatileStorage_Success)
{
    ara::crypto::ipc::IPCRequest ipc_req;
    ipc_req.reqId = ipc::ReqID::X509ProviderCleanupVolatileStorage;
    EXPECT_CALL(m_mock_certificate_cont, CleanupVolatileStorage());
    auto retVal = m_x509Handler->handleClientRequest(ipc_req);
    ASSERT_EQ(m_shm_obj.ErrorCode, CryptoErrc::kNoError);
    ASSERT_EQ(retVal, ipc::IPCReturnCode::NO_ERROR);
}
TEST_F(TestX509Provider, X509CleanVolatileStorage_Failure)
{
    ara::crypto::ipc::IPCRequest ipc_req;
    ipc_req.reqId = ipc::ReqID::X509ProviderCleanupVolatileStorage;
    EXPECT_CALL(m_mock_certificate_cont, CleanupVolatileStorage())
        .WillOnce(Return(ByMove(core::Result<void>::FromError(CryptoErrc::kUnreservedResource))));
    auto retVal = m_x509Handler->handleClientRequest(ipc_req);
    ASSERT_EQ(m_shm_obj.ErrorCode, CryptoErrc::kUnreservedResource);
    ASSERT_EQ(retVal, ipc::IPCReturnCode::NO_ERROR);
}
TEST_F(TestX509Provider, X509ProviderRemove_Success)
{
    ara::crypto::ipc::IPCRequest ipc_req;
    ipc_req.reqId = ipc::ReqID::X509ProviderRemove;
    EXPECT_CALL(m_mock_certificate_cont, Remove(m_shm_obj.KeyHandleId, m_shm_obj.flag_1))
        .WillRepeatedly(Return(true));
    auto retVal = m_x509Handler->handleClientRequest(ipc_req);
    ASSERT_EQ(m_shm_obj.ErrorCode, CryptoErrc::kNoError);
    ASSERT_EQ(retVal, ipc::IPCReturnCode::NO_ERROR);
}
TEST_F(TestX509Provider, X509ProviderRemove_Failure)
{
    ara::crypto::ipc::IPCRequest ipc_req;
    ipc_req.reqId = ipc::ReqID::X509ProviderRemove;
    EXPECT_CALL(m_mock_certificate_cont, Remove(m_shm_obj.KeyHandleId, m_shm_obj.flag_1))
        .WillRepeatedly(
            Return(ByMove(core::Result<bool>::FromError(CryptoErrc::kUnreservedResource))));
    auto retVal = m_x509Handler->handleClientRequest(ipc_req);
    ASSERT_EQ(m_shm_obj.ErrorCode, CryptoErrc::kUnreservedResource);
    ASSERT_EQ(retVal, ipc::IPCReturnCode::NO_ERROR);
}

TEST_F(TestX509Provider, X509X509FindCertByDn)
{
    ara::crypto::ipc::IPCRequest ipc_req;
    ipc_req.reqId = ipc::ReqID::X509FindCertByDn;
    auto retVal = m_x509Handler->handleClientRequest(ipc_req);
    ASSERT_EQ(retVal, ipc::IPCReturnCode::NO_ERROR);
}
TEST_F(TestX509Provider, X509FindCertByKeyId)
{
    ara::crypto::ipc::IPCRequest ipc_req;
    ipc_req.reqId = ipc::ReqID::X509FindCertByKeyId;
    auto retVal = m_x509Handler->handleClientRequest(ipc_req);
    ASSERT_EQ(retVal, ipc::IPCReturnCode::NO_ERROR);
}

TEST_F(TestX509Provider, X509FindCertBySN_Success)
{
    ara::crypto::ipc::IPCRequest ipcReq;
    ipcReq.reqId = ipc::ReqID::X509FindCertBySN;
    EXPECT_CALL(m_mock_certificate_cont, FindCertBySn(testing::_, m_shm_obj.KeyHandleId));
    auto retVal = m_x509Handler->handleClientRequest(ipcReq);
    ASSERT_EQ(m_shm_obj.ErrorCode, CryptoErrc::kNoError);
    ASSERT_EQ(retVal, ipc::IPCReturnCode::NO_ERROR);
}
TEST_F(TestX509Provider, X509FindCertBySN_Failure)
{
    ara::crypto::ipc::IPCRequest ipcReq;
    ipcReq.reqId = ipc::ReqID::X509FindCertBySN;
    EXPECT_CALL(m_mock_certificate_cont, FindCertBySn(testing::_, m_shm_obj.KeyHandleId))
        .WillOnce(
            Return(ByMove(core::Result<void>::FromError(CryptoErrc::kIncompatibleArguments))));
    auto retVal = m_x509Handler->handleClientRequest(ipcReq);
    ASSERT_EQ(m_shm_obj.ErrorCode, CryptoErrc::kIncompatibleArguments);
    ASSERT_EQ(retVal, ipc::IPCReturnCode::NO_ERROR);
}

TEST_F(TestX509Provider, X509VerifyCertExpiredStatus)
{
    ara::crypto::ipc::IPCRequest ipc_req;
    ipc_req.reqId = ipc::ReqID::X509VerifyCert;
    EXPECT_CALL(m_mock_certificate_cont, VerifyCert)
        .WillRepeatedly(Return(ara::crypto::x509::Certificate::Status::kExpired));
    auto retVal = m_x509Handler->handleClientRequest(ipc_req);
    ASSERT_EQ(retVal, ipc::IPCReturnCode::NO_ERROR);
}

TEST_F(TestX509Provider, X509VerifyCertValidStatus)
{
    ara::crypto::ipc::IPCRequest ipc_req;
    ipc_req.reqId = ipc::ReqID::X509VerifyCert;
    EXPECT_CALL(m_mock_certificate_cont, VerifyCert)
        .WillRepeatedly(Return(ara::crypto::x509::Certificate::Status::kValid));
    auto retVal = m_x509Handler->handleClientRequest(ipc_req);
    ASSERT_EQ(retVal, ipc::IPCReturnCode::NO_ERROR);
}

TEST_F(TestX509Provider, X509VerifyCertkUnknownStatus)
{
    ara::crypto::ipc::IPCRequest ipc_req;
    ipc_req.reqId = ipc::ReqID::X509VerifyCert;
    EXPECT_CALL(m_mock_certificate_cont, VerifyCert)
        .WillRepeatedly(Return(ara::crypto::x509::Certificate::Status::kUnknown));
    auto retVal = m_x509Handler->handleClientRequest(ipc_req);
    ASSERT_EQ(retVal, ipc::IPCReturnCode::NO_ERROR);
}

TEST_F(TestX509Provider, X509VerifyCertInvalidStatus)
{
    ara::crypto::ipc::IPCRequest ipc_req;
    ipc_req.reqId = ipc::ReqID::X509VerifyCert;
    EXPECT_CALL(m_mock_certificate_cont, VerifyCert)
        .WillRepeatedly(Return(ara::crypto::x509::Certificate::Status::kInvalid));
    auto retVal = m_x509Handler->handleClientRequest(ipc_req);
    ASSERT_EQ(retVal, ipc::IPCReturnCode::NO_ERROR);
}
TEST_F(TestX509Provider, X509VerifyCertNoTrustStatus)
{
    ara::crypto::ipc::IPCRequest ipc_req;
    ipc_req.reqId = ipc::ReqID::X509VerifyCert;
    EXPECT_CALL(m_mock_certificate_cont, VerifyCert)
        .WillRepeatedly(Return(ara::crypto::x509::Certificate::Status::kNoTrust));
    auto retVal = m_x509Handler->handleClientRequest(ipc_req);
    ASSERT_EQ(retVal, ipc::IPCReturnCode::NO_ERROR);
}
TEST_F(TestX509Provider, X509VerifyCertFutureStatus)
{
    ara::crypto::ipc::IPCRequest ipc_req;
    ipc_req.reqId = ipc::ReqID::X509VerifyCert;
    EXPECT_CALL(m_mock_certificate_cont, VerifyCert)
        .WillRepeatedly(Return(ara::crypto::x509::Certificate::Status::kFuture));
    auto retVal = m_x509Handler->handleClientRequest(ipc_req);
    ASSERT_EQ(retVal, ipc::IPCReturnCode::NO_ERROR);
}
TEST_F(TestX509Provider, X509VerifyCerDefaultStatus)
{
    ara::crypto::ipc::IPCRequest ipc_req;
    ipc_req.reqId = ipc::ReqID::X509VerifyCert;
    EXPECT_CALL(m_mock_certificate_cont, VerifyCert)
        .WillRepeatedly(Return(static_cast<ara::crypto::x509::Certificate::Status>(6)));
    auto retVal = m_x509Handler->handleClientRequest(ipc_req);
    ASSERT_EQ(retVal, ipc::IPCReturnCode::NO_ERROR);
}

TEST_F(TestX509Provider, X509VerifyCert_Failure)
{
    ara::crypto::ipc::IPCRequest ipc_req;
    ipc_req.reqId = ipc::ReqID::X509VerifyCert;
    EXPECT_CALL(m_mock_certificate_cont, VerifyCert)
        .WillRepeatedly(
            Return(ByMove(core::Result<ara::crypto::x509::Certificate::Status>::FromError(
                CryptoErrc::kUnsupportedFormat))));
    auto retVal = m_x509Handler->handleClientRequest(ipc_req);
    ASSERT_EQ(m_shm_obj.ErrorCode, CryptoErrc::kUnsupportedFormat);
    ASSERT_EQ(retVal, ipc::IPCReturnCode::NO_ERROR);
}
TEST_F(TestX509Provider, X509ParseExtension_Success)
{
    ara::crypto::ipc::IPCRequest ipc_req;
    ipc_req.reqId = ipc::ReqID::X509ParseCertificateExtension;

    EXPECT_CALL(m_mock_certificate_cont, ParseCustomCertExtensions(testing::_, testing::_));

    auto retVal = m_x509Handler->handleClientRequest(ipc_req);
    ASSERT_EQ(m_shm_obj.ErrorCode, CryptoErrc::kNoError);
    ASSERT_EQ(retVal, ipc::IPCReturnCode::NO_ERROR);
}
TEST_F(TestX509Provider, X509ParseExtension_Failure)
{
    ara::crypto::ipc::IPCRequest ipc_req;
    ipc_req.reqId = ipc::ReqID::X509ParseCertificateExtension;
    EXPECT_CALL(m_mock_certificate_cont, ParseCustomCertExtensions)
        .WillRepeatedly(
            Return(ByMove(ara::core::Result<void>::FromError(CryptoErrc::kUnsupportedFormat))));
    auto retVal = m_x509Handler->handleClientRequest(ipc_req);
    ASSERT_EQ(m_shm_obj.ErrorCode, CryptoErrc::kUnsupportedFormat);
    ASSERT_EQ(retVal, ipc::IPCReturnCode::NO_ERROR);
}

} // namespace test
} // namespace daemon
} // namespace crypto
} // namespace ara
