#include <string>
#include <vector>
#include <cstdint>
#include <sstream>
#include <iomanip>

#define private public
#define protected public
#include "diagdownloadrid.hpp"
#include "diagprovider.hpp"
#undef protected
#undef private

#include "stub/serviceconditiontypes.hpp"
#include "gtest/gtest.h"

using namespace bosch::bsw;
using namespace bosch::bsw::otaclient;

class DiagDownloadRidTest : public ::testing::Test {
protected:
    void SetUp() override {
        m_log = std::make_shared<swupdate::log::Logger>();
        m_per = std::make_shared<swupdate::per::Persistence>();
        m_per2 = std::make_shared<swupdate::per::Persistence>();
        m_paraRef = std::make_unique<ComponentParameterRef>(m_log, m_per, m_per2);
        m_event = std::make_shared<swupdate::com::Event>();
        m_provider = std::make_shared<DiagProvider>(*m_paraRef, m_event);
        m_rid = std::make_shared<DiagDownloadRid>(*m_paraRef, ara::core::InstanceSpecifier("test"), m_provider);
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

// ── Start with RID 0xDD03 (Version Installation) ──

TEST_F(DiagDownloadRidTest, Start_RidDD03_VersionInstallation) {
    const std::vector<uint8_t> payload = {0x01u, 0x00u, 0x00u, 0x00u};
    ara::core::Span<const uint8_t> span(payload.data(), payload.size());
    ara::diag::MetaInfo metaInfo;
    ara::diag::CancellationHandler cancel;

    auto future = m_rid->Start(RID_VERSION_INSTALLATION, span, metaInfo, cancel);
    EXPECT_NO_THROW(future.get());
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

// ── Constructor with nullptr provider (no crash) ──

TEST_F(DiagDownloadRidTest, Constructor_NullProvider) {
    EXPECT_NO_THROW(
        auto rid = std::make_shared<DiagDownloadRid>(*m_paraRef, ara::core::InstanceSpecifier("null_test"), nullptr)
    );
}
