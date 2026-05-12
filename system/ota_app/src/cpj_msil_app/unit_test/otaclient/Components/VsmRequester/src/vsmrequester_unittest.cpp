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
#include "stub/vsmrequester.hpp"
#undef protected
#undef private

#include <gtest/gtest.h>

bool g_stub_proxy_ready = false;
bool g_stub_find_service_has_value = true;
bool g_stub_find_service_empty = false;
bool g_stub_instance_match = true;
bool g_stub_safety_state_ready = true;

using namespace bosch::bsw;
using namespace bosch::bsw::otaclient;

class VsmRequesterTest : public ::testing::Test {
protected:
    void SetUp() override {
        g_stub_proxy_ready = false;
        g_stub_find_service_has_value = true;
        g_stub_find_service_empty = false;
        g_stub_instance_match = true;
        g_stub_safety_state_ready = true;
        m_log = std::make_shared<swupdate::log::Logger>();
        m_per = std::make_shared<swupdate::per::Persistence>();
        m_dm  = std::make_shared<DataMgr>();
        m_event = std::make_shared<swupdate::com::Event>();
        m_paraRef = std::make_unique<ComponentParameterRef>(m_log, m_per, m_dm);
    }

    std::unique_ptr<VsmRequester> createRequester() {
        return std::make_unique<VsmRequester>(*m_paraRef, m_event);
    }

    swupdate::log::Logger::Ptr m_log;
    swupdate::per::Persistence::Ptr m_per;
    DataMgr::Ptr m_dm;
    swupdate::com::Event::Ptr m_event;
    std::unique_ptr<ComponentParameterRef> m_paraRef;
};

// ── Constructor ──────────────────────────────────────────────────────────

TEST_F(VsmRequesterTest, Constructor_DefaultState) {
    auto req = createRequester();
    EXPECT_FALSE(req->m_vehicleCheck);
    EXPECT_EQ(req->m_safetyConditions.size(), 1u);
    EXPECT_EQ(req->m_safetyConditions[0], "");
    EXPECT_EQ(req->m_safetyState.size(), 1u);
    EXPECT_EQ(req->m_safetyState[0], SafetyStatesType::NotSupported);
}

// ── Start / Stop ─────────────────────────────────────────────────────────

TEST_F(VsmRequesterTest, Start_ProxyReady) {
    g_stub_proxy_ready = true;
    auto req = createRequester();
    EXPECT_NO_THROW(req->start());
    EXPECT_NE(req->m_araproxy, nullptr);
}

TEST_F(VsmRequesterTest, Start_ProxyNotReady) {
    g_stub_proxy_ready = false;
    auto req = createRequester();
    EXPECT_NO_THROW(req->start());
    EXPECT_NE(req->m_araproxy, nullptr);
}

TEST_F(VsmRequesterTest, Stop_NoThrow) {
    auto req = createRequester();
    EXPECT_NO_THROW(req->stop());
}

TEST_F(VsmRequesterTest, StartThenStop) {
    g_stub_proxy_ready = true;
    auto req = createRequester();
    req->start();
    EXPECT_NO_THROW(req->stop());
}

// ── init ─────────────────────────────────────────────────────────────────

TEST_F(VsmRequesterTest, Init_CreatesProxy) {
    auto req = createRequester();
    req->init();
    EXPECT_NE(req->m_araproxy, nullptr);
}

TEST_F(VsmRequesterTest, Init_CalledTwice_ProxySameInstance) {
    auto req = createRequester();
    req->init();
    auto first = req->m_araproxy;
    req->init();
    EXPECT_EQ(req->m_araproxy, first);
}

// ── ToString(SafetyConditionsVectorType) ─────────────────────────────────

TEST_F(VsmRequesterTest, ToStringConditions_Empty) {
    SafetyConditionsVectorType v;
    EXPECT_EQ(ToString(v), "[]");
}

TEST_F(VsmRequesterTest, ToStringConditions_Single) {
    SafetyConditionsVectorType v{"safe"};
    EXPECT_EQ(ToString(v), "[safe]");
}

TEST_F(VsmRequesterTest, ToStringConditions_Multiple) {
    SafetyConditionsVectorType v{"notSafe", "notSupported", "safe"};
    EXPECT_EQ(ToString(v), "[notSafe, notSupported, safe]");
}

TEST_F(VsmRequesterTest, ToStringConditions_EmptyString) {
    SafetyConditionsVectorType v{""};
    EXPECT_EQ(ToString(v), "[]");
}

TEST_F(VsmRequesterTest, ToStringConditions_TwoElements) {
    SafetyConditionsVectorType v{"a", "b"};
    EXPECT_EQ(ToString(v), "[a, b]");
}

// ── ToString(SafetyStatesVectorType) ─────────────────────────────────────

TEST_F(VsmRequesterTest, ToStringStates_Empty) {
    SafetyStatesVectorType v;
    EXPECT_EQ(ToString(v), "[]");
}

TEST_F(VsmRequesterTest, ToStringStates_Safe) {
    SafetyStatesVectorType v{SafetyStatesType::Safe};
    EXPECT_EQ(ToString(v), "[Safe]");
}

TEST_F(VsmRequesterTest, ToStringStates_NotSafe) {
    SafetyStatesVectorType v{SafetyStatesType::NotSafe};
    EXPECT_EQ(ToString(v), "[NotSafe]");
}

TEST_F(VsmRequesterTest, ToStringStates_NotSupported) {
    SafetyStatesVectorType v{SafetyStatesType::NotSupported};
    EXPECT_EQ(ToString(v), "[NotSupported]");
}

TEST_F(VsmRequesterTest, ToStringStates_Multiple) {
    SafetyStatesVectorType v{SafetyStatesType::Safe, SafetyStatesType::NotSafe, SafetyStatesType::NotSupported};
    EXPECT_EQ(ToString(v), "[Safe, NotSafe, NotSupported]");
}

TEST_F(VsmRequesterTest, ToStringStates_TwoElements) {
    SafetyStatesVectorType v{SafetyStatesType::Safe, SafetyStatesType::Safe};
    EXPECT_EQ(ToString(v), "[Safe, Safe]");
}

TEST_F(VsmRequesterTest, ToStringStates_DefaultFirst) {
    SafetyStatesVectorType v{static_cast<SafetyStatesType>(255)};
    EXPECT_EQ(ToString(v), "[Unknown]");
}

TEST_F(VsmRequesterTest, ToStringStates_DefaultSecond) {
    SafetyStatesVectorType v{SafetyStatesType::Safe, static_cast<SafetyStatesType>(255)};
    EXPECT_EQ(ToString(v), "[Safe, Unknown]");
}

// ── init – error paths ──────────────────────────────────────────────────

TEST_F(VsmRequesterTest, Init_FindServiceFails) {
    g_stub_find_service_has_value = false;
    auto req = createRequester();
    req->init();
    EXPECT_EQ(req->m_araproxy, nullptr);
}

TEST_F(VsmRequesterTest, Init_EmptyHandleList) {
    g_stub_find_service_empty = true;
    auto req = createRequester();
    req->init();
    EXPECT_EQ(req->m_araproxy, nullptr);
}

TEST_F(VsmRequesterTest, Init_InstanceMismatch) {
    g_stub_instance_match = false;
    auto req = createRequester();
    req->init();
    EXPECT_EQ(req->m_araproxy, nullptr);
}

// ── sendSafetyState ──────────────────────────────────────────────────────

TEST_F(VsmRequesterTest, SendSafetyState_WithProxy) {
    auto req = createRequester();
    req->init();
    req->m_safetyState = {SafetyStatesType::Safe};
    EXPECT_NO_THROW(req->sendSafetyState());
}

TEST_F(VsmRequesterTest, SendSafetyState_Timeout) {
    auto req = createRequester();
    req->init();
    req->m_safetyState = {SafetyStatesType::Safe};
    g_stub_safety_state_ready = false;
    EXPECT_NO_THROW(req->sendSafetyState());
}

// ── safetyConditionsSubscription ─────────────────────────────────────────

TEST_F(VsmRequesterTest, SafetyConditionsSubscription_NoData) {
    auto req = createRequester();
    req->init();
    EXPECT_NO_THROW(req->safetyConditionsSubscription());
}

TEST_F(VsmRequesterTest, SafetyConditionsSubscription_NotSafe) {
    auto req = createRequester();
    req->init();
    SafetyConditionsVectorType sample{"notSafe"};
    req->m_araproxy->SafetyConditions.sample_data_ = &sample;
    req->safetyConditionsSubscription();
    EXPECT_EQ(req->m_safetyState.size(), 1u);
    EXPECT_EQ(req->m_safetyState[0], SafetyStatesType::NotSafe);
}

TEST_F(VsmRequesterTest, SafetyConditionsSubscription_NotSupported) {
    auto req = createRequester();
    req->init();
    SafetyConditionsVectorType sample{"notSupported"};
    req->m_araproxy->SafetyConditions.sample_data_ = &sample;
    req->safetyConditionsSubscription();
    EXPECT_EQ(req->m_safetyState.size(), 1u);
    EXPECT_EQ(req->m_safetyState[0], SafetyStatesType::NotSupported);
}

TEST_F(VsmRequesterTest, SafetyConditionsSubscription_Safe) {
    auto req = createRequester();
    req->init();
    SafetyConditionsVectorType sample{"safe", "alsoSafe"};
    req->m_araproxy->SafetyConditions.sample_data_ = &sample;
    req->safetyConditionsSubscription();
    EXPECT_EQ(req->m_safetyState.size(), 2u);
    EXPECT_EQ(req->m_safetyState[0], SafetyStatesType::Safe);
    EXPECT_EQ(req->m_safetyState[1], SafetyStatesType::Safe);
}

// ── logComponentName ─────────────────────────────────────────────────────

TEST_F(VsmRequesterTest, LogComponentName) {
    auto req = createRequester();
    EXPECT_STREQ(req->logComponentName(), "VsmRequester");
}

// ── Destructor ───────────────────────────────────────────────────────────

TEST_F(VsmRequesterTest, DestroyAfterStart) {
    g_stub_proxy_ready = true;
    auto req = createRequester();
    req->start();
    req->stop();
    EXPECT_NO_THROW(req.reset());
}
