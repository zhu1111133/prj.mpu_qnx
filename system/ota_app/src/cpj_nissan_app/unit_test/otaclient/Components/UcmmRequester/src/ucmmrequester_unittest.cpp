#include <algorithm>
#include <atomic>
#include <chrono>
#include <cstdint>
#include <functional>
#include <iostream>
#include <memory>
#include <mutex>
#include <sstream>
#include <string>
#include <thread>
#include <vector>

#define private public
#define protected public
#include "stub/ucmmrequester.hpp"
#undef protected
#undef private

#include "gtest/gtest.h"

bool g_stub_proxy_ready = false;

namespace {

using namespace bosch::bsw;
using namespace bosch::bsw::otaclient;

class UCMMRequesterTest : public ::testing::Test {
protected:
    void SetUp() override {
        g_stub_proxy_ready = false;
        logger = std::make_shared<Logger>();
        persistence = std::make_shared<Persistence>();
        dataMgr = std::make_shared<DataMgr>();
        paraRef = std::make_unique<ComponentParameterRef>(logger, persistence, dataMgr);
        event = std::make_shared<Event>();
    }

    std::unique_ptr<UCMMRequester> createRequester(Int32 payloadSize = 0) {
        return std::make_unique<UCMMRequester>(*paraRef, event, payloadSize);
    }

    Logger::Ptr logger;
    Persistence::Ptr persistence;
    DataMgr::Ptr dataMgr;
    std::unique_ptr<ComponentParameterRef> paraRef;
    Event::Ptr event;
};

// ── Constructor tests ───────────────────────────────────────────────────

TEST_F(UCMMRequesterTest, ConstructorDefaultPayloadSize) {
    auto req = createRequester(0);
    EXPECT_EQ(req->m_payloadSize, 209700);
}

TEST_F(UCMMRequesterTest, ConstructorCustomPayloadSize) {
    auto req = createRequester(1024);
    EXPECT_EQ(req->m_payloadSize, 1024);
}

TEST_F(UCMMRequesterTest, ConstructorInitialState) {
    auto req = createRequester();
    EXPECT_EQ(req->m_transferStatus, TransferStateType::kIdle);
    EXPECT_FALSE(req->m_endCheckCampaignFlag.load());
    EXPECT_EQ(req->m_transferedSize.load(), 0u);
    EXPECT_FALSE(req->m_enableRollback);
}

// ── Lifecycle tests ─────────────────────────────────────────────────────

TEST_F(UCMMRequesterTest, StartAndStopWithoutProxy) {
    g_stub_proxy_ready = false;
    auto req = createRequester();
    req->start();
    req->stop();
}

TEST_F(UCMMRequesterTest, StartWithProxyReady) {
    g_stub_proxy_ready = true;
    auto req = createRequester();
    req->start();
    req->stop();
}

TEST_F(UCMMRequesterTest, StopQueryThreadNoThread) {
    auto req = createRequester();
    req->stopQueryThread();
    EXPECT_TRUE(req->m_endCheckCampaignFlag.load());
}

TEST_F(UCMMRequesterTest, DestructorDoesNotCrash) {
    auto req = createRequester();
    req.reset();
}

TEST_F(UCMMRequesterTest, LogCntDoesNotCrash) {
    auto req = createRequester();
    req->logCnt();
}

// ── resetInd test ───────────────────────────────────────────────────────

TEST_F(UCMMRequesterTest, ResetIndSetsFlag) {
    auto req = createRequester();
    EXPECT_FALSE(req->m_endCheckCampaignFlag.load());
    Message msg;
    req->resetInd(msg);
    EXPECT_TRUE(req->m_endCheckCampaignFlag.load());
}

// ── activateReq tests ───────────────────────────────────────────────────

TEST_F(UCMMRequesterTest, ActivateReq_WrongMessageType) {
    auto req = createRequester();
    Message msg;
    req->activateReq(msg);
}

TEST_F(UCMMRequesterTest, ActivateReq_ProxyNotReady) {
    g_stub_proxy_ready = false;
    auto req = createRequester();
    FuncActivateReq msg;
    req->activateReq(msg);
}

TEST_F(UCMMRequesterTest, ActivateReq_ProxyReady) {
    g_stub_proxy_ready = true;
    auto req = createRequester();
    req->m_araproxy = std::make_shared<ara::ucm::vpkgmgr::proxy::VehiclePackageManagementProxy>(1);
    FuncActivateReq msg;
    req->activateReq(msg);
}

// ── finishReq tests ─────────────────────────────────────────────────────

TEST_F(UCMMRequesterTest, FinishReq_WrongMessageType) {
    auto req = createRequester();
    Message msg;
    req->finishReq(msg);
}

TEST_F(UCMMRequesterTest, FinishReq_ProxyNotReady) {
    g_stub_proxy_ready = false;
    auto req = createRequester();
    FuncFinishReq msg;
    req->finishReq(msg);
}

TEST_F(UCMMRequesterTest, FinishReq_AlreadyInProgress) {
    g_stub_proxy_ready = true;
    auto req = createRequester();
    req->m_araproxy = std::make_shared<ara::ucm::vpkgmgr::proxy::VehiclePackageManagementProxy>(1);
    req->m_finishActive.store(true);
    FuncFinishReq msg;
    req->finishReq(msg);
}

// ── cancelAsRevertReq tests ─────────────────────────────────────────────

TEST_F(UCMMRequesterTest, CancelAsRevertReq_WrongMessageType) {
    auto req = createRequester();
    Message msg;
    req->cancelAsRevertReq(msg);
}

TEST_F(UCMMRequesterTest, CancelAsRevertReq_ProxyNotReady) {
    g_stub_proxy_ready = false;
    auto req = createRequester();
    FuncCancelAsRevertReq msg;
    req->cancelAsRevertReq(msg);
}

TEST_F(UCMMRequesterTest, CancelAsRevertReq_AlreadyInProgress) {
    g_stub_proxy_ready = true;
    auto req = createRequester();
    req->m_araproxy = std::make_shared<ara::ucm::vpkgmgr::proxy::VehiclePackageManagementProxy>(1);
    req->m_finishRevert.store(true);
    FuncCancelAsRevertReq msg;
    req->cancelAsRevertReq(msg);
}

// ── cancelAsRollbackReq tests ───────────────────────────────────────────

TEST_F(UCMMRequesterTest, CancelAsRollbackReq_WrongMessageType) {
    auto req = createRequester();
    Message msg;
    req->cancelAsRollbackReq(msg);
}

TEST_F(UCMMRequesterTest, CancelAsRollbackReq_ProxyNotReady) {
    g_stub_proxy_ready = false;
    auto req = createRequester();
    FuncCancelAsRollbackReq msg;
    req->cancelAsRollbackReq(msg);
}

TEST_F(UCMMRequesterTest, CancelAsRollbackReq_ProxyReady) {
    g_stub_proxy_ready = true;
    auto req = createRequester();
    req->m_araproxy = std::make_shared<ara::ucm::vpkgmgr::proxy::VehiclePackageManagementProxy>(1);
    FuncCancelAsRollbackReq msg;
    req->cancelAsRollbackReq(msg);
}

// ── getCampaignHistoryReq tests ─────────────────────────────────────────

TEST_F(UCMMRequesterTest, GetCampaignHistoryReq_WrongMessageType) {
    auto req = createRequester();
    Message msg;
    req->getCampaignHistoryReq(msg);
}

TEST_F(UCMMRequesterTest, GetCampaignHistoryReq_ProxyNotReady) {
    g_stub_proxy_ready = false;
    auto req = createRequester();
    FuncGetCampaignHistoryReq msg;
    req->getCampaignHistoryReq(msg);
}

TEST_F(UCMMRequesterTest, GetCampaignHistoryReq_ProxyReady) {
    g_stub_proxy_ready = true;
    auto req = createRequester();
    req->m_araproxy = std::make_shared<ara::ucm::vpkgmgr::proxy::VehiclePackageManagementProxy>(1);
    FuncGetCampaignHistoryReq msg;
    req->getCampaignHistoryReq(msg);
}

// ── transferVehiclePackageHeaderReq tests ────────────────────────────────

TEST_F(UCMMRequesterTest, TransferVehiclePackageHeaderReq_WrongMessageType) {
    auto req = createRequester();
    Message msg;
    req->transferVehiclePackageHeaderReq(msg);
}

TEST_F(UCMMRequesterTest, TransferVehiclePackageHeaderReq_NullPkgInfo) {
    auto req = createRequester();
    FuncTransferVehiclePackageReq msg;
    msg.pkgInfo_ = nullptr;
    req->transferVehiclePackageHeaderReq(msg);
}

TEST_F(UCMMRequesterTest, TransferVehiclePackageHeaderReq_ProxyNotReady) {
    g_stub_proxy_ready = false;
    auto req = createRequester();
    FuncTransferVehiclePackageReq msg;
    msg.pkgInfo_ = std::make_shared<PkgInfo>();
    req->transferVehiclePackageHeaderReq(msg);
}

// ── transferVehiclePackageDataReq tests ─────────────────────────────────

TEST_F(UCMMRequesterTest, TransferVehiclePackageDataReq_WrongMessageType) {
    auto req = createRequester();
    Message msg;
    req->transferVehiclePackageDataReq(msg);
}

TEST_F(UCMMRequesterTest, TransferVehiclePackageDataReq_NullPkgInfo) {
    auto req = createRequester();
    FuncTransferVehiclePackageDataReq msg;
    msg.pkgInfo_ = nullptr;
    req->transferVehiclePackageDataReq(msg);
}

TEST_F(UCMMRequesterTest, TransferVehiclePackageDataReq_ProxyNotReady) {
    g_stub_proxy_ready = false;
    auto req = createRequester();
    FuncTransferVehiclePackageDataReq msg;
    msg.pkgInfo_ = std::make_shared<PkgInfo>();
    req->transferVehiclePackageDataReq(msg);
}

// ── transferSoftwarePackageDataReq tests ────────────────────────────────

TEST_F(UCMMRequesterTest, TransferSoftwarePackageDataReq_WrongMessageType) {
    auto req = createRequester();
    Message msg;
    req->transferSoftwarePackageDataReq(msg);
}

// ── transferSoftwarePackageData tests ───────────────────────────────────

TEST_F(UCMMRequesterTest, TransferSoftwarePackageData_NullPkgInfo) {
    auto req = createRequester();
    auto spkgReq = std::make_shared<FuncTransferSoftwarePackageDataReq>();
    spkgReq->pkgInfo_ = nullptr;
    req->transferSoftwarePackageData(spkgReq);
}

TEST_F(UCMMRequesterTest, TransferSoftwarePackageData_ProxyNotReady) {
    g_stub_proxy_ready = false;
    auto req = createRequester();
    auto spkgReq = std::make_shared<FuncTransferSoftwarePackageDataReq>();
    spkgReq->pkgInfo_ = std::make_shared<PkgInfo>();
    req->transferSoftwarePackageData(spkgReq);
}

// ── sendError test ──────────────────────────────────────────────────────

TEST_F(UCMMRequesterTest, SendErrorDoesNotCrash) {
    auto req = createRequester();
    req->sendError(MsgId::kError, 0, static_cast<UInt32>(EventId::EventFunctionManager),
                   swupdate::com::ErrorCode::WrongMessageType);
}

// ── notifyProgress test ─────────────────────────────────────────────────

TEST_F(UCMMRequesterTest, NotifyProgressDoesNotCrash) {
    auto req = createRequester();
    req->notifyProgress();
}

// ── Counter tests ───────────────────────────────────────────────────────

TEST_F(UCMMRequesterTest, IncTransferDataCntIncrements) {
    auto req = createRequester();
    EXPECT_EQ(req->m_reqCounter.transferDataCnt.load(), 0u);
    req->incTransferDataCnt();
    EXPECT_EQ(req->m_reqCounter.transferDataCnt.load(), 1u);
    req->incTransferDataCnt();
    EXPECT_EQ(req->m_reqCounter.transferDataCnt.load(), 2u);
}

TEST_F(UCMMRequesterTest, IncUpgradeResultCntIncrements) {
    auto req = createRequester();
    EXPECT_EQ(req->m_reqCounter.upgradeResultCnt.load(), 0u);
    req->incUpgradeResultCnt();
    EXPECT_EQ(req->m_reqCounter.upgradeResultCnt.load(), 1u);
}

}  // namespace
