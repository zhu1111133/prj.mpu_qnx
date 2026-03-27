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

#include "stub/stub_types.hpp"

#define private public
#define protected public
#include "componentsmanager.hpp"
#undef protected
#undef private

#include <gtest/gtest.h>

bool g_stub_report_has_value = true;
int  g_stub_start_count = 0;
int  g_stub_stop_count  = 0;

using namespace bosch::bsw;
using namespace bosch::bsw::otaclient;

class ComponentsManagerTest : public ::testing::Test {
protected:
    void SetUp() override {
        g_stub_report_has_value = true;
        g_stub_start_count = 0;
        g_stub_stop_count  = 0;
        m_log = std::make_shared<swupdate::log::Logger>();
        m_per = std::make_shared<swupdate::per::Persistence>();
        m_dm  = std::make_shared<DataMgr>();
        m_paraRef = std::make_unique<ComponentParameterRef>(m_log, m_per, m_dm);
    }

    std::unique_ptr<ComponentsManager> createManager(bool withClient = true) {
        if (withClient) {
            return std::make_unique<ComponentsManager>(
                std::make_unique<ara::exec::ExecutionClient>(), *m_paraRef);
        }
        return std::make_unique<ComponentsManager>(nullptr, *m_paraRef);
    }

    void startManager(ComponentsManager& mgr) {
        auto evt = [this]() { return std::make_unique<swupdate::com::Event>(); };
        mgr.start(
            std::make_unique<FunctionManager>(*m_paraRef, evt()),
            #ifdef Enable_DoipFlash
            std::make_shared<DiagProvider>(*m_paraRef, evt()),
            #endif
            std::make_unique<StmRequester>(*m_paraRef, evt()),
            std::make_unique<UCMMRequester>(*m_paraRef, evt()),
            std::make_unique<VehicleDataRequester>(*m_paraRef, evt()),
            std::make_unique<VdaRequester>(*m_paraRef, evt()),
            std::make_unique<VsmRequester>(*m_paraRef, evt()),
            std::make_unique<BootChainProvider>(*m_paraRef, evt()),
            std::make_unique<SecRequester>(*m_paraRef, evt())
            #ifdef Enable_CANFlash
            ,std::make_unique<McuCanFlash>(*m_paraRef, evt())
            #endif
        );
    }

    swupdate::log::Logger::Ptr m_log;
    swupdate::per::Persistence::Ptr m_per;
    DataMgr::Ptr m_dm;
    std::unique_ptr<ComponentParameterRef> m_paraRef;
};

// ── Constructor ──────────────────────────────────────────────────────────

TEST_F(ComponentsManagerTest, Constructor_WithClient) {
    auto mgr = createManager(true);
    EXPECT_NE(mgr->m_executionClient, nullptr);
}

TEST_F(ComponentsManagerTest, Constructor_NullClient) {
    auto mgr = createManager(false);
    EXPECT_EQ(mgr->m_executionClient, nullptr);
}

TEST_F(ComponentsManagerTest, Constructor_MembersNullByDefault) {
    auto mgr = createManager();
    EXPECT_EQ(mgr->m_functionManager, nullptr);
    #ifdef Enable_DoipFlash
    EXPECT_EQ(mgr->m_diagProvider, nullptr);
    #endif
    EXPECT_EQ(mgr->m_stmRequester, nullptr);
    EXPECT_EQ(mgr->m_ucmmRequester, nullptr);
    EXPECT_EQ(mgr->m_vehicleDataRequester, nullptr);
    EXPECT_EQ(mgr->m_vdaRequester, nullptr);
    EXPECT_EQ(mgr->m_vsmRequester, nullptr);
    EXPECT_EQ(mgr->m_bootChainProvider, nullptr);
    EXPECT_EQ(mgr->m_SecRequester, nullptr);
    #ifdef Enable_CANFlash
    EXPECT_EQ(mgr->m_McuCanFlash, nullptr);
    #endif
}

// ── start ────────────────────────────────────────────────────────────────

TEST_F(ComponentsManagerTest, Start_AllComponentsStored) {
    auto mgr = createManager();
    startManager(*mgr);
    EXPECT_NE(mgr->m_functionManager, nullptr);
    #ifdef Enable_DoipFlash
    EXPECT_NE(mgr->m_diagProvider, nullptr);
    #endif
    EXPECT_NE(mgr->m_stmRequester, nullptr);
    EXPECT_NE(mgr->m_ucmmRequester, nullptr);
    EXPECT_NE(mgr->m_vehicleDataRequester, nullptr);
    EXPECT_NE(mgr->m_vdaRequester, nullptr);
    EXPECT_NE(mgr->m_vsmRequester, nullptr);
    EXPECT_NE(mgr->m_bootChainProvider, nullptr);
    EXPECT_NE(mgr->m_SecRequester, nullptr);
    #ifdef Enable_CANFlash
    EXPECT_NE(mgr->m_McuCanFlash, nullptr);
    #endif
}

TEST_F(ComponentsManagerTest, Start_AllComponentsStarted) {
    auto mgr = createManager();
    startManager(*mgr);
    EXPECT_EQ(g_stub_start_count, 8);
}

TEST_F(ComponentsManagerTest, Start_ReportExecutionState_Success) {
    g_stub_report_has_value = true;
    auto mgr = createManager();
    EXPECT_NO_THROW(startManager(*mgr));
}

TEST_F(ComponentsManagerTest, Start_ReportExecutionState_Failure) {
    g_stub_report_has_value = false;
    auto mgr = createManager();
    EXPECT_NO_THROW(startManager(*mgr));
}

// ── stop ─────────────────────────────────────────────────────────────────

TEST_F(ComponentsManagerTest, Stop_AllComponentsStopped) {
    auto mgr = createManager();
    startManager(*mgr);
    g_stub_stop_count = 0;
    mgr->stop();
    EXPECT_EQ(g_stub_stop_count, 8);
}

TEST_F(ComponentsManagerTest, StartThenStop) {
    auto mgr = createManager();
    startManager(*mgr);
    EXPECT_NO_THROW(mgr->stop());
}

// ── reportExecutionState ─────────────────────────────────────────────────

TEST_F(ComponentsManagerTest, ReportExecutionState_ClientAvailable_Success) {
    g_stub_report_has_value = true;
    auto mgr = createManager(true);
    EXPECT_TRUE(mgr->reportExecutionState(ara::exec::ExecutionState::kRunning));
}

TEST_F(ComponentsManagerTest, ReportExecutionState_ClientAvailable_Failure) {
    g_stub_report_has_value = false;
    auto mgr = createManager(true);
    EXPECT_FALSE(mgr->reportExecutionState(ara::exec::ExecutionState::kRunning));
}

TEST_F(ComponentsManagerTest, ReportExecutionState_NullClient) {
    auto mgr = createManager(false);
    EXPECT_FALSE(mgr->reportExecutionState(ara::exec::ExecutionState::kRunning));
}

// ── Destructor ───────────────────────────────────────────────────────────

TEST_F(ComponentsManagerTest, DestroyAfterStartStop) {
    auto mgr = createManager();
    startManager(*mgr);
    mgr->stop();
    EXPECT_NO_THROW(mgr.reset());
}
