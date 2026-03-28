#include "gtest/gtest.h"

#include "transfermgr.hpp"

namespace bosch
{
namespace bsw
{
namespace ucmm
{
namespace
{
ARATypes::TransferIdType makeTid(UInt8 value)
{
    ARATypes::TransferIdType tid{};
    tid[0] = value;
    return tid;
}
}  // namespace

TEST(TransferMgrTest, ReservationLifecycleTracksReservedAndRequestedItems)
{
    RsvXferMgr mgr;

    mgr.registerRsv("SWP_A");

    EXPECT_TRUE(mgr.isStartedTransfer());
    EXPECT_TRUE(mgr.isRsvd("SWP_A"));
    EXPECT_EQ(mgr.getNextSwName(), "SWP_A");

    mgr.registerRequested("SWP_A");
    EXPECT_FALSE(mgr.isRsvd("SWP_A"));
    EXPECT_TRUE(mgr.isRequested("SWP_A"));

    mgr.unregisterRequested("SWP_A");
    EXPECT_FALSE(mgr.isRequested("SWP_A"));
}

TEST(TransferMgrTest, TransferAndProcessStatusManagersTrackCompletion)
{
    XferStsMgr xferMgr;
    ProcessStsMgr processMgr;
    const auto tid = makeTid(1U);

    xferMgr.xferStarted(tid);
    EXPECT_TRUE(xferMgr.isXferring(tid));
    xferMgr.xferCompleted(tid);
    EXPECT_FALSE(xferMgr.isXferring(tid));
    EXPECT_TRUE(xferMgr.isXferred(tid));

    processMgr.processReserve(tid);
    EXPECT_TRUE(processMgr.isStartedProcess());
    ASSERT_EQ(processMgr.getRsvProcList().size(), 1U);

    processMgr.processStarted(tid);
    EXPECT_TRUE(processMgr.isStartedProcess());
    EXPECT_TRUE(processMgr.isProcessing(tid));
    processMgr.setProgress(tid, 60U);
    ASSERT_EQ(processMgr.getPercentList().size(), 1U);
    EXPECT_EQ(processMgr.getPercentList()[0], 60U);

    processMgr.processCompleted(tid);
    EXPECT_FALSE(processMgr.isProcessing(tid));
    EXPECT_TRUE(processMgr.isProcessed(tid));
    EXPECT_EQ(processMgr.getProcessedNum(), 1U);
}

TEST(TransferMgrTest, EmptyReservationMapReturnsEmptySwName)
{
    RsvXferMgr mgr;
    EXPECT_EQ(mgr.getNextSwName(), "");
    EXPECT_FALSE(mgr.isStartedTransfer());
}

TEST(TransferMgrTest, AllRsvdSwNamesReturnsAllReserved)
{
    RsvXferMgr mgr;
    mgr.registerRsv("A");
    mgr.registerRsv("B");

    auto names = mgr.allRsvdSwNames();
    EXPECT_EQ(names.size(), 2U);
}

TEST(TransferMgrTest, UnregisterRsvRemovesEntry)
{
    RsvXferMgr mgr;
    mgr.registerRsv("X");
    EXPECT_TRUE(mgr.isRsvd("X"));
    mgr.unregisterRsv("X");
    EXPECT_FALSE(mgr.isRsvd("X"));
}

TEST(TransferMgrTest, SetProgressIgnoresNonProcessingTid)
{
    ProcessStsMgr mgr;
    const auto tid = makeTid(99U);
    mgr.setProgress(tid, 50U);
    EXPECT_FALSE(mgr.isProcessing(tid));
}

TEST(TransferMgrTest, GetProcessingListReturnsActiveTids)
{
    ProcessStsMgr mgr;
    const auto tid = makeTid(5U);
    mgr.processStarted(tid);
    auto list = mgr.getProcessingList();
    ASSERT_EQ(list.size(), 1U);
    EXPECT_EQ(list[0], tid);
}

TEST(TransferMgrTest, AggregateProgressUsesTransferredAndProcessedWork)
{
    auto logger = std::make_shared<swupdate::log::Logger>();
    ComponentParameterRef paraRef(logger);
    TransferMgr mgr(paraRef, 2U, 200.0);
    const auto tid = makeTid(7U);

    mgr.xferredData(50U);
    EXPECT_EQ(mgr.getSwTransferProgress(), 25U);

    mgr.processStarted(tid);
    mgr.setProgress(tid, 50U);
    mgr.processCompleted(makeTid(8U));

    EXPECT_EQ(mgr.getSwProcessProgress(), 75U);
}

TEST(TransferMgrTest, ProcessProgressReturns100WhenAllCompleted)
{
    auto logger = std::make_shared<swupdate::log::Logger>();
    ComponentParameterRef paraRef(logger);
    TransferMgr mgr(paraRef, 1U, 100.0);
    const auto tid = makeTid(10U);

    mgr.processStarted(tid);
    mgr.processCompleted(tid);
    EXPECT_EQ(mgr.getSwProcessProgress(), 100U);
}

}  // namespace ucmm
}  // namespace bsw
}  // namespace bosch
