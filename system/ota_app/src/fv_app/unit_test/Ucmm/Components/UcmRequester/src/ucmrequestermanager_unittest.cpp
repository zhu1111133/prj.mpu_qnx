#include "gtest/gtest.h"

#include "ucmrequestermanager.hpp"
#include "message_ucm.hpp"

namespace bosch
{
namespace bsw
{
namespace ucmm
{

using Proxy = ::ara::ucm::pkgmgr::proxy::PackageManagementProxy;
using swupdate::com::MsgId;

class UCMRequesterMgrTest : public ::testing::Test
{
protected:
    swupdate::log::Logger::Ptr logger{std::make_shared<swupdate::log::Logger>()};
    ComponentParameterRef paraRef{logger};

    void SetUp() override { resetStubs(); }
    void TearDown() override { resetStubs(); }

    void resetStubs()
    {
        bosch::bsw::ara::core::stubFutureSimulateTimeout() = false;
        Proxy::s_returnError = false;
        Proxy::s_outputErrorCode = ApplicationErrorsType::Ok;
        Proxy::s_getIdValue = "ucm1";
        Proxy::CurrentStatusField::s_alreadySubscribed = false;
        Proxy::CurrentStatusField::s_getReturnError = false;
        ProxyManager::s_availableReturnFalse = false;
    }

    std::unique_ptr<UCMRequesterMgr> makeMgr(UInt32 num = 1U)
    {
        auto event = std::make_shared<swupdate::com::Event>();
        return std::make_unique<UCMRequesterMgr>(paraRef, std::move(event), num);
    }

    void registerUcm(UCMRequesterMgr& mgr, const std::string& ucmId = "ucm1", InstanceId sid = 1U)
    {
        Proxy::s_getIdValue = ucmId;
        auto proxy = std::make_shared<Proxy>();
        mgr.available(sid, proxy);
    }
};

// ==================== Lifecycle ====================

TEST_F(UCMRequesterMgrTest, ConstructAndDestroy) { auto mgr = makeMgr(); SUCCEED(); }

TEST_F(UCMRequesterMgrTest, StartStop)
{
    auto mgr = makeMgr();
    mgr->start();
    mgr->stop();
    SUCCEED();
}

TEST_F(UCMRequesterMgrTest, DestructorHandlesStdException)
{
    auto mgr = makeMgr();
    swupdate::log::g_logThrowMode() = 1;
    mgr.reset();
    swupdate::log::g_logThrowMode() = 0;
    SUCCEED();
}

TEST_F(UCMRequesterMgrTest, DestructorHandlesUnknownException)
{
    auto mgr = makeMgr();
    swupdate::log::g_logThrowMode() = 2;
    mgr.reset();
    swupdate::log::g_logThrowMode() = 0;
    SUCCEED();
}

TEST_F(UCMRequesterMgrTest, StartWithRegisteredUcm)
{
    auto mgr = makeMgr();
    registerUcm(*mgr);
    mgr->startUcmRequesters();
    mgr->stopUcmRequesters();
    SUCCEED();
}

// ==================== available / unavailable / addUcm ====================

TEST_F(UCMRequesterMgrTest, Available_Success)
{
    auto mgr = makeMgr();
    auto proxy = std::make_shared<Proxy>();
    EXPECT_TRUE(mgr->available(1U, proxy));
}

TEST_F(UCMRequesterMgrTest, Available_GetIdTimeout)
{
    auto mgr = makeMgr();
    bosch::bsw::ara::core::stubFutureSimulateTimeout() = true;
    auto proxy = std::make_shared<Proxy>();
    EXPECT_FALSE(mgr->available(1U, proxy));
}

TEST_F(UCMRequesterMgrTest, Available_GetIdError)
{
    auto mgr = makeMgr();
    Proxy::s_returnError = true;
    auto proxy = std::make_shared<Proxy>();
    EXPECT_FALSE(mgr->available(1U, proxy));
}

TEST_F(UCMRequesterMgrTest, Available_AlreadySubscribed)
{
    auto mgr = makeMgr();
    Proxy::CurrentStatusField::s_alreadySubscribed = true;
    auto proxy = std::make_shared<Proxy>();
    EXPECT_TRUE(mgr->available(1U, proxy));
}

TEST_F(UCMRequesterMgrTest, AddUcm_ProxyNotAvailable)
{
    auto mgr = makeMgr();
    ProxyManager::s_availableReturnFalse = true;
    auto proxy = std::make_shared<Proxy>();
    EXPECT_FALSE(mgr->addUcm("ucm1", 1U, proxy));
}

TEST_F(UCMRequesterMgrTest, AddUcm_EventIdsExhausted)
{
    auto mgr = makeMgr(3U);
    registerUcm(*mgr, "ucm1", 1U);
    registerUcm(*mgr, "ucm2", 2U);
    registerUcm(*mgr, "ucm3", 3U);
    auto proxy = std::make_shared<Proxy>();
    EXPECT_TRUE(mgr->addUcm("ucm4", 4U, proxy));
}

TEST_F(UCMRequesterMgrTest, Unavailable_Found)
{
    auto mgr = makeMgr();
    registerUcm(*mgr);
    EXPECT_TRUE(mgr->unavailable(1U));
}

TEST_F(UCMRequesterMgrTest, Unavailable_NotFound)
{
    auto mgr = makeMgr();
    EXPECT_FALSE(mgr->unavailable(99U));
}

TEST_F(UCMRequesterMgrTest, Unavailable_SidMismatch)
{
    auto mgr = makeMgr();
    registerUcm(*mgr, "ucm1", 1U);
    EXPECT_FALSE(mgr->unavailable(2U));
}

TEST_F(UCMRequesterMgrTest, CurrentStatusReceived_ProxyExists)
{
    auto mgr = makeMgr();
    registerUcm(*mgr);
    mgr->CurrentStatusReceived("ucm1");
    SUCCEED();
}

TEST_F(UCMRequesterMgrTest, CurrentStatusReceived_ProxyNull)
{
    auto mgr = makeMgr();
    mgr->CurrentStatusReceived("unknown");
    SUCCEED();
}

// ==================== reqGetSwClusterInfo ====================

TEST_F(UCMRequesterMgrTest, GetSwClusterInfo_CastFail)
{
    auto mgr = makeMgr();
    swupdate::com::Message wrongMsg(MsgType::kError, MsgId::kPmGetSwClusterInfo, 1U);
    mgr->dispatch(MsgId::kPmGetSwClusterInfo, wrongMsg);
    SUCCEED();
}

TEST_F(UCMRequesterMgrTest, GetSwClusterInfo_WithUcm)
{
    auto mgr = makeMgr();
    registerUcm(*mgr);
    UcmGetSwClusterInfoReq msg;
    mgr->dispatch(MsgId::kPmGetSwClusterInfo, msg);
    SUCCEED();
}

TEST_F(UCMRequesterMgrTest, GetSwClusterInfo_Timeout)
{
    auto mgr = makeMgr();
    registerUcm(*mgr);
    bosch::bsw::ara::core::stubFutureSimulateTimeout() = true;
    UcmGetSwClusterInfoReq msg;
    mgr->dispatch(MsgId::kPmGetSwClusterInfo, msg);
    SUCCEED();
}

TEST_F(UCMRequesterMgrTest, GetSwClusterInfo_ErrorResult)
{
    auto mgr = makeMgr();
    registerUcm(*mgr);
    Proxy::s_returnError = true;
    UcmGetSwClusterInfoReq msg;
    mgr->dispatch(MsgId::kPmGetSwClusterInfo, msg);
    SUCCEED();
}

TEST_F(UCMRequesterMgrTest, GetSwClusterInfo_NoUcms)
{
    auto mgr = makeMgr();
    UcmGetSwClusterInfoReq msg;
    mgr->dispatch(MsgId::kPmGetSwClusterInfo, msg);
    SUCCEED();
}

TEST_F(UCMRequesterMgrTest, GetSwClusterInfo_ProxyNullInLoop)
{
    auto mgr = makeMgr();
    std::shared_ptr<Proxy> nullProxy{nullptr};
    mgr->addUcm("ucm1", 1U, nullProxy);
    UcmGetSwClusterInfoReq msg;
    mgr->dispatch(MsgId::kPmGetSwClusterInfo, msg);
    SUCCEED();
}

// ==================== reqGetSwClusterChangeInfo ====================

TEST_F(UCMRequesterMgrTest, GetSwClusterChangeInfo_CastFail)
{
    auto mgr = makeMgr();
    swupdate::com::Message wrongMsg(MsgType::kError, MsgId::kPmGetSwClusterChangeInfo, 1U);
    mgr->dispatch(MsgId::kPmGetSwClusterChangeInfo, wrongMsg);
    SUCCEED();
}

TEST_F(UCMRequesterMgrTest, GetSwClusterChangeInfo_ProxyNull)
{
    auto mgr = makeMgr();
    UcmGetSwClusterChangeInfoReq msg("unknown");
    mgr->dispatch(MsgId::kPmGetSwClusterChangeInfo, msg);
    SUCCEED();
}

TEST_F(UCMRequesterMgrTest, GetSwClusterChangeInfo_Timeout)
{
    auto mgr = makeMgr();
    registerUcm(*mgr);
    bosch::bsw::ara::core::stubFutureSimulateTimeout() = true;
    UcmGetSwClusterChangeInfoReq msg("ucm1");
    mgr->dispatch(MsgId::kPmGetSwClusterChangeInfo, msg);
    SUCCEED();
}

TEST_F(UCMRequesterMgrTest, GetSwClusterChangeInfo_Success)
{
    auto mgr = makeMgr();
    registerUcm(*mgr);
    UcmGetSwClusterChangeInfoReq msg("ucm1");
    mgr->dispatch(MsgId::kPmGetSwClusterChangeInfo, msg);
    SUCCEED();
}

TEST_F(UCMRequesterMgrTest, GetSwClusterChangeInfo_ErrorResult)
{
    auto mgr = makeMgr();
    registerUcm(*mgr);
    Proxy::s_returnError = true;
    UcmGetSwClusterChangeInfoReq msg("ucm1");
    mgr->dispatch(MsgId::kPmGetSwClusterChangeInfo, msg);
    SUCCEED();
}

// ==================== reqGetSwPackages ====================

TEST_F(UCMRequesterMgrTest, GetSwPackages_CastFail)
{
    auto mgr = makeMgr();
    swupdate::com::Message wrongMsg(MsgType::kError, MsgId::kPmGetSwPackages, 1U);
    mgr->dispatch(MsgId::kPmGetSwPackages, wrongMsg);
    SUCCEED();
}

TEST_F(UCMRequesterMgrTest, GetSwPackages_ProxyNull)
{
    auto mgr = makeMgr();
    UcmGetSwPackagesReq msg("unknown");
    mgr->dispatch(MsgId::kPmGetSwPackages, msg);
    SUCCEED();
}

TEST_F(UCMRequesterMgrTest, GetSwPackages_Timeout)
{
    auto mgr = makeMgr();
    registerUcm(*mgr);
    bosch::bsw::ara::core::stubFutureSimulateTimeout() = true;
    UcmGetSwPackagesReq msg("ucm1");
    mgr->dispatch(MsgId::kPmGetSwPackages, msg);
    SUCCEED();
}

TEST_F(UCMRequesterMgrTest, GetSwPackages_Success)
{
    auto mgr = makeMgr();
    registerUcm(*mgr);
    UcmGetSwPackagesReq msg("ucm1");
    mgr->dispatch(MsgId::kPmGetSwPackages, msg);
    SUCCEED();
}

TEST_F(UCMRequesterMgrTest, GetSwPackages_ErrorResult)
{
    auto mgr = makeMgr();
    registerUcm(*mgr);
    Proxy::s_returnError = true;
    UcmGetSwPackagesReq msg("ucm1");
    mgr->dispatch(MsgId::kPmGetSwPackages, msg);
    SUCCEED();
}

// ==================== Parallel dispatch methods ====================

#define TEST_PARALLEL_CAST_FAIL(Name, MsgIdVal) \
TEST_F(UCMRequesterMgrTest, Name##_Parallel_CastFail) { \
    auto mgr = makeMgr(); \
    registerUcm(*mgr); \
    swupdate::com::Message wrongMsg(MsgType::kError, MsgId::MsgIdVal, 1U); \
    mgr->dispatch(MsgId::MsgIdVal, wrongMsg); \
    SUCCEED(); \
}

#define TEST_PARALLEL_SUCCESS(Name, MsgIdVal, ReqType) \
TEST_F(UCMRequesterMgrTest, Name##_Parallel_Success) { \
    auto mgr = makeMgr(); \
    registerUcm(*mgr); \
    ReqType msg("ucm1"); \
    mgr->dispatch(MsgId::MsgIdVal, msg); \
    SUCCEED(); \
}

#define TEST_PARALLEL_EVENT_NOT_FOUND(Name, MsgIdVal, ReqType) \
TEST_F(UCMRequesterMgrTest, Name##_Parallel_EventNotFound) { \
    auto mgr = makeMgr(); \
    ReqType msg("unknown"); \
    mgr->dispatch(MsgId::MsgIdVal, msg); \
    SUCCEED(); \
}

TEST_PARALLEL_CAST_FAIL(TransferStart, kPmTransferStart)
TEST_PARALLEL_SUCCESS(TransferStart, kPmTransferStart, UcmTransferStartReq)
TEST_PARALLEL_EVENT_NOT_FOUND(TransferStart, kPmTransferStart, UcmTransferStartReq)

TEST_PARALLEL_CAST_FAIL(TransferData, kPmTransferData)
TEST_F(UCMRequesterMgrTest, TransferData_Parallel_Success)
{
    auto mgr = makeMgr();
    registerUcm(*mgr);
    UcmTransferDataReq msg("ucm1");
    mgr->dispatch(MsgId::kPmTransferData, msg);
    SUCCEED();
}
TEST_PARALLEL_EVENT_NOT_FOUND(TransferData, kPmTransferData, UcmTransferDataReq)

TEST_PARALLEL_CAST_FAIL(TransferExit, kPmTransferExit)
TEST_PARALLEL_SUCCESS(TransferExit, kPmTransferExit, UcmTransferExitReq)
TEST_PARALLEL_EVENT_NOT_FOUND(TransferExit, kPmTransferExit, UcmTransferExitReq)

TEST_PARALLEL_CAST_FAIL(ProcessSwPackage, kPmProcessSwPackage)
TEST_PARALLEL_SUCCESS(ProcessSwPackage, kPmProcessSwPackage, UcmProcessSwPackageReq)
TEST_PARALLEL_EVENT_NOT_FOUND(ProcessSwPackage, kPmProcessSwPackage, UcmProcessSwPackageReq)

TEST_PARALLEL_CAST_FAIL(Revert, kPmRevertProcessedSwPackages)
TEST_PARALLEL_SUCCESS(Revert, kPmRevertProcessedSwPackages, UcmRevertProcessedSwPackagesReq)
TEST_PARALLEL_EVENT_NOT_FOUND(Revert, kPmRevertProcessedSwPackages, UcmRevertProcessedSwPackagesReq)

TEST_PARALLEL_CAST_FAIL(Rollback, kPmRollback)
TEST_PARALLEL_SUCCESS(Rollback, kPmRollback, UcmRollbackReq)
TEST_PARALLEL_EVENT_NOT_FOUND(Rollback, kPmRollback, UcmRollbackReq)

TEST_PARALLEL_CAST_FAIL(Activate, kPmActivate)
TEST_PARALLEL_SUCCESS(Activate, kPmActivate, UcmActivateReq)
TEST_PARALLEL_EVENT_NOT_FOUND(Activate, kPmActivate, UcmActivateReq)

TEST_PARALLEL_CAST_FAIL(Finish, kPmFinish)
TEST_PARALLEL_SUCCESS(Finish, kPmFinish, UcmFinishReq)
TEST_PARALLEL_EVENT_NOT_FOUND(Finish, kPmFinish, UcmFinishReq)

// ==================== Serial dispatch methods ====================

#define TEST_SERIAL_CAST_FAIL(Name, MsgIdVal) \
TEST_F(UCMRequesterMgrTest, Name##_Serial_CastFail) { \
    auto mgr = makeMgr(); \
    mgr->setParallel(false); \
    swupdate::com::Message wrongMsg(MsgType::kError, MsgId::MsgIdVal, 1U); \
    mgr->dispatch(MsgId::MsgIdVal, wrongMsg); \
    SUCCEED(); \
}

#define TEST_SERIAL_PROXY_NULL(Name, MsgIdVal, ReqType) \
TEST_F(UCMRequesterMgrTest, Name##_Serial_ProxyNull) { \
    auto mgr = makeMgr(); \
    mgr->setParallel(false); \
    ReqType msg("unknown"); \
    mgr->dispatch(MsgId::MsgIdVal, msg); \
    SUCCEED(); \
}

#define TEST_SERIAL_TIMEOUT(Name, MsgIdVal, ReqType) \
TEST_F(UCMRequesterMgrTest, Name##_Serial_Timeout) { \
    auto mgr = makeMgr(); \
    mgr->setParallel(false); \
    registerUcm(*mgr); \
    bosch::bsw::ara::core::stubFutureSimulateTimeout() = true; \
    ReqType msg("ucm1"); \
    mgr->dispatch(MsgId::MsgIdVal, msg); \
    SUCCEED(); \
}

#define TEST_SERIAL_SUCCESS(Name, MsgIdVal, ReqType) \
TEST_F(UCMRequesterMgrTest, Name##_Serial_Success) { \
    auto mgr = makeMgr(); \
    mgr->setParallel(false); \
    registerUcm(*mgr); \
    ReqType msg("ucm1"); \
    mgr->dispatch(MsgId::MsgIdVal, msg); \
    SUCCEED(); \
}

#define TEST_SERIAL_OUTPUT_ERROR(Name, MsgIdVal, ReqType) \
TEST_F(UCMRequesterMgrTest, Name##_Serial_OutputError) { \
    auto mgr = makeMgr(); \
    mgr->setParallel(false); \
    registerUcm(*mgr); \
    Proxy::s_outputErrorCode = ApplicationErrorsType::Failed; \
    ReqType msg("ucm1"); \
    mgr->dispatch(MsgId::MsgIdVal, msg); \
    SUCCEED(); \
}

#define TEST_SERIAL_ERROR_RESULT(Name, MsgIdVal, ReqType) \
TEST_F(UCMRequesterMgrTest, Name##_Serial_ErrorResult) { \
    auto mgr = makeMgr(); \
    mgr->setParallel(false); \
    registerUcm(*mgr); \
    Proxy::s_returnError = true; \
    ReqType msg("ucm1"); \
    mgr->dispatch(MsgId::MsgIdVal, msg); \
    SUCCEED(); \
}

// TransferStart serial
TEST_SERIAL_CAST_FAIL(TransferStart, kPmTransferStart)
TEST_SERIAL_PROXY_NULL(TransferStart, kPmTransferStart, UcmTransferStartReq)
TEST_SERIAL_TIMEOUT(TransferStart, kPmTransferStart, UcmTransferStartReq)
TEST_SERIAL_SUCCESS(TransferStart, kPmTransferStart, UcmTransferStartReq)
TEST_SERIAL_ERROR_RESULT(TransferStart, kPmTransferStart, UcmTransferStartReq)

// TransferData serial
TEST_SERIAL_CAST_FAIL(TransferData, kPmTransferData)
TEST_F(UCMRequesterMgrTest, TransferData_Serial_ProxyNull)
{
    auto mgr = makeMgr();
    mgr->setParallel(false);
    UcmTransferDataReq msg("unknown");
    mgr->dispatch(MsgId::kPmTransferData, msg);
    SUCCEED();
}
TEST_SERIAL_TIMEOUT(TransferData, kPmTransferData, UcmTransferDataReq)
TEST_F(UCMRequesterMgrTest, TransferData_Serial_Success)
{
    auto mgr = makeMgr();
    mgr->setParallel(false);
    registerUcm(*mgr);
    UcmTransferDataReq msg("ucm1");
    mgr->dispatch(MsgId::kPmTransferData, msg);
    SUCCEED();
}
TEST_SERIAL_OUTPUT_ERROR(TransferData, kPmTransferData, UcmTransferDataReq)
TEST_SERIAL_ERROR_RESULT(TransferData, kPmTransferData, UcmTransferDataReq)

// TransferExit serial
TEST_SERIAL_CAST_FAIL(TransferExit, kPmTransferExit)
TEST_SERIAL_PROXY_NULL(TransferExit, kPmTransferExit, UcmTransferExitReq)
TEST_SERIAL_TIMEOUT(TransferExit, kPmTransferExit, UcmTransferExitReq)
TEST_SERIAL_SUCCESS(TransferExit, kPmTransferExit, UcmTransferExitReq)
TEST_SERIAL_OUTPUT_ERROR(TransferExit, kPmTransferExit, UcmTransferExitReq)
TEST_SERIAL_ERROR_RESULT(TransferExit, kPmTransferExit, UcmTransferExitReq)

// ProcessSwPackage serial
TEST_SERIAL_CAST_FAIL(ProcessSwPackage, kPmProcessSwPackage)
TEST_SERIAL_PROXY_NULL(ProcessSwPackage, kPmProcessSwPackage, UcmProcessSwPackageReq)
TEST_SERIAL_TIMEOUT(ProcessSwPackage, kPmProcessSwPackage, UcmProcessSwPackageReq)
TEST_SERIAL_SUCCESS(ProcessSwPackage, kPmProcessSwPackage, UcmProcessSwPackageReq)
TEST_SERIAL_OUTPUT_ERROR(ProcessSwPackage, kPmProcessSwPackage, UcmProcessSwPackageReq)
TEST_SERIAL_ERROR_RESULT(ProcessSwPackage, kPmProcessSwPackage, UcmProcessSwPackageReq)

// RevertProcessedSwPackages serial
TEST_SERIAL_CAST_FAIL(Revert, kPmRevertProcessedSwPackages)
TEST_SERIAL_PROXY_NULL(Revert, kPmRevertProcessedSwPackages, UcmRevertProcessedSwPackagesReq)
TEST_SERIAL_TIMEOUT(Revert, kPmRevertProcessedSwPackages, UcmRevertProcessedSwPackagesReq)
TEST_SERIAL_SUCCESS(Revert, kPmRevertProcessedSwPackages, UcmRevertProcessedSwPackagesReq)
TEST_SERIAL_OUTPUT_ERROR(Revert, kPmRevertProcessedSwPackages, UcmRevertProcessedSwPackagesReq)
TEST_SERIAL_ERROR_RESULT(Revert, kPmRevertProcessedSwPackages, UcmRevertProcessedSwPackagesReq)

// Rollback serial
TEST_SERIAL_CAST_FAIL(Rollback, kPmRollback)
TEST_SERIAL_PROXY_NULL(Rollback, kPmRollback, UcmRollbackReq)
TEST_SERIAL_TIMEOUT(Rollback, kPmRollback, UcmRollbackReq)
TEST_SERIAL_SUCCESS(Rollback, kPmRollback, UcmRollbackReq)
TEST_SERIAL_OUTPUT_ERROR(Rollback, kPmRollback, UcmRollbackReq)
TEST_SERIAL_ERROR_RESULT(Rollback, kPmRollback, UcmRollbackReq)

// Activate serial
TEST_SERIAL_CAST_FAIL(Activate, kPmActivate)
TEST_SERIAL_PROXY_NULL(Activate, kPmActivate, UcmActivateReq)
TEST_SERIAL_TIMEOUT(Activate, kPmActivate, UcmActivateReq)
TEST_SERIAL_SUCCESS(Activate, kPmActivate, UcmActivateReq)
TEST_SERIAL_OUTPUT_ERROR(Activate, kPmActivate, UcmActivateReq)
TEST_SERIAL_ERROR_RESULT(Activate, kPmActivate, UcmActivateReq)

// Finish serial
TEST_SERIAL_CAST_FAIL(Finish, kPmFinish)
TEST_SERIAL_PROXY_NULL(Finish, kPmFinish, UcmFinishReq)
TEST_SERIAL_TIMEOUT(Finish, kPmFinish, UcmFinishReq)
TEST_SERIAL_SUCCESS(Finish, kPmFinish, UcmFinishReq)
TEST_SERIAL_OUTPUT_ERROR(Finish, kPmFinish, UcmFinishReq)
TEST_SERIAL_ERROR_RESULT(Finish, kPmFinish, UcmFinishReq)

// ==================== reqDeleteTransfer ====================

TEST_F(UCMRequesterMgrTest, DeleteTransfer_CastFail)
{
    auto mgr = makeMgr();
    swupdate::com::Message wrongMsg(MsgType::kError, MsgId::kPmDeleteTransfer, 1U);
    mgr->dispatch(MsgId::kPmDeleteTransfer, wrongMsg);
    SUCCEED();
}

TEST_F(UCMRequesterMgrTest, DeleteTransfer_ProxyNull)
{
    auto mgr = makeMgr();
    UcmDeleteTransferReq msg("unknown");
    mgr->dispatch(MsgId::kPmDeleteTransfer, msg);
    SUCCEED();
}

TEST_F(UCMRequesterMgrTest, DeleteTransfer_Timeout)
{
    auto mgr = makeMgr();
    registerUcm(*mgr);
    bosch::bsw::ara::core::stubFutureSimulateTimeout() = true;
    UcmDeleteTransferReq msg("ucm1");
    mgr->dispatch(MsgId::kPmDeleteTransfer, msg);
    SUCCEED();
}

TEST_F(UCMRequesterMgrTest, DeleteTransfer_Success)
{
    auto mgr = makeMgr();
    registerUcm(*mgr);
    UcmDeleteTransferReq msg("ucm1");
    mgr->dispatch(MsgId::kPmDeleteTransfer, msg);
    SUCCEED();
}

TEST_F(UCMRequesterMgrTest, DeleteTransfer_OutputError)
{
    auto mgr = makeMgr();
    registerUcm(*mgr);
    Proxy::s_outputErrorCode = ApplicationErrorsType::Failed;
    UcmDeleteTransferReq msg("ucm1");
    mgr->dispatch(MsgId::kPmDeleteTransfer, msg);
    SUCCEED();
}

TEST_F(UCMRequesterMgrTest, DeleteTransfer_ErrorResult)
{
    auto mgr = makeMgr();
    registerUcm(*mgr);
    Proxy::s_returnError = true;
    UcmDeleteTransferReq msg("ucm1");
    mgr->dispatch(MsgId::kPmDeleteTransfer, msg);
    SUCCEED();
}

// ==================== reqGetSwProcessProgress ====================

TEST_F(UCMRequesterMgrTest, GetSwProcessProgress_CastFail)
{
    auto mgr = makeMgr();
    swupdate::com::Message wrongMsg(MsgType::kError, MsgId::kPmGetSwProcessProgress, 1U);
    mgr->dispatch(MsgId::kPmGetSwProcessProgress, wrongMsg);
    SUCCEED();
}

TEST_F(UCMRequesterMgrTest, GetSwProcessProgress_ProxyNull)
{
    auto mgr = makeMgr();
    UcmGetSwProcessProgressReq msg("unknown");
    mgr->dispatch(MsgId::kPmGetSwProcessProgress, msg);
    SUCCEED();
}

TEST_F(UCMRequesterMgrTest, GetSwProcessProgress_Timeout)
{
    auto mgr = makeMgr();
    registerUcm(*mgr);
    bosch::bsw::ara::core::stubFutureSimulateTimeout() = true;
    UcmGetSwProcessProgressReq msg("ucm1");
    mgr->dispatch(MsgId::kPmGetSwProcessProgress, msg);
    SUCCEED();
}

TEST_F(UCMRequesterMgrTest, GetSwProcessProgress_Success)
{
    auto mgr = makeMgr();
    registerUcm(*mgr);
    UcmGetSwProcessProgressReq msg("ucm1");
    mgr->dispatch(MsgId::kPmGetSwProcessProgress, msg);
    SUCCEED();
}

TEST_F(UCMRequesterMgrTest, GetSwProcessProgress_ErrorResult)
{
    auto mgr = makeMgr();
    registerUcm(*mgr);
    Proxy::s_returnError = true;
    UcmGetSwProcessProgressReq msg("ucm1");
    mgr->dispatch(MsgId::kPmGetSwProcessProgress, msg);
    SUCCEED();
}

// ==================== reqCancel ====================

TEST_F(UCMRequesterMgrTest, Cancel_CastFail)
{
    auto mgr = makeMgr();
    swupdate::com::Message wrongMsg(MsgType::kError, MsgId::kPmCancel, 1U);
    mgr->dispatch(MsgId::kPmCancel, wrongMsg);
    SUCCEED();
}

TEST_F(UCMRequesterMgrTest, Cancel_ProxyNull)
{
    auto mgr = makeMgr();
    UcmCancelReq msg("unknown");
    mgr->dispatch(MsgId::kPmCancel, msg);
    SUCCEED();
}

TEST_F(UCMRequesterMgrTest, Cancel_Timeout)
{
    auto mgr = makeMgr();
    registerUcm(*mgr);
    bosch::bsw::ara::core::stubFutureSimulateTimeout() = true;
    UcmCancelReq msg("ucm1");
    mgr->dispatch(MsgId::kPmCancel, msg);
    SUCCEED();
}

TEST_F(UCMRequesterMgrTest, Cancel_Success)
{
    auto mgr = makeMgr();
    registerUcm(*mgr);
    UcmCancelReq msg("ucm1");
    mgr->dispatch(MsgId::kPmCancel, msg);
    SUCCEED();
}

TEST_F(UCMRequesterMgrTest, Cancel_OutputError)
{
    auto mgr = makeMgr();
    registerUcm(*mgr);
    Proxy::s_outputErrorCode = ApplicationErrorsType::Failed;
    UcmCancelReq msg("ucm1");
    mgr->dispatch(MsgId::kPmCancel, msg);
    SUCCEED();
}

TEST_F(UCMRequesterMgrTest, Cancel_ErrorResult)
{
    auto mgr = makeMgr();
    registerUcm(*mgr);
    Proxy::s_returnError = true;
    UcmCancelReq msg("ucm1");
    mgr->dispatch(MsgId::kPmCancel, msg);
    SUCCEED();
}

// ==================== reqGetHistory ====================

TEST_F(UCMRequesterMgrTest, GetHistory_CastFail)
{
    auto mgr = makeMgr();
    swupdate::com::Message wrongMsg(MsgType::kError, MsgId::kPmGetHistory, 1U);
    mgr->dispatch(MsgId::kPmGetHistory, wrongMsg);
    SUCCEED();
}

TEST_F(UCMRequesterMgrTest, GetHistory_EmptyUcmList_NoUcmsRegistered)
{
    auto mgr = makeMgr();
    UcmGetHistoryReq msg;
    mgr->dispatch(MsgId::kPmGetHistory, msg);
    SUCCEED();
}

TEST_F(UCMRequesterMgrTest, GetHistory_EmptyUcmList_WithUcms)
{
    auto mgr = makeMgr();
    registerUcm(*mgr);
    UcmGetHistoryReq msg;
    mgr->dispatch(MsgId::kPmGetHistory, msg);
    SUCCEED();
}

TEST_F(UCMRequesterMgrTest, GetHistory_SpecificUcm_Success)
{
    auto mgr = makeMgr();
    registerUcm(*mgr);
    UcmGetHistoryReq msg(UcmIdList{"ucm1"});
    mgr->dispatch(MsgId::kPmGetHistory, msg);
    SUCCEED();
}

TEST_F(UCMRequesterMgrTest, GetHistory_SpecificUcm_ProxyNull)
{
    auto mgr = makeMgr();
    UcmGetHistoryReq msg(UcmIdList{"unknown"});
    mgr->dispatch(MsgId::kPmGetHistory, msg);
    SUCCEED();
}

TEST_F(UCMRequesterMgrTest, GetHistory_Timeout)
{
    auto mgr = makeMgr();
    registerUcm(*mgr);
    bosch::bsw::ara::core::stubFutureSimulateTimeout() = true;
    UcmGetHistoryReq msg(UcmIdList{"ucm1"});
    mgr->dispatch(MsgId::kPmGetHistory, msg);
    SUCCEED();
}

TEST_F(UCMRequesterMgrTest, GetHistory_ErrorResult)
{
    auto mgr = makeMgr();
    registerUcm(*mgr);
    Proxy::s_returnError = true;
    UcmGetHistoryReq msg(UcmIdList{"ucm1"});
    mgr->dispatch(MsgId::kPmGetHistory, msg);
    SUCCEED();
}

// ==================== reqGetUpgradeResult ====================

TEST_F(UCMRequesterMgrTest, GetUpgradeResult_CastFail)
{
    auto mgr = makeMgr();
    swupdate::com::Message wrongMsg(MsgType::kError, MsgId::kPmGetUpgradeResult, 1U);
    mgr->dispatch(MsgId::kPmGetUpgradeResult, wrongMsg);
    SUCCEED();
}

TEST_F(UCMRequesterMgrTest, GetUpgradeResult_EmptyList_NoUcms)
{
    auto mgr = makeMgr();
    UcmGetUpgradeResultReq msg;
    mgr->dispatch(MsgId::kPmGetUpgradeResult, msg);
    SUCCEED();
}

TEST_F(UCMRequesterMgrTest, GetUpgradeResult_EmptyList_WithUcms)
{
    auto mgr = makeMgr();
    registerUcm(*mgr);
    UcmGetUpgradeResultReq msg;
    mgr->dispatch(MsgId::kPmGetUpgradeResult, msg);
    SUCCEED();
}

TEST_F(UCMRequesterMgrTest, GetUpgradeResult_Success)
{
    auto mgr = makeMgr();
    registerUcm(*mgr);
    UcmGetUpgradeResultReq msg(UcmIdList{"ucm1"});
    mgr->dispatch(MsgId::kPmGetUpgradeResult, msg);
    SUCCEED();
}

TEST_F(UCMRequesterMgrTest, GetUpgradeResult_ProxyNull)
{
    auto mgr = makeMgr();
    UcmGetUpgradeResultReq msg(UcmIdList{"unknown"});
    mgr->dispatch(MsgId::kPmGetUpgradeResult, msg);
    SUCCEED();
}

TEST_F(UCMRequesterMgrTest, GetUpgradeResult_Timeout)
{
    auto mgr = makeMgr();
    registerUcm(*mgr);
    bosch::bsw::ara::core::stubFutureSimulateTimeout() = true;
    UcmGetUpgradeResultReq msg(UcmIdList{"ucm1"});
    mgr->dispatch(MsgId::kPmGetUpgradeResult, msg);
    SUCCEED();
}

TEST_F(UCMRequesterMgrTest, GetUpgradeResult_CurrentStatusError)
{
    auto mgr = makeMgr();
    registerUcm(*mgr);
    Proxy::CurrentStatusField::s_getReturnError = true;
    UcmGetUpgradeResultReq msg(UcmIdList{"ucm1"});
    mgr->dispatch(MsgId::kPmGetUpgradeResult, msg);
    SUCCEED();
}

// ==================== getUcm / getUcmIdList / getUcmEvent ====================

TEST_F(UCMRequesterMgrTest, GetUcm_Found)
{
    auto mgr = makeMgr();
    registerUcm(*mgr);
    EXPECT_NE(nullptr, mgr->getUcm("ucm1"));
}

TEST_F(UCMRequesterMgrTest, GetUcm_NotFound)
{
    auto mgr = makeMgr();
    EXPECT_EQ(nullptr, mgr->getUcm("nonexistent"));
}

TEST_F(UCMRequesterMgrTest, GetUcmIdList_Empty)
{
    auto mgr = makeMgr();
    auto list = mgr->getUcmIdList();
    EXPECT_TRUE(list->empty());
}

TEST_F(UCMRequesterMgrTest, GetUcmIdList_WithUcm)
{
    auto mgr = makeMgr();
    registerUcm(*mgr);
    auto list = mgr->getUcmIdList();
    EXPECT_EQ(1U, list->size());
}

TEST_F(UCMRequesterMgrTest, DeleteUcmUnknownReturnsFalse)
{
    auto mgr = makeMgr();
    EXPECT_FALSE(mgr->deleteUcm("unknown_ucm_id"));
}

}  // namespace ucmm
}  // namespace bsw
}  // namespace bosch
