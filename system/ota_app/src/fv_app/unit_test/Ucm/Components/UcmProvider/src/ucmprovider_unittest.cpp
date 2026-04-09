#include "gtest/gtest.h"

#include "ucmprovider.hpp"
#include "message_ucm.hpp"

namespace bosch
{
namespace bsw
{
namespace ucm
{

class UcmProviderTest : public ::testing::Test
{
protected:
    void SetUp() override
    {
        event = std::make_shared<swupdate::com::Event>();
        logger = std::make_shared<swupdate::log::Logger>();
        persistence = std::make_shared<swupdate::per::Persistence>();
        dataMgr.reset();
        paraRef = std::make_unique<ComponentParameterRef>(logger, persistence, dataMgr);
        provider = std::make_unique<UCMProvider>(*paraRef,
                                                 event,
                                                 ara::com::InstanceIdentifier("1"),
                                                 "UCM1",
                                                 ara::com::MethodCallProcessingMode::kEvent);
    }

    swupdate::com::Event::Ptr event;
    swupdate::log::Logger::Ptr logger;
    swupdate::per::Persistence::Ptr persistence;
    std::shared_ptr<DataMgr> dataMgr;
    std::unique_ptr<ComponentParameterRef> paraRef;
    std::unique_ptr<UCMProvider> provider;
};

// ===== Constructor / Destructor / Lifecycle =====

TEST_F(UcmProviderTest, StartStopDoesNotCrash)
{
    provider->start();
    provider->stop();
    SUCCEED();
}

TEST_F(UcmProviderTest, DestructorDoesNotCrash)
{
    provider.reset();
    SUCCEED();
}

// ===== Simple query methods =====

TEST_F(UcmProviderTest, GetIdReturnsConfiguredName)
{
    auto future = provider->GetId();
    auto out = future.get();
    EXPECT_EQ(out.id, "UCM1");
}

TEST_F(UcmProviderTest, GetSwProcessProgressDefaultsToZero)
{
    TransferIdType transferId(16U, 0U);
    auto future = provider->GetSwProcessProgress(transferId);
    auto out = future.get();
    EXPECT_EQ(out.progress, 0U);
}

TEST_F(UcmProviderTest, GetHistoryReturnsSingleEntry)
{
    auto future = provider->GetHistory(0U, 1U);
    auto out = future.get();
    ASSERT_EQ(out.history.size(), 1U);
    EXPECT_EQ(out.history[0].FailureError, 0U);
}

TEST_F(UcmProviderTest, CancelReturnsDefaultFuture)
{
    TransferIdType transferId(16U, 0U);
    auto future = provider->Cancel(transferId);
    SUCCEED();
}

TEST_F(UcmProviderTest, GetSwClusterChangeInfoReturnsDefaultFuture)
{
    auto future = provider->GetSwClusterChangeInfo();
    SUCCEED();
}

TEST_F(UcmProviderTest, DeleteTransferReturnsDefaultFuture)
{
    TransferIdType transferId(16U, 0U);
    auto future = provider->DeleteTransfer(transferId);
    SUCCEED();
}

TEST_F(UcmProviderTest, GetSwClusterInfoReturnsDefaultFuture)
{
    auto future = provider->GetSwClusterInfo();
    SUCCEED();
}

TEST_F(UcmProviderTest, GetSwPackagesReturnsDefaultFuture)
{
    auto future = provider->GetSwPackages();
    SUCCEED();
}

TEST_F(UcmProviderTest, GetSwClusterDescriptionReturnsDefaultFuture)
{
    auto future = provider->GetSwClusterDescription();
    SUCCEED();
}

// ===== Promise-pattern public methods =====

TEST_F(UcmProviderTest, RollbackSendsRequestEvent)
{
    auto future = provider->Rollback();
    EXPECT_EQ(event->sentEvents.size(), 1U);
}

TEST_F(UcmProviderTest, ActivateSendsRequestEvent)
{
    auto future = provider->Activate();
    EXPECT_EQ(event->sentEvents.size(), 1U);
}

TEST_F(UcmProviderTest, FinishSendsRequestEvent)
{
    auto future = provider->Finish();
    EXPECT_EQ(event->sentEvents.size(), 1U);
}

TEST_F(UcmProviderTest, TransferStartSendsRequestEvent)
{
    auto future = provider->TransferStart(1024U);
    EXPECT_EQ(event->sentEvents.size(), 1U);
}

TEST_F(UcmProviderTest, TransferDataSendsRequestEvent)
{
    TransferIdType transferId(16U, 0U);
    ByteVectorType data{0x01, 0x02, 0x03};
    auto future = provider->TransferData(transferId, data, 1U);
    EXPECT_EQ(event->sentEvents.size(), 1U);
}

TEST_F(UcmProviderTest, TransferExitSendsRequestEvent)
{
    TransferIdType transferId(16U, 0x01);
    auto future = provider->TransferExit(transferId);
    EXPECT_EQ(event->sentEvents.size(), 1U);
}

TEST_F(UcmProviderTest, ProcessSwPackageSendsRequestEvent)
{
    TransferIdType transferId(16U, 0U);
    auto future = provider->ProcessSwPackage(transferId);
    EXPECT_EQ(event->sentEvents.size(), 1U);
}

TEST_F(UcmProviderTest, RevertProcessedSwPackagesSendsRequestEvent)
{
    auto future = provider->RevertProcessedSwPackages();
    EXPECT_EQ(event->sentEvents.size(), 1U);
}

// ===== transferStartRes callback =====

TEST_F(UcmProviderTest, TransferStartRes_SuccessResult)
{
    auto future = provider->TransferStart(1024U);
    UcmTransferStartRes res(true);
    res.setSeqId(1U);
    provider->dispatch(swupdate::com::MsgId::kPmTransferStart, res);
    SUCCEED();
}

TEST_F(UcmProviderTest, TransferStartRes_FailureResult)
{
    auto future = provider->TransferStart(1024U);
    UcmTransferStartRes res(false);
    res.setSeqId(1U);
    provider->dispatch(swupdate::com::MsgId::kPmTransferStart, res);
    SUCCEED();
}

TEST_F(UcmProviderTest, TransferStartRes_ErrorMessage)
{
    auto future = provider->TransferStart(1024U);
    swupdate::com::Message msg(swupdate::com::MsgId::kPmTransferStart, 1U);
    msg.setErrCode(swupdate::com::ErrorCode::TransferFailed);
    provider->dispatch(swupdate::com::MsgId::kPmTransferStart, msg);
    SUCCEED();
}

TEST_F(UcmProviderTest, TransferStartRes_DynamicCastFailure)
{
    auto future = provider->TransferStart(1024U);
    swupdate::com::Message msg(swupdate::com::MsgId::kPmTransferStart, 1U);
    provider->dispatch(swupdate::com::MsgId::kPmTransferStart, msg);
    SUCCEED();
}

// ===== transferDataRes callback =====

TEST_F(UcmProviderTest, TransferDataRes_SuccessResult)
{
    TransferIdType transferId(16U, 0U);
    ByteVectorType data{0x01, 0x02};
    auto future = provider->TransferData(transferId, data, 1U);
    UcmTransferDataRes res(true);
    res.setSeqId(1U);
    provider->dispatch(swupdate::com::MsgId::kPmTransferData, res);
    SUCCEED();
}

TEST_F(UcmProviderTest, TransferDataRes_FailureResult)
{
    TransferIdType transferId(16U, 0U);
    ByteVectorType data{0x01};
    auto future = provider->TransferData(transferId, data, 1U);
    UcmTransferDataRes res(false);
    res.setSeqId(1U);
    provider->dispatch(swupdate::com::MsgId::kPmTransferData, res);
    SUCCEED();
}

TEST_F(UcmProviderTest, TransferDataRes_ErrorMessage)
{
    TransferIdType transferId(16U, 0U);
    ByteVectorType data{0x01};
    auto future = provider->TransferData(transferId, data, 1U);
    swupdate::com::Message msg(swupdate::com::MsgId::kPmTransferData, 1U);
    msg.setErrCode(swupdate::com::ErrorCode::TransferFailed);
    provider->dispatch(swupdate::com::MsgId::kPmTransferData, msg);
    SUCCEED();
}

TEST_F(UcmProviderTest, TransferDataRes_DynamicCastFailure)
{
    TransferIdType transferId(16U, 0U);
    ByteVectorType data{0x01};
    auto future = provider->TransferData(transferId, data, 1U);
    swupdate::com::Message msg(swupdate::com::MsgId::kPmTransferData, 1U);
    provider->dispatch(swupdate::com::MsgId::kPmTransferData, msg);
    SUCCEED();
}

// ===== transferExitRes callback =====

TEST_F(UcmProviderTest, TransferExitRes_Success)
{
    TransferIdType transferId(16U, 0x01);
    auto future = provider->TransferExit(transferId);
    UcmTransferExitRes res;
    res.setSeqId(1U);
    provider->dispatch(swupdate::com::MsgId::kPmTransferExit, res);
    SUCCEED();
}

TEST_F(UcmProviderTest, TransferExitRes_ErrorMessage)
{
    TransferIdType transferId(16U, 0x01);
    auto future = provider->TransferExit(transferId);
    swupdate::com::Message msg(swupdate::com::MsgId::kPmTransferExit, 1U);
    msg.setErrCode(swupdate::com::ErrorCode::TransferFailed);
    provider->dispatch(swupdate::com::MsgId::kPmTransferExit, msg);
    SUCCEED();
}

// ===== processSwPackageRes callback =====

TEST_F(UcmProviderTest, ProcessSwPackageRes_SuccessResult)
{
    TransferIdType transferId(16U, 0U);
    auto future = provider->ProcessSwPackage(transferId);
    UcmProcessSwPackageRes res(true);
    res.setSeqId(1U);
    provider->dispatch(swupdate::com::MsgId::kPmProcessSwPackage, res);
    SUCCEED();
}

TEST_F(UcmProviderTest, ProcessSwPackageRes_FailureResult)
{
    TransferIdType transferId(16U, 0U);
    auto future = provider->ProcessSwPackage(transferId);
    UcmProcessSwPackageRes res(false);
    res.setSeqId(1U);
    provider->dispatch(swupdate::com::MsgId::kPmProcessSwPackage, res);
    SUCCEED();
}

TEST_F(UcmProviderTest, ProcessSwPackageRes_ErrorMessage)
{
    TransferIdType transferId(16U, 0U);
    auto future = provider->ProcessSwPackage(transferId);
    swupdate::com::Message msg(swupdate::com::MsgId::kPmProcessSwPackage, 1U);
    msg.setErrCode(swupdate::com::ErrorCode::TransferFailed);
    provider->dispatch(swupdate::com::MsgId::kPmProcessSwPackage, msg);
    SUCCEED();
}

TEST_F(UcmProviderTest, ProcessSwPackageRes_DynamicCastFailure)
{
    TransferIdType transferId(16U, 0U);
    auto future = provider->ProcessSwPackage(transferId);
    swupdate::com::Message msg(swupdate::com::MsgId::kPmProcessSwPackage, 1U);
    provider->dispatch(swupdate::com::MsgId::kPmProcessSwPackage, msg);
    SUCCEED();
}

// ===== notifyUpgradeResult callback =====

TEST_F(UcmProviderTest, NotifyUpgradeResult_Success)
{
    UcmUpgradeResultNotify msg(swupdate::com::UpgradeResultType::kInstallSucceed,
                               swupdate::com::ErrorCode::Ok,
                               50U);
    provider->dispatch(swupdate::com::MsgId::kPmCurrentStatus, msg);

    TransferIdType transferId(16U, 0U);
    auto future = provider->GetSwProcessProgress(transferId);
    auto out = future.get();
    EXPECT_EQ(out.progress, 50U);
}

TEST_F(UcmProviderTest, NotifyUpgradeResult_ErrorCodeStored)
{
    UcmUpgradeResultNotify msg(swupdate::com::UpgradeResultType::kInstallFailed,
                               swupdate::com::ErrorCode::TransferFailed,
                               0U);
    provider->dispatch(swupdate::com::MsgId::kPmCurrentStatus, msg);

    auto future = provider->GetHistory(0U, 1U);
    auto out = future.get();
    ASSERT_EQ(out.history.size(), 1U);
    EXPECT_EQ(out.history[0].FailureError, static_cast<UInt16>(swupdate::com::ErrorCode::TransferFailed));
}

TEST_F(UcmProviderTest, NotifyUpgradeResult_ErrorMessage)
{
    swupdate::com::Message msg(swupdate::com::MsgId::kPmCurrentStatus);
    msg.setErrCode(swupdate::com::ErrorCode::TransferFailed);
    provider->dispatch(swupdate::com::MsgId::kPmCurrentStatus, msg);
    SUCCEED();
}

TEST_F(UcmProviderTest, NotifyUpgradeResult_DynamicCastFailure)
{
    swupdate::com::Message msg(swupdate::com::MsgId::kPmCurrentStatus);
    provider->dispatch(swupdate::com::MsgId::kPmCurrentStatus, msg);
    SUCCEED();
}

// ===== activateRes callback =====

TEST_F(UcmProviderTest, ActivateRes_SuccessResult)
{
    auto future = provider->Activate();
    UcmActivateRes res(true);
    res.setSeqId(1U);
    provider->dispatch(swupdate::com::MsgId::kPmActivate, res);
    SUCCEED();
}

TEST_F(UcmProviderTest, ActivateRes_FailureResult)
{
    auto future = provider->Activate();
    UcmActivateRes res(false);
    res.setSeqId(1U);
    provider->dispatch(swupdate::com::MsgId::kPmActivate, res);
    SUCCEED();
}

TEST_F(UcmProviderTest, ActivateRes_ErrorMessage)
{
    auto future = provider->Activate();
    swupdate::com::Message msg(swupdate::com::MsgId::kPmActivate, 1U);
    msg.setErrCode(swupdate::com::ErrorCode::ActivationFailed);
    provider->dispatch(swupdate::com::MsgId::kPmActivate, msg);
    SUCCEED();
}

TEST_F(UcmProviderTest, ActivateRes_DynamicCastFailure)
{
    auto future = provider->Activate();
    swupdate::com::Message msg(swupdate::com::MsgId::kPmActivate, 1U);
    provider->dispatch(swupdate::com::MsgId::kPmActivate, msg);
    SUCCEED();
}

// ===== finishRes callback =====

TEST_F(UcmProviderTest, FinishRes_SuccessResult)
{
    auto future = provider->Finish();
    UcmFinishRes res(true);
    res.setSeqId(1U);
    provider->dispatch(swupdate::com::MsgId::kPmFinish, res);
    SUCCEED();
}

TEST_F(UcmProviderTest, FinishRes_FailureResult)
{
    auto future = provider->Finish();
    UcmFinishRes res(false);
    res.setSeqId(1U);
    provider->dispatch(swupdate::com::MsgId::kPmFinish, res);
    SUCCEED();
}

TEST_F(UcmProviderTest, FinishRes_ErrorMessage)
{
    auto future = provider->Finish();
    swupdate::com::Message msg(swupdate::com::MsgId::kPmFinish, 1U);
    msg.setErrCode(swupdate::com::ErrorCode::CloneFailed);
    provider->dispatch(swupdate::com::MsgId::kPmFinish, msg);
    SUCCEED();
}

TEST_F(UcmProviderTest, FinishRes_DynamicCastFailure)
{
    auto future = provider->Finish();
    swupdate::com::Message msg(swupdate::com::MsgId::kPmFinish, 1U);
    provider->dispatch(swupdate::com::MsgId::kPmFinish, msg);
    SUCCEED();
}

// ===== revertProcessedSwPackagesRes callback =====

TEST_F(UcmProviderTest, RevertRes_SuccessResult)
{
    auto future = provider->RevertProcessedSwPackages();
    UcmRevertProcessedSwPackagesRes res(true);
    res.setSeqId(1U);
    provider->dispatch(swupdate::com::MsgId::kPmRevertProcessedSwPackages, res);
    SUCCEED();
}

TEST_F(UcmProviderTest, RevertRes_FailureResult)
{
    auto future = provider->RevertProcessedSwPackages();
    UcmRevertProcessedSwPackagesRes res(false);
    res.setSeqId(1U);
    provider->dispatch(swupdate::com::MsgId::kPmRevertProcessedSwPackages, res);
    SUCCEED();
}

TEST_F(UcmProviderTest, RevertRes_ErrorMessage)
{
    auto future = provider->RevertProcessedSwPackages();
    swupdate::com::Message msg(swupdate::com::MsgId::kPmRevertProcessedSwPackages, 1U);
    msg.setErrCode(swupdate::com::ErrorCode::RevertFailed);
    provider->dispatch(swupdate::com::MsgId::kPmRevertProcessedSwPackages, msg);
    SUCCEED();
}

TEST_F(UcmProviderTest, RevertRes_DynamicCastFailure)
{
    auto future = provider->RevertProcessedSwPackages();
    swupdate::com::Message msg(swupdate::com::MsgId::kPmRevertProcessedSwPackages, 1U);
    provider->dispatch(swupdate::com::MsgId::kPmRevertProcessedSwPackages, msg);
    SUCCEED();
}

// ===== rollbackRes callback =====

TEST_F(UcmProviderTest, RollbackRes_SuccessResult)
{
    auto future = provider->Rollback();
    UcmRollbackRes res(true);
    res.setSeqId(1U);
    provider->dispatch(swupdate::com::MsgId::kPmRollback, res);
    SUCCEED();
}

TEST_F(UcmProviderTest, RollbackRes_FailureResult)
{
    auto future = provider->Rollback();
    UcmRollbackRes res(false);
    res.setSeqId(1U);
    provider->dispatch(swupdate::com::MsgId::kPmRollback, res);
    SUCCEED();
}

TEST_F(UcmProviderTest, RollbackRes_ErrorMessage)
{
    auto future = provider->Rollback();
    swupdate::com::Message msg(swupdate::com::MsgId::kPmRollback, 1U);
    msg.setErrCode(swupdate::com::ErrorCode::RollbackFailed);
    provider->dispatch(swupdate::com::MsgId::kPmRollback, msg);
    SUCCEED();
}

TEST_F(UcmProviderTest, RollbackRes_DynamicCastFailure)
{
    auto future = provider->Rollback();
    swupdate::com::Message msg(swupdate::com::MsgId::kPmRollback, 1U);
    provider->dispatch(swupdate::com::MsgId::kPmRollback, msg);
    SUCCEED();
}

}  // namespace ucm
}  // namespace bsw
}  // namespace bosch
