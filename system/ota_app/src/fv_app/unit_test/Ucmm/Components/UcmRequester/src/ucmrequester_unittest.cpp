#include "gtest/gtest.h"

#include "ucmrequester.hpp"
#include "message_ucm.hpp"

namespace bosch
{
namespace bsw
{
namespace ucmm
{

using Proxy = ::ara::ucm::pkgmgr::proxy::PackageManagementProxy;

class UCMRequesterTest : public ::testing::Test
{
protected:
    swupdate::log::Logger::Ptr logger{std::make_shared<swupdate::log::Logger>()};
    ComponentParameterRef paraRef{logger};

    void SetUp() override
    {
        resetStubs();
    }

    void TearDown() override
    {
        resetStubs();
    }

    void resetStubs()
    {
        bosch::bsw::ara::core::stubFutureSimulateTimeout() = false;
        Proxy::s_returnError = false;
        Proxy::s_outputErrorCode = ApplicationErrorsType::Ok;
    }

    std::unique_ptr<UCMRequester> makeRequester(std::shared_ptr<Proxy> proxy = std::make_shared<Proxy>())
    {
        auto event = std::make_shared<swupdate::com::Event>();
        return std::make_unique<UCMRequester>(paraRef, std::move(event), "ucm1", 1U, std::move(proxy));
    }

    std::unique_ptr<UCMRequester> makeRequesterNullProxy()
    {
        auto event = std::make_shared<swupdate::com::Event>();
        return std::make_unique<UCMRequester>(paraRef, std::move(event), "ucm1", 1U, nullptr);
    }
};

TEST_F(UCMRequesterTest, ConstructStartStopDestroy)
{
    auto req = makeRequester();
    req->start();
    req->stop();
    req.reset();
    SUCCEED();
}

TEST_F(UCMRequesterTest, DestructorDoesNotCrash)
{
    { auto req = makeRequester(); }
    SUCCEED();
}

TEST_F(UCMRequesterTest, NullProxyConstructAndDestroy)
{
    auto req = makeRequesterNullProxy();
    req->start();
    req->stop();
    req.reset();
    SUCCEED();
}

TEST_F(UCMRequesterTest, DestructorHandlesStdException)
{
    auto req = makeRequester();
    swupdate::log::g_logThrowMode() = 1;
    req.reset();
    swupdate::log::g_logThrowMode() = 0;
    SUCCEED();
}

TEST_F(UCMRequesterTest, DestructorHandlesUnknownException)
{
    auto req = makeRequester();
    swupdate::log::g_logThrowMode() = 2;
    req.reset();
    swupdate::log::g_logThrowMode() = 0;
    SUCCEED();
}

// ==================== reqTransferStart ====================

TEST_F(UCMRequesterTest, TransferStart_CastFail)
{
    auto req = makeRequester();
    req->start();
    swupdate::com::Message wrongMsg(swupdate::com::MsgType::kError, swupdate::com::MsgId::kPmTransferStart, 1U);
    req->dispatch(swupdate::com::MsgId::kPmTransferStart, wrongMsg);
    SUCCEED();
}

TEST_F(UCMRequesterTest, TransferStart_NullProxy)
{
    auto req = makeRequesterNullProxy();
    req->start();
    UcmTransferStartReq msg("ucm1", 1024U);
    req->dispatch(swupdate::com::MsgId::kPmTransferStart, msg);
    SUCCEED();
}

TEST_F(UCMRequesterTest, TransferStart_Timeout)
{
    auto req = makeRequester();
    req->start();
    bosch::bsw::ara::core::stubFutureSimulateTimeout() = true;
    UcmTransferStartReq msg("ucm1", 1024U);
    req->dispatch(swupdate::com::MsgId::kPmTransferStart, msg);
    SUCCEED();
}

TEST_F(UCMRequesterTest, TransferStart_Success)
{
    auto req = makeRequester();
    req->start();
    UcmTransferStartReq msg("ucm1", 1024U);
    req->dispatch(swupdate::com::MsgId::kPmTransferStart, msg);
    SUCCEED();
}

TEST_F(UCMRequesterTest, TransferStart_ErrorResult)
{
    auto req = makeRequester();
    req->start();
    Proxy::s_returnError = true;
    UcmTransferStartReq msg("ucm1", 1024U);
    req->dispatch(swupdate::com::MsgId::kPmTransferStart, msg);
    SUCCEED();
}

// ==================== reqTransferData ====================

TEST_F(UCMRequesterTest, TransferData_CastFail)
{
    auto req = makeRequester();
    req->start();
    swupdate::com::Message wrongMsg(swupdate::com::MsgType::kError, swupdate::com::MsgId::kPmTransferData, 1U);
    req->dispatch(swupdate::com::MsgId::kPmTransferData, wrongMsg);
    SUCCEED();
}

TEST_F(UCMRequesterTest, TransferData_NullProxy)
{
    auto req = makeRequesterNullProxy();
    req->start();
    UcmTransferDataReq msg("ucm1");
    req->dispatch(swupdate::com::MsgId::kPmTransferData, msg);
    SUCCEED();
}

TEST_F(UCMRequesterTest, TransferData_Timeout)
{
    auto req = makeRequester();
    req->start();
    bosch::bsw::ara::core::stubFutureSimulateTimeout() = true;
    UcmTransferDataReq msg("ucm1");
    req->dispatch(swupdate::com::MsgId::kPmTransferData, msg);
    SUCCEED();
}

TEST_F(UCMRequesterTest, TransferData_Success)
{
    auto req = makeRequester();
    req->start();
    UcmTransferDataReq msg("ucm1");
    req->dispatch(swupdate::com::MsgId::kPmTransferData, msg);
    SUCCEED();
}

TEST_F(UCMRequesterTest, TransferData_OutputError)
{
    auto req = makeRequester();
    req->start();
    Proxy::s_outputErrorCode = ApplicationErrorsType::Failed;
    UcmTransferDataReq msg("ucm1");
    req->dispatch(swupdate::com::MsgId::kPmTransferData, msg);
    SUCCEED();
}

TEST_F(UCMRequesterTest, TransferData_ErrorResult)
{
    auto req = makeRequester();
    req->start();
    Proxy::s_returnError = true;
    UcmTransferDataReq msg("ucm1");
    req->dispatch(swupdate::com::MsgId::kPmTransferData, msg);
    SUCCEED();
}

// ==================== reqTransferExit ====================

TEST_F(UCMRequesterTest, TransferExit_CastFail)
{
    auto req = makeRequester();
    req->start();
    swupdate::com::Message wrongMsg(swupdate::com::MsgType::kError, swupdate::com::MsgId::kPmTransferExit, 1U);
    req->dispatch(swupdate::com::MsgId::kPmTransferExit, wrongMsg);
    SUCCEED();
}

TEST_F(UCMRequesterTest, TransferExit_NullProxy)
{
    auto req = makeRequesterNullProxy();
    req->start();
    UcmTransferExitReq msg("ucm1");
    req->dispatch(swupdate::com::MsgId::kPmTransferExit, msg);
    SUCCEED();
}

TEST_F(UCMRequesterTest, TransferExit_Timeout)
{
    auto req = makeRequester();
    req->start();
    bosch::bsw::ara::core::stubFutureSimulateTimeout() = true;
    UcmTransferExitReq msg("ucm1");
    req->dispatch(swupdate::com::MsgId::kPmTransferExit, msg);
    SUCCEED();
}

TEST_F(UCMRequesterTest, TransferExit_Success)
{
    auto req = makeRequester();
    req->start();
    UcmTransferExitReq msg("ucm1");
    req->dispatch(swupdate::com::MsgId::kPmTransferExit, msg);
    SUCCEED();
}

TEST_F(UCMRequesterTest, TransferExit_OutputError)
{
    auto req = makeRequester();
    req->start();
    Proxy::s_outputErrorCode = ApplicationErrorsType::Failed;
    UcmTransferExitReq msg("ucm1");
    req->dispatch(swupdate::com::MsgId::kPmTransferExit, msg);
    SUCCEED();
}

TEST_F(UCMRequesterTest, TransferExit_ErrorResult)
{
    auto req = makeRequester();
    req->start();
    Proxy::s_returnError = true;
    UcmTransferExitReq msg("ucm1");
    req->dispatch(swupdate::com::MsgId::kPmTransferExit, msg);
    SUCCEED();
}

// ==================== reqProcessSwPackage ====================

TEST_F(UCMRequesterTest, ProcessSwPackage_CastFail)
{
    auto req = makeRequester();
    req->start();
    swupdate::com::Message wrongMsg(swupdate::com::MsgType::kError, swupdate::com::MsgId::kPmProcessSwPackage, 1U);
    req->dispatch(swupdate::com::MsgId::kPmProcessSwPackage, wrongMsg);
    SUCCEED();
}

TEST_F(UCMRequesterTest, ProcessSwPackage_NullProxy)
{
    auto req = makeRequesterNullProxy();
    req->start();
    UcmProcessSwPackageReq msg("ucm1");
    req->dispatch(swupdate::com::MsgId::kPmProcessSwPackage, msg);
    SUCCEED();
}

TEST_F(UCMRequesterTest, ProcessSwPackage_Timeout)
{
    auto req = makeRequester();
    req->start();
    bosch::bsw::ara::core::stubFutureSimulateTimeout() = true;
    UcmProcessSwPackageReq msg("ucm1");
    req->dispatch(swupdate::com::MsgId::kPmProcessSwPackage, msg);
    SUCCEED();
}

TEST_F(UCMRequesterTest, ProcessSwPackage_Success)
{
    auto req = makeRequester();
    req->start();
    UcmProcessSwPackageReq msg("ucm1");
    req->dispatch(swupdate::com::MsgId::kPmProcessSwPackage, msg);
    SUCCEED();
}

TEST_F(UCMRequesterTest, ProcessSwPackage_OutputError)
{
    auto req = makeRequester();
    req->start();
    Proxy::s_outputErrorCode = ApplicationErrorsType::Failed;
    UcmProcessSwPackageReq msg("ucm1");
    req->dispatch(swupdate::com::MsgId::kPmProcessSwPackage, msg);
    SUCCEED();
}

TEST_F(UCMRequesterTest, ProcessSwPackage_ErrorResult)
{
    auto req = makeRequester();
    req->start();
    Proxy::s_returnError = true;
    UcmProcessSwPackageReq msg("ucm1");
    req->dispatch(swupdate::com::MsgId::kPmProcessSwPackage, msg);
    SUCCEED();
}

// ==================== reqRevertProcessedSwPackages ====================

TEST_F(UCMRequesterTest, Revert_CastFail)
{
    auto req = makeRequester();
    req->start();
    swupdate::com::Message wrongMsg(swupdate::com::MsgType::kError, swupdate::com::MsgId::kPmRevertProcessedSwPackages, 1U);
    req->dispatch(swupdate::com::MsgId::kPmRevertProcessedSwPackages, wrongMsg);
    SUCCEED();
}

TEST_F(UCMRequesterTest, Revert_NullProxy)
{
    auto req = makeRequesterNullProxy();
    req->start();
    UcmRevertProcessedSwPackagesReq msg("ucm1");
    req->dispatch(swupdate::com::MsgId::kPmRevertProcessedSwPackages, msg);
    SUCCEED();
}

TEST_F(UCMRequesterTest, Revert_Timeout)
{
    auto req = makeRequester();
    req->start();
    bosch::bsw::ara::core::stubFutureSimulateTimeout() = true;
    UcmRevertProcessedSwPackagesReq msg("ucm1");
    req->dispatch(swupdate::com::MsgId::kPmRevertProcessedSwPackages, msg);
    SUCCEED();
}

TEST_F(UCMRequesterTest, Revert_Success)
{
    auto req = makeRequester();
    req->start();
    UcmRevertProcessedSwPackagesReq msg("ucm1");
    req->dispatch(swupdate::com::MsgId::kPmRevertProcessedSwPackages, msg);
    SUCCEED();
}

TEST_F(UCMRequesterTest, Revert_OutputError)
{
    auto req = makeRequester();
    req->start();
    Proxy::s_outputErrorCode = ApplicationErrorsType::Failed;
    UcmRevertProcessedSwPackagesReq msg("ucm1");
    req->dispatch(swupdate::com::MsgId::kPmRevertProcessedSwPackages, msg);
    SUCCEED();
}

TEST_F(UCMRequesterTest, Revert_ErrorResult)
{
    auto req = makeRequester();
    req->start();
    Proxy::s_returnError = true;
    UcmRevertProcessedSwPackagesReq msg("ucm1");
    req->dispatch(swupdate::com::MsgId::kPmRevertProcessedSwPackages, msg);
    SUCCEED();
}

// ==================== reqRollback ====================

TEST_F(UCMRequesterTest, Rollback_CastFail)
{
    auto req = makeRequester();
    req->start();
    swupdate::com::Message wrongMsg(swupdate::com::MsgType::kError, swupdate::com::MsgId::kPmRollback, 1U);
    req->dispatch(swupdate::com::MsgId::kPmRollback, wrongMsg);
    SUCCEED();
}

TEST_F(UCMRequesterTest, Rollback_NullProxy)
{
    auto req = makeRequesterNullProxy();
    req->start();
    UcmRollbackReq msg("ucm1");
    req->dispatch(swupdate::com::MsgId::kPmRollback, msg);
    SUCCEED();
}

TEST_F(UCMRequesterTest, Rollback_Timeout)
{
    auto req = makeRequester();
    req->start();
    bosch::bsw::ara::core::stubFutureSimulateTimeout() = true;
    UcmRollbackReq msg("ucm1");
    req->dispatch(swupdate::com::MsgId::kPmRollback, msg);
    SUCCEED();
}

TEST_F(UCMRequesterTest, Rollback_Success)
{
    auto req = makeRequester();
    req->start();
    UcmRollbackReq msg("ucm1");
    req->dispatch(swupdate::com::MsgId::kPmRollback, msg);
    SUCCEED();
}

TEST_F(UCMRequesterTest, Rollback_OutputError)
{
    auto req = makeRequester();
    req->start();
    Proxy::s_outputErrorCode = ApplicationErrorsType::Failed;
    UcmRollbackReq msg("ucm1");
    req->dispatch(swupdate::com::MsgId::kPmRollback, msg);
    SUCCEED();
}

TEST_F(UCMRequesterTest, Rollback_ErrorResult)
{
    auto req = makeRequester();
    req->start();
    Proxy::s_returnError = true;
    UcmRollbackReq msg("ucm1");
    req->dispatch(swupdate::com::MsgId::kPmRollback, msg);
    SUCCEED();
}

// ==================== reqActivate ====================

TEST_F(UCMRequesterTest, Activate_CastFail)
{
    auto req = makeRequester();
    req->start();
    swupdate::com::Message wrongMsg(swupdate::com::MsgType::kError, swupdate::com::MsgId::kPmActivate, 1U);
    req->dispatch(swupdate::com::MsgId::kPmActivate, wrongMsg);
    SUCCEED();
}

TEST_F(UCMRequesterTest, Activate_NullProxy)
{
    auto req = makeRequesterNullProxy();
    req->start();
    UcmActivateReq msg("ucm1");
    req->dispatch(swupdate::com::MsgId::kPmActivate, msg);
    SUCCEED();
}

TEST_F(UCMRequesterTest, Activate_Timeout)
{
    auto req = makeRequester();
    req->start();
    bosch::bsw::ara::core::stubFutureSimulateTimeout() = true;
    UcmActivateReq msg("ucm1");
    req->dispatch(swupdate::com::MsgId::kPmActivate, msg);
    SUCCEED();
}

TEST_F(UCMRequesterTest, Activate_Success)
{
    auto req = makeRequester();
    req->start();
    UcmActivateReq msg("ucm1");
    req->dispatch(swupdate::com::MsgId::kPmActivate, msg);
    SUCCEED();
}

TEST_F(UCMRequesterTest, Activate_OutputError)
{
    auto req = makeRequester();
    req->start();
    Proxy::s_outputErrorCode = ApplicationErrorsType::Failed;
    UcmActivateReq msg("ucm1");
    req->dispatch(swupdate::com::MsgId::kPmActivate, msg);
    SUCCEED();
}

TEST_F(UCMRequesterTest, Activate_ErrorResult)
{
    auto req = makeRequester();
    req->start();
    Proxy::s_returnError = true;
    UcmActivateReq msg("ucm1");
    req->dispatch(swupdate::com::MsgId::kPmActivate, msg);
    SUCCEED();
}

// ==================== reqFinish ====================

TEST_F(UCMRequesterTest, Finish_CastFail)
{
    auto req = makeRequester();
    req->start();
    swupdate::com::Message wrongMsg(swupdate::com::MsgType::kError, swupdate::com::MsgId::kPmFinish, 1U);
    req->dispatch(swupdate::com::MsgId::kPmFinish, wrongMsg);
    SUCCEED();
}

TEST_F(UCMRequesterTest, Finish_NullProxy)
{
    auto req = makeRequesterNullProxy();
    req->start();
    UcmFinishReq msg("ucm1");
    req->dispatch(swupdate::com::MsgId::kPmFinish, msg);
    SUCCEED();
}

TEST_F(UCMRequesterTest, Finish_Timeout)
{
    auto req = makeRequester();
    req->start();
    bosch::bsw::ara::core::stubFutureSimulateTimeout() = true;
    UcmFinishReq msg("ucm1");
    req->dispatch(swupdate::com::MsgId::kPmFinish, msg);
    SUCCEED();
}

TEST_F(UCMRequesterTest, Finish_Success)
{
    auto req = makeRequester();
    req->start();
    UcmFinishReq msg("ucm1");
    req->dispatch(swupdate::com::MsgId::kPmFinish, msg);
    SUCCEED();
}

TEST_F(UCMRequesterTest, Finish_OutputError)
{
    auto req = makeRequester();
    req->start();
    Proxy::s_outputErrorCode = ApplicationErrorsType::Failed;
    UcmFinishReq msg("ucm1");
    req->dispatch(swupdate::com::MsgId::kPmFinish, msg);
    SUCCEED();
}

TEST_F(UCMRequesterTest, Finish_ErrorResult)
{
    auto req = makeRequester();
    req->start();
    Proxy::s_returnError = true;
    UcmFinishReq msg("ucm1");
    req->dispatch(swupdate::com::MsgId::kPmFinish, msg);
    SUCCEED();
}

}  // namespace ucmm
}  // namespace bsw
}  // namespace bosch
