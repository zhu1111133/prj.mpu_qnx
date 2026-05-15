#include <algorithm>
#include <atomic>
#include <chrono>
#include <cstdint>
#include <functional>
#include <iostream>
#include <map>
#include <memory>
#include <mutex>
#include <sstream>
#include <string>
#include <thread>
#include <vector>

#define private public
#define protected public
#include "stub/vdarequester.hpp"
#undef protected
#undef private

#include "gtest/gtest.h"

bool g_stub_proxy_ready = false;

namespace {

using namespace bosch::bsw;
using namespace bosch::bsw::otaclient;

class VdaRequesterTest : public ::testing::Test {
protected:
    void SetUp() override {
        g_stub_proxy_ready = false;
        logger = std::make_shared<Logger>();
        persistence = std::make_shared<Persistence>();
        dataMgr = std::make_shared<DataMgr>();
        paraRef = std::make_unique<ComponentParameterRef>(logger, persistence, dataMgr);
        event = std::make_shared<Event>();
    }

    std::unique_ptr<VdaRequester> createRequester() {
        return std::make_unique<VdaRequester>(*paraRef, event);
    }

    Logger::Ptr logger;
    Persistence::Ptr persistence;
    DataMgr::Ptr dataMgr;
    std::unique_ptr<ComponentParameterRef> paraRef;
    Event::Ptr event;
};

// ── Constructor tests ───────────────────────────────────────────────────

TEST_F(VdaRequesterTest, ConstructorInitialState) {
    auto req = createRequester();
    EXPECT_FALSE(req->m_approvalRequired);
    EXPECT_FALSE(req->m_driverApproved);
    EXPECT_EQ(req->m_campaignStatus, CampaignStateType::kIdle);
    EXPECT_FALSE(req->m_endSwProgressFlag.load());
}

// ── Lifecycle tests ─────────────────────────────────────────────────────

TEST_F(VdaRequesterTest, StartAndStopWithoutProxy) {
    g_stub_proxy_ready = false;
    auto req = createRequester();
    req->start();
    req->stop();
}

TEST_F(VdaRequesterTest, StartWithProxyReady) {
    g_stub_proxy_ready = true;
    auto req = createRequester();
    req->start();
    req->stop();
}

TEST_F(VdaRequesterTest, StopQueryThreadNoThread) {
    auto req = createRequester();
    req->stopQueryThread();
    EXPECT_TRUE(req->m_endSwProgressFlag.load());
}

TEST_F(VdaRequesterTest, DestructorDoesNotCrash) {
    auto req = createRequester();
    req.reset();
}

TEST_F(VdaRequesterTest, LogCntDoesNotCrash) {
    auto req = createRequester();
    req->logCnt();
}

// ── resetInd test ───────────────────────────────────────────────────────

TEST_F(VdaRequesterTest, ResetIndSetsFlag) {
    auto req = createRequester();
    EXPECT_FALSE(req->m_endSwProgressFlag.load());
    Message msg;
    req->resetInd(msg);
    EXPECT_TRUE(req->m_endSwProgressFlag.load());
}

// ── getApprovalFromDriver tests ─────────────────────────────────────────

TEST_F(VdaRequesterTest, GetApprovalFromDriver_Idle_NotApproved) {
    auto req = createRequester();
    req->m_campaignStatus = CampaignStateType::kIdle;
    req->m_driverApproved = false;
    req->getApprovalFromDriver();
    EXPECT_FALSE(req->m_driverApproved);
}

TEST_F(VdaRequesterTest, GetApprovalFromDriver_VehiclePackageTransferring) {
    auto req = createRequester();
    req->m_campaignStatus = CampaignStateType::kVehiclePackageTransferring;
    req->m_driverApproved = false;
    req->getApprovalFromDriver();
    EXPECT_TRUE(req->m_driverApproved);
}

TEST_F(VdaRequesterTest, GetApprovalFromDriver_Transferring) {
    auto req = createRequester();
    req->m_campaignStatus = CampaignStateType::kTransferring;
    req->m_driverApproved = false;
    req->getApprovalFromDriver();
    EXPECT_TRUE(req->m_driverApproved);
}

TEST_F(VdaRequesterTest, GetApprovalFromDriver_Processing) {
    auto req = createRequester();
    req->m_campaignStatus = CampaignStateType::kProcessing;
    req->m_driverApproved = false;
    req->getApprovalFromDriver();
    EXPECT_TRUE(req->m_driverApproved);
}

TEST_F(VdaRequesterTest, GetApprovalFromDriver_VehicleChecking) {
    auto req = createRequester();
    req->m_campaignStatus = CampaignStateType::kVehicleChecking;
    req->m_driverApproved = false;
    req->getApprovalFromDriver();
    EXPECT_TRUE(req->m_driverApproved);
}

TEST_F(VdaRequesterTest, GetApprovalFromDriver_Syncing_NotApproved) {
    auto req = createRequester();
    req->m_campaignStatus = CampaignStateType::kSyncing;
    req->m_driverApproved = false;
    req->getApprovalFromDriver();
    EXPECT_FALSE(req->m_driverApproved);
}

TEST_F(VdaRequesterTest, GetApprovalFromDriver_Activating_NotApproved) {
    auto req = createRequester();
    req->m_campaignStatus = CampaignStateType::kActivating;
    req->m_driverApproved = false;
    req->getApprovalFromDriver();
    EXPECT_FALSE(req->m_driverApproved);
}

TEST_F(VdaRequesterTest, GetApprovalFromDriver_RollingBack_NotApproved) {
    auto req = createRequester();
    req->m_campaignStatus = CampaignStateType::kRollingBack;
    req->m_driverApproved = false;
    req->getApprovalFromDriver();
    EXPECT_FALSE(req->m_driverApproved);
}

// ── funcGetCampaignStateReq test ────────────────────────────────────────

TEST_F(VdaRequesterTest, FuncGetCampaignStateReq_SendsState) {
    auto req = createRequester();
    req->m_campaignStatus = CampaignStateType::kProcessing;
    Message msg;
    req->funcGetCampaignStateReq(msg);
}

// ── swProcessProgressInd tests ──────────────────────────────────────────

TEST_F(VdaRequesterTest, SwProcessProgressInd_WrongMessageType) {
    auto req = createRequester();
    Message msg;
    req->swProcessProgressInd(msg);
}

TEST_F(VdaRequesterTest, SwProcessProgressInd_CorrectType) {
    g_stub_proxy_ready = false;
    auto req = createRequester();
    FuncSwProcessProgressInd msg;
    req->swProcessProgressInd(msg);
    req->stop();
}

// ── notifyProgress test ─────────────────────────────────────────────────

TEST_F(VdaRequesterTest, NotifyProgressDoesNotCrash) {
    auto req = createRequester();
    req->notifyProgress();
}

// ── Counter tests ───────────────────────────────────────────────────────

TEST_F(VdaRequesterTest, IncSwProcessProgressCntIncrements) {
    auto req = createRequester();
    EXPECT_EQ(req->m_reqCounter.swProcessProgressCnt.load(), 0u);
    req->incSwProcessProgressCnt();
    EXPECT_EQ(req->m_reqCounter.swProcessProgressCnt.load(), 1u);
    req->incSwProcessProgressCnt();
    EXPECT_EQ(req->m_reqCounter.swProcessProgressCnt.load(), 2u);
}

// ── sendDriverApproval test ─────────────────────────────────────────────

TEST_F(VdaRequesterTest, SendDriverApproval_WithProxy) {
    g_stub_proxy_ready = true;
    auto req = createRequester();
    req->m_araproxy = std::make_shared<ara::ucm::pkgmgr::vdi::proxy::VehicleDriverApplicationProxy>(
        ara::ucm::pkgmgr::vdi::InstanceHandle{});
    req->m_driverApproved = true;
    req->sendDriverApproval();
}

// ── Handler tests (direct call for coverage) ────────────────────────────

TEST_F(VdaRequesterTest, HandleCampaignStateSample_SetsStatus) {
    auto req = createRequester();
    req->handleCampaignStateSample(CampaignStateType::kProcessing);
    EXPECT_EQ(req->m_campaignStatus, CampaignStateType::kProcessing);
}

TEST_F(VdaRequesterTest, HandleSafetyConditionsSample_SetsConditions) {
    auto req = createRequester();
    SafetyConditionsVectorType conds = {"cond1", "cond2"};
    req->handleSafetyConditionsSample(conds);
    EXPECT_EQ(req->m_safetyConditions, conds);
}

TEST_F(VdaRequesterTest, HandleSafetyStateSample_SetsState) {
    auto req = createRequester();
    SafetyStatesVectorType states = {SafetyStatesType::Safe, SafetyStatesType::NotSafe};
    req->handleSafetyStateSample(states);
    EXPECT_EQ(req->m_safetyState, states);
}

TEST_F(VdaRequesterTest, HandleApprovalRequiredSample_Required) {
    g_stub_proxy_ready = true;
    auto req = createRequester();
    req->m_araproxy = std::make_shared<ara::ucm::pkgmgr::vdi::proxy::VehicleDriverApplicationProxy>(
        ara::ucm::pkgmgr::vdi::InstanceHandle{});
    req->m_campaignStatus = CampaignStateType::kVehiclePackageTransferring;
    req->handleApprovalRequiredSample(true);
    EXPECT_TRUE(req->m_approvalRequired);
    EXPECT_TRUE(req->m_driverApproved);
}

TEST_F(VdaRequesterTest, HandleApprovalRequiredSample_NotRequired) {
    g_stub_proxy_ready = true;
    auto req = createRequester();
    req->m_araproxy = std::make_shared<ara::ucm::pkgmgr::vdi::proxy::VehicleDriverApplicationProxy>(
        ara::ucm::pkgmgr::vdi::InstanceHandle{});
    req->handleApprovalRequiredSample(false);
    EXPECT_FALSE(req->m_approvalRequired);
    EXPECT_TRUE(req->m_driverApproved);
}

}  // namespace
