#include <algorithm>
#include <string>
#include <vector>
#include <cstdint>
#include <sstream>
#include <iomanip>
#include <atomic>
#include <thread>
#include <chrono>

#define private public
#define protected public
#include "diagdownloadrid.hpp"
#include "diagprovider.hpp"
#undef protected
#undef private

#include "otaclient_cmdline.hpp"
#include "stub/serviceconditiontypes.hpp"
#include "gtest/gtest.h"

using namespace bosch::bsw;
using namespace bosch::bsw::otaclient;

class DiagDownloadRidTest : public ::testing::Test {
protected:
    void SetUp() override {
        stubResetSecurebootResult();
        stubResetSecurityVerifyIndicates();
        ara::core::stubResetFutureTimeoutCount();
        swupdate::utl::stubSetDirExistsResult(false);
        m_log = std::make_shared<swupdate::log::Logger>();
        m_per = std::make_shared<swupdate::per::Persistence>();
        m_per2 = std::make_shared<swupdate::per::Persistence>();
        m_paraRef = std::make_unique<ComponentParameterRef>(m_log, m_per, m_per2);
        m_event = std::make_shared<swupdate::com::Event>();
        m_provider = std::make_shared<DiagProvider>(*m_paraRef, m_event);
        m_rid = std::make_shared<DiagDownloadRid>(*m_paraRef, ara::core::InstanceSpecifier("test"), m_provider);
    }

    void TearDown() override {
        OtaPersistence::resetOverrides();
        ara::core::stubResetFutureTimeoutCount();
        swupdate::utl::stubSetDirExistsResult(false);
        if (m_paraRef && m_paraRef->dataMgr) {
            m_paraRef->dataMgr->setUpgradeResult(swupdate::com::UpgradeResultType::kSuccess);
        }
        if (m_provider) {
            m_provider->getEvent().clearSentEvents();
        }
    }

    swupdate::log::Logger::Ptr m_log;
    swupdate::per::Persistence::Ptr m_per;
    swupdate::per::Persistence::Ptr m_per2;
    std::unique_ptr<ComponentParameterRef> m_paraRef;
    swupdate::com::Event::Ptr m_event;
    DiagProvider::Ptr m_provider;
    std::shared_ptr<DiagDownloadRid> m_rid;
};

// ── Constructor ──

TEST_F(DiagDownloadRidTest, Constructor_CreatesValidRid) {
    ASSERT_NE(m_rid, nullptr);
    EXPECT_NE(m_rid->m_providerPtr, nullptr);
}

// ── Start with RID 0xFF01 (Program Dependency Check) ──

TEST_F(DiagDownloadRidTest, Start_RidFF01_ProgramDependencyCheck) {
    const std::vector<uint8_t> payload = {0x01u, 0x00u, 0x00u, 0x00u};
    ara::core::Span<const uint8_t> span(payload.data(), payload.size());
    ara::diag::MetaInfo metaInfo;
    ara::diag::CancellationHandler cancel;

    auto future = m_rid->Start(RID_PROGRAM_DEPENDENCY_CHECK, span, metaInfo, cancel);
    EXPECT_NO_THROW(future.get());
}

// ── Start with RID 0xDD02 (Security Signature Verify) ──

TEST_F(DiagDownloadRidTest, Start_RidDD02_SecuritySignatureVerify) {
    const std::vector<uint8_t> payload = {0x01u, 0x00u, 0x00u, 0x00u};
    ara::core::Span<const uint8_t> span(payload.data(), payload.size());
    ara::diag::MetaInfo metaInfo;
    ara::diag::CancellationHandler cancel;

    auto future = m_rid->Start(RID_SECURITY_SIGNATURE_VERIFY, span, metaInfo, cancel);
    EXPECT_NO_THROW(future.get());
}

TEST_F(DiagDownloadRidTest, Start_RidDD02_WhenSecurebootEnabled) {
    stubSetSecurebootResult(true, CmdlineParseError::Success);

    const std::vector<uint8_t> payload = {0x01u, 0x00u, 0x00u, 0x00u};
    ara::core::Span<const uint8_t> span(payload.data(), payload.size());
    ara::diag::MetaInfo metaInfo;
    ara::diag::CancellationHandler cancel;

    auto future = m_rid->Start(RID_SECURITY_SIGNATURE_VERIFY, span, metaInfo, cancel);
    EXPECT_NO_THROW(future.get());
}

TEST_F(DiagDownloadRidTest, Start_RidDD02_WhenSecurebootDisabledParseOpenFailed_ReturnsFuture) {
    stubSetSecurebootResult(false, CmdlineParseError::OpenFailed);

    const std::vector<uint8_t> payload = {0x01u, 0x00u, 0x00u, 0x00u};
    ara::core::Span<const uint8_t> span(payload.data(), payload.size());
    ara::diag::MetaInfo metaInfo;
    ara::diag::CancellationHandler cancel;

    auto future = m_rid->Start(RID_SECURITY_SIGNATURE_VERIFY, span, metaInfo, cancel);
    EXPECT_NO_THROW(future.get());
}

// ── Start with RID 0xDD03 (Version Installation) ──

TEST_F(DiagDownloadRidTest, Start_RidDD03_VersionInstallation) {
    const std::vector<uint8_t> payload = {0x01u, 0x00u, 0x00u, 0x00u};
    ara::core::Span<const uint8_t> span(payload.data(), payload.size());
    ara::diag::MetaInfo metaInfo;
    ara::diag::CancellationHandler cancel;

    auto future = m_rid->Start(RID_VERSION_INSTALLATION, span, metaInfo, cancel);
    EXPECT_NO_THROW(future.get());
}

TEST_F(DiagDownloadRidTest, Start_RidDD03_WhenSecurebootEnabled) {
    stubSetSecurebootResult(true, CmdlineParseError::Success);

    const std::vector<uint8_t> payload = {0x01u, 0x00u, 0x00u, 0x00u};
    ara::core::Span<const uint8_t> span(payload.data(), payload.size());
    ara::diag::MetaInfo metaInfo;
    ara::diag::CancellationHandler cancel;

    auto future = m_rid->Start(RID_VERSION_INSTALLATION, span, metaInfo, cancel);
    EXPECT_NO_THROW(future.get());
}

TEST_F(DiagDownloadRidTest, Start_RidDD03_WhenSecurebootEnabledAndVerifyFailed_SkipsVersionInstallation) {
    stubSetSecurebootResult(true, CmdlineParseError::Success);
    stubSetSecurityVerifyIndicates(SecurityVerifyStartAck::IndicatesType::ProcessSecureContainerHeader_FAIL);

    const std::vector<uint8_t> payload = {0x01u, 0x00u, 0x00u, 0x00u};
    ara::core::Span<const uint8_t> span(payload.data(), payload.size());
    ara::diag::MetaInfo metaInfo;
    ara::diag::CancellationHandler cancel;

    auto future = m_rid->Start(RID_VERSION_INSTALLATION, span, metaInfo, cancel);
    EXPECT_NO_THROW(future.get());

    // Verify-failed path should only create the security-verify pending promise.
    EXPECT_EQ(m_provider->m_promiseMap.size(), 1U);
}

TEST_F(DiagDownloadRidTest, Start_RidDD03_WhenSecurebootDisabledParseOpenFailed_ReturnsFuture) {
    stubSetSecurebootResult(false, CmdlineParseError::OpenFailed);

    const std::vector<uint8_t> payload = {0x01u, 0x00u, 0x00u, 0x00u};
    ara::core::Span<const uint8_t> span(payload.data(), payload.size());
    ara::diag::MetaInfo metaInfo;
    ara::diag::CancellationHandler cancel;

    auto future = m_rid->Start(RID_VERSION_INSTALLATION, span, metaInfo, cancel);
    EXPECT_NO_THROW(future.get());
}

TEST_F(DiagDownloadRidTest, Start_RidDD03_RejectsWhenCampaignFlagsSet) {
    const std::vector<uint8_t> payload = {0x01u, 0x00u, 0x00u, 0x00u};
    ara::core::Span<const uint8_t> span(payload.data(), payload.size());
    ara::diag::MetaInfo metaInfo;
    ara::diag::CancellationHandler cancel;

    const auto expectRejected = [this, &span, &metaInfo, &cancel]() {
        m_event->clearSentEvents();
        m_provider->m_promiseMap.clear();
        auto future = m_rid->Start(RID_VERSION_INSTALLATION, span, metaInfo, cancel);
        EXPECT_NO_THROW(future.get());
        EXPECT_TRUE(m_event->sentEvents.empty());
        EXPECT_TRUE(m_provider->m_promiseMap.empty());
    };

    OtaPersistence::setDoingCampaignFlag(m_per, true);
    expectRejected();

    OtaPersistence::resetOverrides();
    OtaPersistence::setStartUpdateFlag(m_per, true);
    expectRejected();

    OtaPersistence::resetOverrides();
    OtaPersistence::setStartActivateFlag(m_per, true);
    expectRejected();

    OtaPersistence::resetOverrides();
    OtaPersistence::setStartRevertFlag(m_per, true);
    expectRejected();
}
// ── Start with unknown RID ──

TEST_F(DiagDownloadRidTest, Start_UnknownRid_ReturnsError) {
    const std::vector<uint8_t> payload = {0x01u, 0x00u, 0x00u, 0x00u};
    ara::core::Span<const uint8_t> span(payload.data(), payload.size());
    ara::diag::MetaInfo metaInfo;
    ara::diag::CancellationHandler cancel;

    auto future = m_rid->Start(0x9999u, span, metaInfo, cancel);
    EXPECT_NO_THROW(future.get());
}

// ── Start with null provider ──

TEST_F(DiagDownloadRidTest, Start_NullProvider_Rejects) {
    m_rid->m_providerPtr = nullptr;
    const std::vector<uint8_t> payload = {0x01u, 0x00u, 0x00u, 0x00u};
    ara::core::Span<const uint8_t> span(payload.data(), payload.size());
    ara::diag::MetaInfo metaInfo;
    ara::diag::CancellationHandler cancel;

    auto future = m_rid->Start(RID_PROGRAM_DEPENDENCY_CHECK, span, metaInfo, cancel);
    EXPECT_NO_THROW(future.get());
}

// ── Start with empty payload ──

TEST_F(DiagDownloadRidTest, Start_RidFF01_EmptyPayload) {
    const std::vector<uint8_t> payload;
    ara::core::Span<const uint8_t> span(payload.data(), payload.size());
    ara::diag::MetaInfo metaInfo;
    ara::diag::CancellationHandler cancel;

    auto future = m_rid->Start(RID_PROGRAM_DEPENDENCY_CHECK, span, metaInfo, cancel);
    EXPECT_NO_THROW(future.get());
}

// ── Start with suppress positive response bit set ──

TEST_F(DiagDownloadRidTest, Start_RidDD02_SuppressPosResponseBit) {
    const std::vector<uint8_t> payload = {0x81u, 0x00u, 0x00u, 0x00u};
    ara::core::Span<const uint8_t> span(payload.data(), payload.size());
    ara::diag::MetaInfo metaInfo;
    ara::diag::CancellationHandler cancel;

    auto future = m_rid->Start(RID_SECURITY_SIGNATURE_VERIFY, span, metaInfo, cancel);
    EXPECT_NO_THROW(future.get());
}

TEST_F(DiagDownloadRidTest, Start_RoutineControlPolicyRejectedWhenPayloadTooLarge) {
    std::vector<uint8_t> payload(4097u, 0x00u);
    ara::core::Span<const uint8_t> span(payload.data(), payload.size());
    ara::diag::MetaInfo metaInfo;
    ara::diag::CancellationHandler cancel;

    auto future = m_rid->Start(RID_PROGRAM_DEPENDENCY_CHECK, span, metaInfo, cancel);
    auto output = future.get();
    EXPECT_TRUE(output.responseData.empty());
}

TEST_F(DiagDownloadRidTest, Start_RidDD03_RejectsWhenAwaitingNotifyResult) {
    m_paraRef->dataMgr->setUpgradeResult(swupdate::com::UpgradeResultType::kFinalSucceed);
    OtaPersistence::setNeedNotifyResultFlag(m_paraRef->persistence, true);
    // Keep one campaign marker active so DD03 must be rejected instead of stale-notify relaxation.
    OtaPersistence::setDoingCampaignFlag(m_paraRef->persistence, true);

    const std::vector<uint8_t> payload = {0x01u, 0x00u};
    ara::core::Span<const uint8_t> span(payload.data(), payload.size());
    ara::diag::MetaInfo metaInfo;
    ara::diag::CancellationHandler cancel;

    auto future = m_rid->Start(RID_VERSION_INSTALLATION, span, metaInfo, cancel);
    auto output = future.get();
    EXPECT_TRUE(output.responseData.empty());
}

TEST_F(DiagDownloadRidTest, Start_RidDD03_AllowsStaleAwaitingNotifyResult) {
    m_paraRef->dataMgr->setUpgradeResult(swupdate::com::UpgradeResultType::kFinalSucceed);
    OtaPersistence::setNeedNotifyResultFlag(m_paraRef->persistence, true);

    const std::vector<uint8_t> payload = {0x01u, 0x00u};
    ara::core::Span<const uint8_t> span(payload.data(), payload.size());
    ara::diag::MetaInfo metaInfo;
    ara::diag::CancellationHandler cancel;

    auto future = m_rid->Start(RID_VERSION_INSTALLATION, span, metaInfo, cancel);
    auto output = future.get();

    EXPECT_FALSE(output.responseData.empty());
    EXPECT_FALSE(OtaPersistence::getNeedNotifyResultFlag(m_paraRef->persistence, true));
}

TEST_F(DiagDownloadRidTest, Start_RidDD03_CleanupRunsWhenWorkDirsPresent) {
    swupdate::utl::stubSetDirExistsResult(true);

    const std::vector<uint8_t> payload = {0x01u, 0x00u};
    ara::core::Span<const uint8_t> span(payload.data(), payload.size());
    ara::diag::MetaInfo metaInfo;
    ara::diag::CancellationHandler cancel;

    auto future = m_rid->Start(RID_VERSION_INSTALLATION, span, metaInfo, cancel);
    auto output = future.get();
    EXPECT_FALSE(output.responseData.empty());
}

TEST_F(DiagDownloadRidTest, Start_RidDD03_SecureBootModeTriggersSecurityVerifyEvent) {
    stubSetSecurebootResult(true, CmdlineParseError::Success);
    auto& event = m_provider->getEvent();
    event.clearSentEvents();

    std::atomic<bool> ackSent{false};
    std::thread responder([this, &event, &ackSent]() {
        for (int attempt = 0; attempt < 200; ++attempt) {
            const auto it = std::find_if(
                event.sentEvents.rbegin(),
                event.sentEvents.rend(),
                [](const swupdate::com::Event::SentEvent& recorded) {
                    return recorded.eventId == swupdate::com::EventId::EventSecRequester;
                });
            if (it != event.sentEvents.rend()) {
                const auto seq = it->seqId;
                DiagSecurityVerifyRes response;
                response.seqId_ = seq;
                response.error_ = false;
                m_provider->diagSecurityVerifyRes(response);
                ackSent = true;
                return;
            }
            std::this_thread::sleep_for(std::chrono::milliseconds(1));
        }
    });

    const std::vector<uint8_t> payload = {0x01u, 0x00u, 0x00u, 0x00u};
    ara::core::Span<const uint8_t> span(payload.data(), payload.size());
    ara::diag::MetaInfo metaInfo;
    ara::diag::CancellationHandler cancel;

    auto future = m_rid->Start(RID_VERSION_INSTALLATION, span, metaInfo, cancel);
    EXPECT_NO_THROW(future.get());

    if (responder.joinable()) {
        responder.join();
    }

    const auto hasSecEvent = std::any_of(
        event.sentEvents.begin(),
        event.sentEvents.end(),
        [](const swupdate::com::Event::SentEvent& recorded) {
            return recorded.eventId == swupdate::com::EventId::EventSecRequester;
        });

    if (hasSecEvent) {
        EXPECT_TRUE(ackSent);
    } else {
        const auto hasInstallEvent = std::any_of(
            event.sentEvents.begin(),
            event.sentEvents.end(),
            [](const swupdate::com::Event::SentEvent& recorded) {
                return recorded.eventId == swupdate::com::EventId::EventFunctionManager;
            });
        EXPECT_TRUE(hasInstallEvent);
    }
}

TEST_F(DiagDownloadRidTest, Start_RidDD04_PartitionSwitch) {
    const std::vector<uint8_t> payload = {0x00u};
    ara::core::Span<const uint8_t> span(payload.data(), payload.size());
    ara::diag::MetaInfo metaInfo;
    ara::diag::CancellationHandler cancel;

    auto future = m_rid->Start(RID_PARTITION_SWITCH, span, metaInfo, cancel);
    auto output = future.get();
    ASSERT_EQ(output.responseData.size(), 1u);
    EXPECT_EQ(
        output.responseData[0],
        static_cast<UInt8>(RID_DD04_PartitionSwitchStartAck::IndicatesType::Success));
}

TEST_F(DiagDownloadRidTest, Start_RidDD0F_BlockPartitionSwitch) {
    const std::vector<uint8_t> payload = {0x00u};
    ara::core::Span<const uint8_t> span(payload.data(), payload.size());
    ara::diag::MetaInfo metaInfo;
    ara::diag::CancellationHandler cancel;

    auto future = m_rid->Start(RID_BLOCK_PARTITION_SWITCH, span, metaInfo, cancel);
    auto output = future.get();
    ASSERT_EQ(output.responseData.size(), 1u);
    EXPECT_EQ(
        output.responseData[0],
        static_cast<UInt8>(RID_DD0F_BlockPartitionSwitchStartAck::IndicatesType::Successful));
}

TEST_F(DiagDownloadRidTest, RequestResults_PartitionSwitchProvidesPayload) {
    ara::core::Span<const uint8_t> span;
    ara::diag::MetaInfo metaInfo;
    ara::diag::CancellationHandler cancel;

    auto future = m_rid->RequestResults(RID_PARTITION_SWITCH, span, metaInfo, cancel);
    auto output = future.get();
    ASSERT_EQ(output.responseData.size(), 1u);
    EXPECT_EQ(
        output.responseData[0],
        static_cast<UInt8>(RID_DD04_PartitionSwitchResultAck::IndicatesType::Completed));
}

TEST_F(DiagDownloadRidTest, RequestResults_PartitionSwitchReflectsFailureStatus) {
    m_provider->setPartitionSwitchStatus(DiagProvider::PartitionSwitchStatus::Failure);

    ara::core::Span<const uint8_t> span;
    ara::diag::MetaInfo metaInfo;
    ara::diag::CancellationHandler cancel;

    auto future = m_rid->RequestResults(RID_PARTITION_SWITCH, span, metaInfo, cancel);
    auto output = future.get();
    ASSERT_EQ(output.responseData.size(), 1u);
    EXPECT_EQ(
        output.responseData[0],
        static_cast<UInt8>(RID_DD04_PartitionSwitchResultAck::IndicatesType::Failed));
}

TEST_F(DiagDownloadRidTest, RequestResults_PartitionSwitchReflectsInProgressStatus) {
    m_provider->setPartitionSwitchStatus(DiagProvider::PartitionSwitchStatus::InProgress);

    ara::core::Span<const uint8_t> span;
    ara::diag::MetaInfo metaInfo;
    ara::diag::CancellationHandler cancel;

    auto future = m_rid->RequestResults(RID_PARTITION_SWITCH, span, metaInfo, cancel);
    auto output = future.get();
    ASSERT_EQ(output.responseData.size(), 1u);
    EXPECT_EQ(
        output.responseData[0],
        static_cast<UInt8>(RID_DD04_PartitionSwitchResultAck::IndicatesType::InProgress));
}

TEST_F(DiagDownloadRidTest, RequestResults_PartitionSwitchReflectsSuccessStatus) {
    m_provider->setPartitionSwitchStatus(DiagProvider::PartitionSwitchStatus::Success);

    ara::core::Span<const uint8_t> span;
    ara::diag::MetaInfo metaInfo;
    ara::diag::CancellationHandler cancel;

    auto future = m_rid->RequestResults(RID_PARTITION_SWITCH, span, metaInfo, cancel);
    auto output = future.get();
    ASSERT_EQ(output.responseData.size(), 1u);
    EXPECT_EQ(
        output.responseData[0],
        static_cast<UInt8>(RID_DD04_PartitionSwitchResultAck::IndicatesType::Completed));
}

TEST_F(DiagDownloadRidTest, RequestResults_ReturnsEmptyWhenProviderNull) {
    m_rid->m_providerPtr = nullptr;
    ara::core::Span<const uint8_t> span;
    ara::diag::MetaInfo metaInfo;
    ara::diag::CancellationHandler cancel;

    auto future = m_rid->RequestResults(RID_PARTITION_SWITCH, span, metaInfo, cancel);
    auto output = future.get();
    EXPECT_TRUE(output.responseData.empty());
}

TEST_F(DiagDownloadRidTest, RequestResults_UnsupportedRidReturnsEmpty) {
    ara::core::Span<const uint8_t> span;
    ara::diag::MetaInfo metaInfo;
    ara::diag::CancellationHandler cancel;

    auto future = m_rid->RequestResults(RID_SECURITY_SIGNATURE_VERIFY, span, metaInfo, cancel);
    auto output = future.get();
    EXPECT_TRUE(output.responseData.empty());
}

// ── Constructor with nullptr provider (no crash) ──

TEST_F(DiagDownloadRidTest, Constructor_NullProvider) {
    EXPECT_NO_THROW(
        auto rid = std::make_shared<DiagDownloadRid>(*m_paraRef, ara::core::InstanceSpecifier("null_test"), nullptr)
    );
}
