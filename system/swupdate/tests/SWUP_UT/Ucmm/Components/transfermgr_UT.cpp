

/// ==============================================================================
/// C O P Y R I G H T
/// ------------------------------------------------------------------------------
/// Copyright (c) 2023 by Robert Bosch GmbH. All rights reserved.
///
/// The reproduction, distribution and utilization of this file as
/// well as the communication of its contents to others without express
/// authorization is prohibited. Offenders will be held liable for the
/// payment of damages. All rights reserved in the event of the grant
/// of a patent, utility model or design.
/// ==============================================================================

/// @file         tests/SWUP_UT/Ucmm/Components/transfermgr_UT.cpp
/// @brief
/// @copyright    Robert Bosch GmbH 2023
/// @author       IGE1SZH
/// @version
/// @remarks

#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wctor-dtor-privacy"
#pragma GCC diagnostic ignored "-Wsign-compare"
#include <gtest/gtest.h>
#pragma GCC diagnostic pop
#include <memory>

#define private public

#include "typesdefine.hpp"
#include "aratypes.hpp"
#include "logger.hpp"
#include "consolechannel.hpp"
#include "logcontextcapturer.hpp"
#include "monkey.hpp"
#include "componentParameterRef.hpp"
#include "commonconst.hpp"
#include "transfermgr.hpp"
#include "persistence.hpp"
#include "vehicle_package_manifest_types.hpp"
#include "jsonpersistence.hpp"

namespace bosch
{
namespace bsw
{
namespace swupdate_ut
{
using namespace bosch::bsw::ucmm;
using namespace bosch::bsw::swupdate::log;
using namespace bosch::bsw::ucmm::mnf_parser;
using namespace bosch::bsw::swupdate::per;

class RsvXferMgrTest : public ::testing::Test
{
protected:
    void SetUp() override
    {
        m_rsvXferMgr = std::make_unique<RsvXferMgr>();
    }

    void TearDown() override
    {
        m_rsvXferMgr.reset();
    }
    std::unique_ptr<RsvXferMgr> m_rsvXferMgr;
};

class XferStsMgrTest : public testing::Test
{
protected:
    void SetUp() override
    {
        tid = {0};
    }

    void TearDown() override
    {
    }

    XferStsMgr xferStsMgr;
    ARATypes::TransferIdType tid;
};

class ProcessStsMgrTest : public testing::Test
{
protected:
    void SetUp() override
    {
        tid = {0};
    }

    void TearDown() override
    {
    }

    ProcessStsMgr processStsMgr;
    ARATypes::TransferIdType tid;
};

class TransferMgrTest : public ::testing::Test
{
public:
    virtual void TearDown()
    {
        STUB;
        dataMgr.reset();
        logger.reset();
        transferMgr.reset();
        persistence.reset();
        delete parameterRef;
    }

    virtual void SetUp()
    {
        STUB;
        ConsoleChannel::Ptr consoleChannel = std::make_unique<ConsoleChannel>(String("ConsoleChannel"), LogLevel::LInfo);
        logger = Logger::get();
        logger->add(consoleChannel);
        logger->setLevel(LogLevel::LTrace);

        persistence = std::make_shared<JsonPersistence>(String("./ucmm.db"));
        dataMgr = std::make_shared<DataMgr>(logger);
        parameterRef = new ComponentParameterRef{logger, persistence, dataMgr};
        transferMgr = std::make_shared<TransferMgr>(*parameterRef, 3, 3000000);
    }
    DataMgr::Ptr dataMgr{nullptr};
    Logger::Ptr logger{nullptr};
    std::shared_ptr<TransferMgr> transferMgr{nullptr};
    Persistence::Ptr persistence{nullptr};
    ComponentParameterRef* parameterRef{nullptr};
};

TEST_F(RsvXferMgrTest, IsStartedTransfer_DefaultValue)
{
    bool result = m_rsvXferMgr->isStartedTransfer();
    EXPECT_FALSE(result);
}

TEST_F(RsvXferMgrTest, RegisterRsv)
{
    SwNameType name = "Package1";
    m_rsvXferMgr->registerRsv(name);
    bool result = m_rsvXferMgr->isStartedTransfer();
    EXPECT_TRUE(result);
}

TEST_F(RsvXferMgrTest, IsRsvd_NotReserved)
{
    SwNameType name = "Package1";
    bool result = m_rsvXferMgr->isRsvd(name);
    EXPECT_FALSE(result);
}

TEST_F(RsvXferMgrTest, IsRsvd_Reserved)
{
    SwNameType name = "Package1";
    m_rsvXferMgr->registerRsv(name);
    bool result = m_rsvXferMgr->isRsvd(name);
    EXPECT_TRUE(result);
}

TEST_F(RsvXferMgrTest, UnregisterRsv)
{
    SwNameType name = "Package1";
    m_rsvXferMgr->registerRsv(name);
    m_rsvXferMgr->unregisterRsv(name);
    bool result = m_rsvXferMgr->isRsvd(name);
    EXPECT_FALSE(result);
}

TEST_F(RsvXferMgrTest, GetNextSwName_EmptyQueue)
{
    SwNameType result = m_rsvXferMgr->getNextSwName();
    EXPECT_EQ(result, SwNameType(""));
}

TEST_F(RsvXferMgrTest, GetNextSwName_NonEmptyQueue)
{
    SwNameType name1 = "Package1";
    SwNameType name2 = "Package2";
    m_rsvXferMgr->registerRsv(name1);
    m_rsvXferMgr->registerRsv(name2);

    SwNameType result = m_rsvXferMgr->getNextSwName();
    EXPECT_EQ(result, name1);
}

TEST_F(RsvXferMgrTest, AllRsvdSwNames_Empty)
{
    Vector<SwNameType> result = m_rsvXferMgr->allRsvdSwNames();
    EXPECT_TRUE(result.empty());
}

TEST_F(RsvXferMgrTest, AllRsvdSwNames_NonEmpty)
{
    SwNameType name1 = "Package1";
    SwNameType name2 = "Package2";
    m_rsvXferMgr->registerRsv(name1);
    m_rsvXferMgr->registerRsv(name2);

    Vector<SwNameType> result = m_rsvXferMgr->allRsvdSwNames();
    EXPECT_EQ(result.size(), 2);
    EXPECT_TRUE(std::find(result.begin(), result.end(), name1) != result.end());
    EXPECT_TRUE(std::find(result.begin(), result.end(), name2) != result.end());
}

TEST_F(RsvXferMgrTest, RegisterRequested)
{
    SwNameType name = "Package1";
    m_rsvXferMgr->registerRsv(name);
    m_rsvXferMgr->registerRequested(name);
    bool result1 = m_rsvXferMgr->isRsvd(name);
    bool result2 = m_rsvXferMgr->isRequested(name);
    EXPECT_FALSE(result1);
    EXPECT_TRUE(result2);
}

TEST_F(RsvXferMgrTest, UnregisterRequested)
{
    SwNameType name = "Package1";
    m_rsvXferMgr->registerRequested(name);
    m_rsvXferMgr->unregisterRequested(name);
    bool result = m_rsvXferMgr->isRequested(name);
    EXPECT_FALSE(result);
}

TEST_F(RsvXferMgrTest, IsRequested_NotRequested)
{
    SwNameType name = "Package1";
    bool result = m_rsvXferMgr->isRequested(name);
    EXPECT_FALSE(result);
}

TEST_F(RsvXferMgrTest, IsRequested_Requested)
{
    SwNameType name = "Package1";
    m_rsvXferMgr->registerRequested(name);
    bool result = m_rsvXferMgr->isRequested(name);
    EXPECT_TRUE(result);
}

TEST_F(XferStsMgrTest, IsXferring)
{
    // Test when the transfer is not in progress
    EXPECT_FALSE(xferStsMgr.isXferring(tid));

    // Test when the transfer is in progress
    xferStsMgr.xferStarted(tid);
    EXPECT_TRUE(xferStsMgr.isXferring(tid));
}

TEST_F(XferStsMgrTest, IsXferred)
{
    // Test when the transfer is not completed
    EXPECT_FALSE(xferStsMgr.isXferred(tid));

    // Test when the transfer is completed
    xferStsMgr.xferStarted(tid);
    xferStsMgr.xferCompleted(tid);
    EXPECT_TRUE(xferStsMgr.isXferred(tid));
}

TEST_F(XferStsMgrTest, XferStarted)
{
    // Test if the transfer is marked as in progress
    xferStsMgr.xferStarted(tid);
    EXPECT_TRUE(xferStsMgr.isXferring(tid));
}

TEST_F(XferStsMgrTest, XferCompleted)
{
    // Test if the transfer is marked as completed
    xferStsMgr.xferStarted(tid);
    xferStsMgr.xferCompleted(tid);
    EXPECT_FALSE(xferStsMgr.isXferring(tid));
    EXPECT_TRUE(xferStsMgr.isXferred(tid));
}

TEST_F(ProcessStsMgrTest, IsStartedProcess)
{
    EXPECT_FALSE(processStsMgr.isStartedProcess());

    processStsMgr.processReserve(tid);
    EXPECT_TRUE(processStsMgr.isStartedProcess());
}

TEST_F(ProcessStsMgrTest, IsProcessing)
{
    EXPECT_FALSE(processStsMgr.isProcessing(tid));

    processStsMgr.processStarted(tid);
    EXPECT_TRUE(processStsMgr.isProcessing(tid));
}

TEST_F(ProcessStsMgrTest, IsProcessed)
{
    EXPECT_FALSE(processStsMgr.isProcessed(tid));

    processStsMgr.processStarted(tid);
    processStsMgr.processCompleted(tid);
    EXPECT_TRUE(processStsMgr.isProcessed(tid));
}

TEST_F(ProcessStsMgrTest, GetRsvProcList)
{
    ARATypes::TransferIdType tid1 = {1};
    ARATypes::TransferIdType tid2 = {2};
    processStsMgr.processReserve(tid1);
    processStsMgr.processReserve(tid2);

    RsvProcList rsvProcList = processStsMgr.getRsvProcList();
    EXPECT_EQ(rsvProcList.size(), 2U);
    EXPECT_TRUE(std::find(rsvProcList.begin(), rsvProcList.end(), tid1) != rsvProcList.end());
    EXPECT_TRUE(std::find(rsvProcList.begin(), rsvProcList.end(), tid2) != rsvProcList.end());
}

TEST_F(ProcessStsMgrTest, GetProcessingList)
{
    ARATypes::TransferIdType tid1 = {1};
    ARATypes::TransferIdType tid2 = {2};
    processStsMgr.processStarted(tid1);
    processStsMgr.processStarted(tid2);

    ProcessingList processingList = processStsMgr.getProcessingList();
    EXPECT_EQ(processingList.size(), 2U);
    EXPECT_TRUE(std::find(processingList.begin(), processingList.end(), tid1) != processingList.end());
    EXPECT_TRUE(std::find(processingList.begin(), processingList.end(), tid2) != processingList.end());
}

TEST_F(ProcessStsMgrTest, GetPercentList)
{
    ARATypes::TransferIdType tid1 = {1};
    ARATypes::TransferIdType tid2 = {2};
    processStsMgr.processStarted(tid1);
    processStsMgr.processStarted(tid2);
    processStsMgr.setProgress(tid1, 50);
    processStsMgr.setProgress(tid2, 75);

    PercentList percentList = processStsMgr.getPercentList();
    EXPECT_EQ(percentList.size(), 2U);

    EXPECT_EQ(percentList[0], 50);
    EXPECT_EQ(percentList[1], 75);
}

TEST_F(ProcessStsMgrTest, GetProcessedNum)
{
    EXPECT_EQ(processStsMgr.getProcessedNum(), 0);

    ARATypes::TransferIdType tid1 = {1};
    ARATypes::TransferIdType tid2 = {2};
    processStsMgr.processStarted(tid1);
    processStsMgr.processStarted(tid2);
    processStsMgr.processCompleted(tid1);

    EXPECT_EQ(processStsMgr.getProcessedNum(), 1);
}

TEST_F(TransferMgrTest, XferredData)
{
    transferMgr->xferredData(100);
    transferMgr->xferredData(200);

    EXPECT_EQ(transferMgr->m_xferrdBytes, 300);
}

TEST_F(TransferMgrTest, GetSwTransferProgress)
{
    transferMgr->xferredData(10000);
    transferMgr->xferredData(20000);

    EXPECT_EQ(transferMgr->getSwTransferProgress(), 1);
}

TEST_F(TransferMgrTest, GetSwProcessProgress)
{
    ARATypes::TransferIdType tid1 = {1};
    ARATypes::TransferIdType tid2 = {2};
    ARATypes::TransferIdType tid3 = {3};
    transferMgr->processStarted(tid1);
    transferMgr->processStarted(tid2);
    transferMgr->processStarted(tid3);
    transferMgr->setProgress(tid1, 50);
    transferMgr->setProgress(tid2, 50);
    transferMgr->setProgress(tid3, 50);

    EXPECT_EQ(transferMgr->getSwProcessProgress(), 50);
}

TEST_F(TransferMgrTest, GetSwProcessProgress_100)
{
    ARATypes::TransferIdType tid1 = {1};
    ARATypes::TransferIdType tid2 = {2};
    ARATypes::TransferIdType tid3 = {3};
    transferMgr->processStarted(tid1);
    transferMgr->processStarted(tid2);
    transferMgr->processStarted(tid3);
    transferMgr->processCompleted(tid1);
    transferMgr->processCompleted(tid2);
    transferMgr->processCompleted(tid3);

    EXPECT_EQ(transferMgr->getSwProcessProgress(), 100);
}

}  // namespace swupdate_ut
}  // namespace bsw
}  // namespace bosch
