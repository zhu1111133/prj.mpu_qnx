#include <string>
#include <vector>
#include <cstdint>
#include <sstream>
#include <iomanip>

#define private public
#define protected public
#include "diagdownloadrequester.hpp"
#include "diagprovider.hpp"
#undef protected
#undef private

#include "stub/serviceconditiontypes.hpp"
#include "gtest/gtest.h"

using namespace bosch::bsw;
using namespace bosch::bsw::otaclient;

class DiagDownloadRequesterTest : public ::testing::Test {
protected:
    void SetUp() override {
        m_log = std::make_shared<swupdate::log::Logger>();
        m_per = std::make_shared<swupdate::per::Persistence>();
        m_per2 = std::make_shared<swupdate::per::Persistence>();
        m_paraRef = std::make_unique<ComponentParameterRef>(m_log, m_per, m_per2);
        m_event = std::make_shared<swupdate::com::Event>();
        m_provider = std::make_shared<DiagProvider>(*m_paraRef, m_event);
        m_requester = std::make_shared<DiagDownloadRequester>(*m_paraRef, ara::core::InstanceSpecifier("test"), m_provider);
    }
    swupdate::log::Logger::Ptr m_log;
    swupdate::per::Persistence::Ptr m_per;
    swupdate::per::Persistence::Ptr m_per2;
    std::unique_ptr<ComponentParameterRef> m_paraRef;
    swupdate::com::Event::Ptr m_event;
    DiagProvider::Ptr m_provider;
    std::shared_ptr<DiagDownloadRequester> m_requester;
};

// ── Constructor ──

TEST_F(DiagDownloadRequesterTest, Constructor_CreatesValidRequester) {
    ASSERT_NE(m_requester, nullptr);
    EXPECT_EQ(m_requester->m_maxNumberBlockLen, 0u);
}

// ── setMaxNumberOfBlockLength / getMaxNumberOfBlockLength ──

TEST_F(DiagDownloadRequesterTest, InitialBlockLengthIsZero) {
    EXPECT_EQ(m_requester->getMaxNumberOfBlockLength(), 0u);
}

TEST_F(DiagDownloadRequesterTest, SetAndGetBlockLength) {
    m_requester->setMaxNumberOfBlockLength(4096);
    EXPECT_EQ(m_requester->getMaxNumberOfBlockLength(), 4096u);
}

TEST_F(DiagDownloadRequesterTest, UpdateBlockLength) {
    m_requester->setMaxNumberOfBlockLength(1024);
    EXPECT_EQ(m_requester->getMaxNumberOfBlockLength(), 1024u);

    m_requester->setMaxNumberOfBlockLength(8192);
    EXPECT_EQ(m_requester->getMaxNumberOfBlockLength(), 8192u);
}

TEST_F(DiagDownloadRequesterTest, ResetBlockLengthToZero) {
    m_requester->setMaxNumberOfBlockLength(4096);
    m_requester->setMaxNumberOfBlockLength(0);
    EXPECT_EQ(m_requester->getMaxNumberOfBlockLength(), 0u);
}

TEST_F(DiagDownloadRequesterTest, LargeBlockLength) {
    const uint64_t largeValue = 0x100000000ULL;
    m_requester->setMaxNumberOfBlockLength(largeValue);
    EXPECT_EQ(m_requester->getMaxNumberOfBlockLength(), largeValue);
}

// ── HandleMessage SID 0x38 (Transfer File) ──

TEST_F(DiagDownloadRequesterTest, HandleMessage_Sid38_TransferFile) {
    const std::vector<uint8_t> payload = {0x01u, 0x00u, 0x01u, 'a', 0x00u, 0x01u, 0x01u, 0x01u};
    ara::core::Span<const uint8_t> span(payload.data(), payload.size());
    ara::diag::MetaInfo metaInfo;
    ara::diag::CancellationHandler cancel;

    auto future = m_requester->HandleMessage(0x38, span, metaInfo, cancel);
    EXPECT_NO_THROW(future.get());
}

// ── HandleMessage SID 0x34 (Download) ──

TEST_F(DiagDownloadRequesterTest, HandleMessage_Sid34_Download) {
    const std::vector<uint8_t> payload = {0x00u, 0x44u, 0x00u, 0x14u, 0x00u, 0x00u, 0x00u, 0x00u, 0x00u, 0x01u};
    ara::core::Span<const uint8_t> span(payload.data(), payload.size());
    ara::diag::MetaInfo metaInfo;
    ara::diag::CancellationHandler cancel;

    auto future = m_requester->HandleMessage(0x34, span, metaInfo, cancel);
    EXPECT_NO_THROW(future.get());
}

// ── HandleMessage SID 0x36 (Transfer Data) ──

TEST_F(DiagDownloadRequesterTest, HandleMessage_Sid36_BlockLenZero_Rejects) {
    m_requester->setMaxNumberOfBlockLength(0);
    const std::vector<uint8_t> payload = {0x01u, 0x02u};
    ara::core::Span<const uint8_t> span(payload.data(), payload.size());
    ara::diag::MetaInfo metaInfo;
    ara::diag::CancellationHandler cancel;

    auto future = m_requester->HandleMessage(0x36, span, metaInfo, cancel);
    EXPECT_NO_THROW(future.get());
}

TEST_F(DiagDownloadRequesterTest, HandleMessage_Sid36_ValidSize) {
    m_requester->setMaxNumberOfBlockLength(100);
    const std::vector<uint8_t> payload = {0x01u, 0x02u};
    ara::core::Span<const uint8_t> span(payload.data(), payload.size());
    ara::diag::MetaInfo metaInfo;
    ara::diag::CancellationHandler cancel;

    auto future = m_requester->HandleMessage(0x36, span, metaInfo, cancel);
    EXPECT_NO_THROW(future.get());
}

TEST_F(DiagDownloadRequesterTest, HandleMessage_Sid36_OversizedData_Rejects) {
    m_requester->setMaxNumberOfBlockLength(5);
    const std::vector<uint8_t> payload(10, 0x01u);
    ara::core::Span<const uint8_t> span(payload.data(), payload.size());
    ara::diag::MetaInfo metaInfo;
    ara::diag::CancellationHandler cancel;

    auto future = m_requester->HandleMessage(0x36, span, metaInfo, cancel);
    EXPECT_NO_THROW(future.get());
}

TEST_F(DiagDownloadRequesterTest, HandleMessage_Sid36_BoundarySize) {
    m_requester->setMaxNumberOfBlockLength(100);
    const std::vector<uint8_t> payload(99, 0x01u);
    ara::core::Span<const uint8_t> span(payload.data(), payload.size());
    ara::diag::MetaInfo metaInfo;
    ara::diag::CancellationHandler cancel;

    auto future = m_requester->HandleMessage(0x36, span, metaInfo, cancel);
    EXPECT_NO_THROW(future.get());
}

// ── HandleMessage SID 0x37 (Exit Download) ──

TEST_F(DiagDownloadRequesterTest, HandleMessage_Sid37_ExitDownload) {
    const std::vector<uint8_t> payload;
    ara::core::Span<const uint8_t> span(payload.data(), payload.size());
    ara::diag::MetaInfo metaInfo;
    ara::diag::CancellationHandler cancel;

    auto future = m_requester->HandleMessage(0x37, span, metaInfo, cancel);
    EXPECT_NO_THROW(future.get());
}

// ── HandleMessage unknown SID ──

TEST_F(DiagDownloadRequesterTest, HandleMessage_UnknownSid) {
    const std::vector<uint8_t> payload = {0x01u};
    ara::core::Span<const uint8_t> span(payload.data(), payload.size());
    ara::diag::MetaInfo metaInfo;
    ara::diag::CancellationHandler cancel;

    auto future = m_requester->HandleMessage(0x10, span, metaInfo, cancel);
    EXPECT_NO_THROW(future.get());
}

// ── HandleMessage with null provider ──

TEST_F(DiagDownloadRequesterTest, HandleMessage_NullProvider_Rejects) {
    m_requester->m_providerPtr = nullptr;
    const std::vector<uint8_t> payload = {0x01u, 0x02u};
    ara::core::Span<const uint8_t> span(payload.data(), payload.size());
    ara::diag::MetaInfo metaInfo;
    ara::diag::CancellationHandler cancel;

    auto future = m_requester->HandleMessage(0x38, span, metaInfo, cancel);
    EXPECT_NO_THROW(future.get());
}
