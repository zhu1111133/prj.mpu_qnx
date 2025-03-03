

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

/// @file         tests/SWUP_UT/Ucmm/Components/functionmanager_UT.cpp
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

#include <thread>
#include <chrono>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include "typesdefine.hpp"
#include "logger.hpp"
#include "consolechannel.hpp"
#include "logcontextcapturer.hpp"
#include "functionmanager.hpp"
#include "message_fun.hpp"
#include "monkey.hpp"
#include "aratypes.hpp"
#include "message_ucm.hpp"
#include "message_vda.hpp"
#include "message_vpm.hpp"
#include "message_vsm.hpp"
#include "datamgr.hpp"
#include "persistence.hpp"
#include "componentParameterRef.hpp"
#include "requesterprovider.hpp"
#include "ucmmpath.hpp"
#include "fileUtility.hpp"
#include "funccampaign.hpp"
#include "campaignphasevp.hpp"
#include "campaignphaseswp.hpp"
#include "campaignphaseactivate.hpp"
#include "jsonpersistence.hpp"

namespace bosch
{
namespace bsw
{
namespace swupdate_ut
{
using namespace bosch::bsw;
using namespace bosch::bsw::ucmm;
using namespace bosch::bsw::swupdate::log;
using namespace bosch::bsw::swupdate::com;
using namespace bosch::bsw::ucmm::ARATypes;
using namespace bosch::bsw::swupdate::per;

class FunctionManagerTest : public ::testing::Test
{
public:
    virtual void TearDown()
    {
        STUB;

        functionManager->stop();
        functionManager.reset();

        ucmmProvider->stop();
        ucmmProvider.reset();

        ucmRequesterMgr->stop();
        ucmRequesterMgr.reset();

        vdaProvider->stop();
        vdaProvider.reset();

        vsmProvider->stop();
        vsmProvider.reset();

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

        ucmmProvider = std::make_unique<UcmmProviderTester>(*parameterRef, std::make_unique<Event>(EventId::EventUcmmProvider));
        ucmmProvider->start();

        ucmRequesterMgr = std::make_unique<UcmRequesterMgrTester>(*parameterRef, std::make_unique<Event>(EventId::EventUcmRequesterMgr));
        ucmRequesterMgr->start();

        vdaProvider = std::make_unique<VdaProviderTester>(*parameterRef, std::make_unique<Event>(EventId::EventVdaProvider));
        vdaProvider->start();

        vsmProvider = std::make_unique<VsmProviderTester>(*parameterRef, std::make_unique<Event>(EventId::EventVsmProvider));
        vsmProvider->start();

        functionManager = std::make_unique<FunctionManager>(*parameterRef, std::make_unique<Event>(EventId::EventFunctionManager));
        functionManager->start();
    }

    ComponentParameterRef* parameterRef{nullptr};
    Logger::Ptr logger{nullptr};
    DataMgr::Ptr dataMgr{nullptr};
    FunctionManager::Ptr functionManager{nullptr};

    UcmmProviderTester::Ptr ucmmProvider{nullptr};
    UcmRequesterMgrTester::Ptr ucmRequesterMgr{nullptr};
    VdaProviderTester::Ptr vdaProvider{nullptr};
    VsmProviderTester::Ptr vsmProvider{nullptr};
    Persistence::Ptr persistence;
};

TEST_F(FunctionManagerTest, buildFunc)
{
    FunctionBase::Ptr currentFunction{nullptr};
    currentFunction = functionManager->buildFunc(FuncId::kinit);
    ASSERT_EQ(currentFunction->getFuncId(), FuncId::kIdle);

    currentFunction = functionManager->buildFunc(FuncId::kError);
    ASSERT_EQ(currentFunction->getFuncId(), FuncId::kIdle);

    currentFunction = functionManager->buildFunc(FuncId::kIdle);
    ASSERT_EQ(currentFunction->getFuncId(), FuncId::kIdle);

    currentFunction = functionManager->buildFunc(FuncId::kSync);
    ASSERT_EQ(currentFunction->getFuncId(), FuncId::kIdle);

    // test default
    currentFunction = functionManager->buildFunc(static_cast<FuncId>(100));
    ASSERT_EQ(currentFunction->getFuncId(), FuncId::kIdle);

    currentFunction = functionManager->buildFunc(FuncId::kCampaign);
    ASSERT_EQ(currentFunction->getFuncId(), FuncId::kCampaign);

    currentFunction = functionManager->buildFunc(FuncId::kHistory);
    ASSERT_EQ(currentFunction->getFuncId(), FuncId::kHistory);
}

TEST_F(FunctionManagerTest, changeFunc)
{
    functionManager->changeFunc(FuncId::kIdle);
    ASSERT_EQ(functionManager->m_currentFunction->getFuncId(), FuncId::kIdle);

    functionManager->changeFunc(FuncId::kSync);
    ASSERT_EQ(functionManager->m_currentFunction->getFuncId(), FuncId::kIdle);

    functionManager->changeFunc(FuncId::kCampaign);
    ASSERT_EQ(functionManager->m_currentFunction->getFuncId(), FuncId::kCampaign);

    functionManager->changeFunc(FuncId::kHistory);
    ASSERT_EQ(functionManager->m_currentFunction->getFuncId(), FuncId::kHistory);
}

TEST_F(FunctionManagerTest, setCampaignState)
{
    vdaProvider->recvRes = false;
    functionManager->setCampaignState(CampaignStateType::kSyncing, functionManager->getEvent());
    while (!vdaProvider->recvRes) {
        sleep(1);
    }
    ASSERT_EQ(vdaProvider->campaignState, CampaignStateType::kSyncing);

    vdaProvider->recvRes = false;
    functionManager->setCampaignState(CampaignStateType::kVehiclePackageTransferring, functionManager->getEvent());
    while (!vdaProvider->recvRes) {
        sleep(1);
    }
    ASSERT_EQ(vdaProvider->campaignState, CampaignStateType::kVehiclePackageTransferring);
}

TEST_F(FunctionManagerTest, setTransferState)
{
    ucmmProvider->recvRes = false;
    functionManager->setTransferState(TransferStateType::kSyncing, functionManager->getEvent());
    ASSERT_EQ(functionManager->m_cur_transfer_state, TransferStateType::kSyncing);
    while (!ucmmProvider->recvRes) {
        sleep(1);
    }
    ASSERT_EQ(ucmmProvider->transferState, TransferStateType::kSyncing);

    ucmmProvider->recvRes = false;
    functionManager->setTransferState(TransferStateType::kTransferring, functionManager->getEvent());
    ASSERT_EQ(functionManager->m_cur_transfer_state, TransferStateType::kTransferring);
    while (!ucmmProvider->recvRes) {
        sleep(1);
    }
    ASSERT_EQ(ucmmProvider->transferState, TransferStateType::kTransferring);
}

TEST_F(FunctionManagerTest, Recv)
{
    std::unique_ptr<VpmTransferVehiclePackageReq> msgPtr = std::make_unique<VpmTransferVehiclePackageReq>(1024);
    ucmmProvider->getEvent().sendEvent(EventId::EventFunctionManager, std::move(msgPtr));
    while (!ucmmProvider->recvRes) {
        sleep(1);
    }

    TransferIdType transferId{0};
    ASSERT_NE(ucmmProvider->transferId, transferId);

    ASSERT_EQ(functionManager->m_currentFunction->getFuncId(), FuncId::kCampaign);
}

TEST_F(FunctionManagerTest, transferVehiclePackage)
{
    String srcfile{std::string(UNIT_TEST_BASE_DIR) + "/tmp/images/vehiclepkg"};

    std::size_t fileSize = swupdate::utl::fileGetSize(srcfile);
    TransferIdType transferId{0};

    // transfer header
    {
        std::size_t transferSize = fileSize;
        std::unique_ptr<VpmTransferVehiclePackageReq> msgPtr = std::make_unique<VpmTransferVehiclePackageReq>(std::move(transferSize));
        SeqId id = ucmmProvider->getEvent().setMsgId(*msgPtr.get());
        ucmmProvider->getEvent().sendEvent(EventId::EventFunctionManager, std::move(msgPtr));
        while (!ucmmProvider->recvRes) {
            sleep(1);
        }

        ASSERT_NE(ucmmProvider->transferId, transferId);
        transferId = ucmmProvider->transferId;

        ASSERT_EQ(functionManager->m_currentFunction->getFuncId(), FuncId::kCampaign);
        ASSERT_EQ(functionManager->m_cur_transfer_state, TransferStateType::kTransferring);
        FuncCampaign* campaign = dynamic_cast<FuncCampaign*>(functionManager->m_currentFunction.get());
        ASSERT_NE(campaign, nullptr);
        ASSERT_EQ(campaign->m_phase->getPhaseId(), PhaseId::kVp);
        CampaignPhaseVp* phaseVp = dynamic_cast<CampaignPhaseVp*>(campaign->m_phase.get());
        ASSERT_NE(phaseVp, nullptr);
        ASSERT_GT(phaseVp->m_fd, 0);
        ASSERT_EQ(phaseVp->m_expectedBytes, fileSize);
    }

    // transfer data
    {
        int fd = open(srcfile.c_str(), O_RDONLY);
        ASSERT_GT(fd, 0);

        char buf[1024] = {0};
        int index = 1;
        while (true) {
            ucmmProvider->recvRes = false;
            ssize_t n = read(fd, buf, 1024);
            if (n != 1024) {
                InfoL << "n: " << n;
                if (n == 0) {
                    InfoL << "read(1) done";
                    close(fd);
                    break;
                }
            }
            ByteVectorType vec(buf, buf + n);
            TransferIdType tid = transferId;
            UInt32 blockCounter = index;
            auto msgPtr = std::make_unique<VpmTransferDataReq>(std::move(tid), std::move(vec), std::move(blockCounter));
            SeqId id = ucmmProvider->getEvent().setMsgId(*msgPtr.get());
            ucmmProvider->getEvent().sendEvent(EventId::EventFunctionManager, std::move(msgPtr));
            while (!ucmmProvider->recvRes) {
                sleep(1);
            }
            index++;
        }
        FuncCampaign* campaign = dynamic_cast<FuncCampaign*>(functionManager->m_currentFunction.get());
        ASSERT_NE(campaign, nullptr);
        ASSERT_EQ(campaign->m_phase->getPhaseId(), PhaseId::kVp);
        CampaignPhaseVp* phaseVp = dynamic_cast<CampaignPhaseVp*>(campaign->m_phase.get());
        ASSERT_NE(phaseVp, nullptr);
        ASSERT_EQ(phaseVp->m_receivedBytes, fileSize);
    }

    // transfer exit
    {
        ucmmProvider->recvRes = false;
        TransferIdType tid = transferId;
        auto msgPtr = std::make_unique<VpmTransferExitReq>(std::move(tid));
        SeqId id = ucmmProvider->getEvent().setMsgId(*msgPtr.get());
        ucmmProvider->getEvent().sendEvent(EventId::EventFunctionManager, std::move(msgPtr));
        while (!ucmmProvider->recvRes) {
            sleep(1);
        }
        FuncCampaign* campaign = dynamic_cast<FuncCampaign*>(functionManager->m_currentFunction.get());
        ASSERT_NE(campaign, nullptr);
        ASSERT_EQ(campaign->m_phase->getPhaseId(), PhaseId::kSwp);
        CampaignPhaseSwp* phaseSwp = dynamic_cast<CampaignPhaseSwp*>(campaign->m_phase.get());
        ASSERT_NE(phaseSwp, nullptr);
    }
}

TEST_F(FunctionManagerTest, transferSoftwarePackage)
{
    String srcfile{std::string(UNIT_TEST_BASE_DIR) + "/tmp/images/vehiclepkg"};
    String app1{std::string(UNIT_TEST_BASE_DIR) + "/tmp/images/app1"};

    // transfer vehiclepackage
    {
        std::size_t fileSize = swupdate::utl::fileGetSize(srcfile);
        // transfer vehiclepkg header
        std::size_t transferSize = fileSize;
        std::unique_ptr<VpmTransferVehiclePackageReq> msgPtr = std::make_unique<VpmTransferVehiclePackageReq>(std::move(transferSize));
        SeqId id = ucmmProvider->getEvent().setMsgId(*msgPtr.get());
        ucmmProvider->getEvent().sendEvent(EventId::EventFunctionManager, std::move(msgPtr));
        while (!ucmmProvider->recvRes) {
            sleep(1);
        }

        TransferIdType transferId{0};
        ASSERT_NE(ucmmProvider->transferId, transferId);
        transferId = ucmmProvider->transferId;

        // transfer vehiclepkg data
        {
            int fd = open(srcfile.c_str(), O_RDONLY);
            ASSERT_GT(fd, 0);

            char buf[1024] = {0};
            int index = 1;
            while (true) {
                ucmmProvider->recvRes = false;
                ssize_t n = read(fd, buf, 1024);
                if (n != 1024) {
                    InfoL << "n: " << n;
                    if (n == 0) {
                        InfoL << "read(1) done";
                        close(fd);
                        break;
                    }
                }
                ByteVectorType vec(buf, buf + n);
                TransferIdType tid = transferId;
                UInt32 blockCounter = index;
                auto msgPtr = std::make_unique<VpmTransferDataReq>(std::move(tid), std::move(vec), std::move(blockCounter));
                SeqId id = ucmmProvider->getEvent().setMsgId(*msgPtr.get());
                ucmmProvider->getEvent().sendEvent(EventId::EventFunctionManager, std::move(msgPtr));
                while (!ucmmProvider->recvRes) {
                    sleep(1);
                }
                index++;
            }
        }

        // transfer vehiclepkg exit
        {
            ucmmProvider->recvRes = false;
            TransferIdType tid = transferId;
            auto msgPtr = std::make_unique<VpmTransferExitReq>(std::move(tid));
            SeqId id = ucmmProvider->getEvent().setMsgId(*msgPtr.get());
            ucmmProvider->getEvent().sendEvent(EventId::EventFunctionManager, std::move(msgPtr));
            while (!ucmmProvider->recvRes) {
                sleep(1);
            }
        }
    }

    // transfer app1
    {
        std::size_t app1FileSize = swupdate::utl::fileGetSize(app1);
        swupdate::utl::deleteFile(ota_paths::UCMM_WORK_DIRECTORY + "/app1");

        TransferIdType softwarePackageId{{0}};
        // transfer start
        {
            while (ucmmProvider->requestedPackage1.empty()) {
                sleep(1);
            }
            ucmmProvider->recvRes = false;
            String name = ucmmProvider->requestedPackage1;
            auto msgPtr = std::make_unique<VpmTransferStartReq>(std::move(name));
            SeqId id = ucmmProvider->getEvent().setMsgId(*msgPtr.get());
            ucmmProvider->getEvent().sendEvent(EventId::EventFunctionManager, std::move(msgPtr));
            while (!ucmmProvider->recvRes) {
                sleep(1);
            }
            softwarePackageId = ucmmProvider->transferId;
        }

        // transfer data
        {
            int fd = open(app1.c_str(), O_RDONLY);
            ASSERT_GT(fd, 0);

            char buf[1024] = {0};
            int index = 1;
            while (true) {
                ucmmProvider->recvRes = false;
                ssize_t n = read(fd, buf, 1024);
                if (n != 1024) {
                    InfoL << "n: " << n;
                    if (n == 0) {
                        InfoL << "read(1) done";
                        close(fd);
                        break;
                    }
                }
                ByteVectorType vec(buf, buf + n);
                TransferIdType tid = softwarePackageId;
                UInt32 blockCounter = index;
                auto msgPtr = std::make_unique<VpmTransferDataReq>(std::move(tid), std::move(vec), std::move(blockCounter));
                SeqId id = ucmmProvider->getEvent().setMsgId(*msgPtr.get());
                ucmmProvider->getEvent().sendEvent(EventId::EventFunctionManager, std::move(msgPtr));
                while (!ucmmProvider->recvRes) {
                    sleep(1);
                }
                index++;
            }
        }

        // transfer exit
        {
            ucmmProvider->recvRes = false;
            TransferIdType tid = softwarePackageId;
            auto msgPtr = std::make_unique<VpmTransferExitReq>(std::move(tid));
            SeqId id = ucmmProvider->getEvent().setMsgId(*msgPtr.get());
            ucmmProvider->getEvent().sendEvent(EventId::EventFunctionManager, std::move(msgPtr));
            while (!ucmmProvider->recvRes) {
                sleep(1);
            }
        }

        bool result = swupdate::utl::fileExists(ota_paths::UCMM_WORK_DIRECTORY + "/app1");
        ASSERT_TRUE(result);
        std::size_t targetFileSize = swupdate::utl::fileGetSize(ota_paths::UCMM_WORK_DIRECTORY + "/app1");
        ASSERT_EQ(app1FileSize, targetFileSize);
    }
}

TEST_F(FunctionManagerTest, processSoftwarePackage)
{
    String srcfile{std::string(UNIT_TEST_BASE_DIR) + "/tmp/images/vehiclepkg"};
    String app1{std::string(UNIT_TEST_BASE_DIR) + "/tmp/images/app1"};
    String app2{std::string(UNIT_TEST_BASE_DIR) + "/tmp/images/app2"};

    // transfer vehiclepackage
    {
        std::size_t fileSize = swupdate::utl::fileGetSize(srcfile);
        // transfer vehiclepkg header
        std::size_t transferSize = fileSize;
        std::unique_ptr<VpmTransferVehiclePackageReq> msgPtr = std::make_unique<VpmTransferVehiclePackageReq>(std::move(transferSize));
        SeqId id = ucmmProvider->getEvent().setMsgId(*msgPtr.get());
        ucmmProvider->getEvent().sendEvent(EventId::EventFunctionManager, std::move(msgPtr));
        while (!ucmmProvider->recvRes) {
            sleep(1);
        }

        TransferIdType transferId{0};
        ASSERT_NE(ucmmProvider->transferId, transferId);
        transferId = ucmmProvider->transferId;

        // transfer vehiclepkg data
        {
            int fd = open(srcfile.c_str(), O_RDONLY);
            ASSERT_GT(fd, 0);

            char buf[1024] = {0};
            int index = 1;
            while (true) {
                ucmmProvider->recvRes = false;
                ssize_t n = read(fd, buf, 1024);
                if (n != 1024) {
                    InfoL << "n: " << n;
                    if (n == 0) {
                        InfoL << "read(1) done";
                        close(fd);
                        break;
                    }
                }
                ByteVectorType vec(buf, buf + n);
                TransferIdType tid = transferId;
                UInt32 blockCounter = index;
                auto msgPtr = std::make_unique<VpmTransferDataReq>(std::move(tid), std::move(vec), std::move(blockCounter));
                SeqId sid = ucmmProvider->getEvent().setMsgId(*msgPtr.get());
                ucmmProvider->getEvent().sendEvent(EventId::EventFunctionManager, std::move(msgPtr));
                while (!ucmmProvider->recvRes) {
                    sleep(1);
                }
                index++;
            }
        }

        // transfer vehiclepkg exit
        {
            ucmmProvider->recvRes = false;
            TransferIdType tid = transferId;
            auto msgPtr = std::make_unique<VpmTransferExitReq>(std::move(tid));
            SeqId sid = ucmmProvider->getEvent().setMsgId(*msgPtr.get());
            ucmmProvider->getEvent().sendEvent(EventId::EventFunctionManager, std::move(msgPtr));
            while (!ucmmProvider->recvRes) {
                sleep(1);
            }
        }
    }

    // transfer app1
    {
        std::size_t app1FileSize = swupdate::utl::fileGetSize(app1);
        swupdate::utl::deleteFile(ota_paths::UCMM_WORK_DIRECTORY + "/app1");

        TransferIdType softwarePackageId{{0}};
        // transfer start
        {
            while (ucmmProvider->requestedPackage1.empty()) {
                sleep(1);
            }
            ucmmProvider->recvRes = false;
            String name = ucmmProvider->requestedPackage1;
            auto msgPtr = std::make_unique<VpmTransferStartReq>(std::move(name));
            SeqId sid = ucmmProvider->getEvent().setMsgId(*msgPtr.get());
            ucmmProvider->getEvent().sendEvent(EventId::EventFunctionManager, std::move(msgPtr));
            while (!ucmmProvider->recvRes) {
                sleep(1);
            }
            softwarePackageId = ucmmProvider->transferId;
        }

        // transfer data
        {
            int fd = open(app1.c_str(), O_RDONLY);
            ASSERT_GT(fd, 0);

            char buf[1024] = {0};
            int index = 1;
            while (true) {
                ucmmProvider->recvRes = false;
                ssize_t n = read(fd, buf, 1024);
                if (n != 1024) {
                    InfoL << "n: " << n;
                    if (n == 0) {
                        InfoL << "read(1) done";
                        close(fd);
                        break;
                    }
                }
                ByteVectorType vec(buf, buf + n);
                TransferIdType tid = softwarePackageId;
                UInt32 blockCounter = index;
                auto msgPtr = std::make_unique<VpmTransferDataReq>(std::move(tid), std::move(vec), std::move(blockCounter));
                SeqId sid = ucmmProvider->getEvent().setMsgId(*msgPtr.get());
                ucmmProvider->getEvent().sendEvent(EventId::EventFunctionManager, std::move(msgPtr));
                while (!ucmmProvider->recvRes) {
                    sleep(1);
                }
                index++;
            }
        }

        // transfer exit
        {
            ucmmProvider->recvRes = false;
            TransferIdType tid = softwarePackageId;
            auto msgPtr = std::make_unique<VpmTransferExitReq>(std::move(tid));
            SeqId sid = ucmmProvider->getEvent().setMsgId(*msgPtr.get());
            ucmmProvider->getEvent().sendEvent(EventId::EventFunctionManager, std::move(msgPtr));
            while (!ucmmProvider->recvRes) {
                sleep(1);
            }
        }

        bool result = swupdate::utl::fileExists(ota_paths::UCMM_WORK_DIRECTORY + "/app1");
        ASSERT_TRUE(result);
        std::size_t targetFileSize = swupdate::utl::fileGetSize(ota_paths::UCMM_WORK_DIRECTORY + "/app1");
        ASSERT_EQ(app1FileSize, targetFileSize);
    }

    // GetUpgradeResult
    {
        ucmmProvider->recvRes = false;
        auto msgPtr = std::make_unique<VpmGetUpgradeResultReq>();
        SeqId id = ucmmProvider->getEvent().setMsgId(*msgPtr.get());
        ucmmProvider->getEvent().sendEvent(EventId::EventFunctionManager, std::move(msgPtr));
        while (!ucmmProvider->recvRes) {
            sleep(1);
        }
        ASSERT_EQ(ucmmProvider->upgradeResults.size(), 2);
        ASSERT_EQ(ucmmProvider->upgradeResults[0], ARATypes::UpgradeResultType::kTransferring);
        ASSERT_EQ(ucmmProvider->upgradeResults[1], ARATypes::UpgradeResultType::kTransferring);
    }

    // transfer app2
    {
        std::size_t app2FileSize = swupdate::utl::fileGetSize(app2);
        swupdate::utl::deleteFile(ota_paths::UCMM_WORK_DIRECTORY + "/app2");

        TransferIdType softwarePackageId{{0}};
        // transfer start
        {
            while (ucmmProvider->requestedPackage2.empty()) {
                sleep(1);
            }
            ucmmProvider->recvRes = false;
            String name = ucmmProvider->requestedPackage2;
            auto msgPtr = std::make_unique<VpmTransferStartReq>(std::move(name));
            SeqId sid = ucmmProvider->getEvent().setMsgId(*msgPtr.get());
            ucmmProvider->getEvent().sendEvent(EventId::EventFunctionManager, std::move(msgPtr));
            while (!ucmmProvider->recvRes) {
                sleep(1);
            }
            softwarePackageId = ucmmProvider->transferId;
        }

        // transfer data
        {
            int fd = open(app2.c_str(), O_RDONLY);
            ASSERT_GT(fd, 0);

            char buf[1024] = {0};
            int index = 1;
            while (true) {
                ucmmProvider->recvRes = false;
                ssize_t n = read(fd, buf, 1024);
                if (n != 1024) {
                    InfoL << "n: " << n;
                    if (n == 0) {
                        InfoL << "read(1) done";
                        close(fd);
                        break;
                    }
                }
                ByteVectorType vec(buf, buf + n);
                TransferIdType tid = softwarePackageId;
                UInt32 blockCounter = index;
                auto msgPtr = std::make_unique<VpmTransferDataReq>(std::move(tid), std::move(vec), std::move(blockCounter));
                SeqId sid = ucmmProvider->getEvent().setMsgId(*msgPtr.get());
                WarnL << "sid: " << sid;
                ucmmProvider->getEvent().sendEvent(EventId::EventFunctionManager, std::move(msgPtr));
                while (!ucmmProvider->recvRes) {
                    sleep(1);
                }
                index++;
            }
        }

        // transfer exit
        {
            ucmmProvider->recvRes = false;
            TransferIdType tid = softwarePackageId;
            auto msgPtr = std::make_unique<VpmTransferExitReq>(std::move(tid));
            SeqId sid = ucmmProvider->getEvent().setMsgId(*msgPtr.get());
            ucmmProvider->getEvent().sendEvent(EventId::EventFunctionManager, std::move(msgPtr));
            while (!ucmmProvider->recvRes) {
                sleep(1);
            }
        }

        bool result = swupdate::utl::fileExists(ota_paths::UCMM_WORK_DIRECTORY + "/app2");
        ASSERT_TRUE(result);
        std::size_t targetFileSize = swupdate::utl::fileGetSize(ota_paths::UCMM_WORK_DIRECTORY + "/app2");
        ASSERT_EQ(app2FileSize, targetFileSize);
    }

    // GetUpgradeResult
    {
        ucmmProvider->recvRes = false;
        auto msgPtr = std::make_unique<VpmGetUpgradeResultReq>();
        SeqId id = ucmmProvider->getEvent().setMsgId(*msgPtr.get());
        ucmmProvider->getEvent().sendEvent(EventId::EventFunctionManager, std::move(msgPtr));
        while (!ucmmProvider->recvRes) {
            sleep(1);
        }
        ASSERT_EQ(ucmmProvider->upgradeResults.size(), 2);
        ASSERT_EQ(ucmmProvider->upgradeResults[0], ARATypes::UpgradeResultType::kInstalling);
        ASSERT_EQ(ucmmProvider->upgradeResults[1], ARATypes::UpgradeResultType::kInstalling);
    }

    //check progress
    // {
    //     ucmmProvider->recvRes = false;
    //     auto msgPtr = std::make_unique<VdaGetSwProcessProgressReq>();
    //     SeqId sid = functionManager->getEvent().setMsgId(*msgPtr.get());
    //     functionManager->getEvent().sendEvent(EventId::EventFunctionManager, static_cast<std::unique_ptr<Message>>(std::move(msgPtr)));
    //     while (!ucmmProvider->recvRes) {
    //         sleep(1);
    //     }
    // }

    FuncCampaign* campaign = dynamic_cast<FuncCampaign*>(functionManager->m_currentFunction.get());
    ASSERT_NE(campaign, nullptr);
    ASSERT_EQ(campaign->m_phase->getPhaseId(), PhaseId::kActivating);
    CampaignPhaseActivate* phaseAct = dynamic_cast<CampaignPhaseActivate*>(campaign->m_phase.get());
    ASSERT_NE(phaseAct, nullptr);
}

TEST_F(FunctionManagerTest, vpmActivate)
{
    String srcfile{std::string(UNIT_TEST_BASE_DIR) + "/tmp/images/vehiclepkg"};
    String vpkgfile{ota_paths::UCMM_WORK_DIRECTORY + "/vehiclepkg"};

    // prepare vehiclepackage file
    if (swupdate::utl::dirExists(ota_paths::UCMM_WORK_DIRECTORY)) {
        swupdate::utl::deleteAllFiles(ota_paths::UCMM_WORK_DIRECTORY);
    }
    swupdate::utl::createPath(vpkgfile.c_str());
    swupdate::utl::copyFile(srcfile.c_str(), vpkgfile.c_str());

    ASSERT_EQ(functionManager->m_currentFunction->getFuncId(), FuncId::kIdle);
    ASSERT_FALSE(ucmRequesterMgr->activatedApp1);
    ASSERT_FALSE(ucmRequesterMgr->activatedApp2);

    auto msgPtr = std::make_unique<VpmActivateReq>();
    SeqId id = ucmmProvider->getEvent().setMsgId(*msgPtr.get());
    ucmmProvider->getEvent().sendEvent(EventId::EventFunctionManager, std::move(msgPtr));
    while (!ucmmProvider->recvRes) {
        sleep(1);
    }
    ASSERT_TRUE(ucmRequesterMgr->activatedApp1);
    ASSERT_TRUE(ucmRequesterMgr->activatedApp2);

    ASSERT_EQ(functionManager->m_currentFunction->getFuncId(), FuncId::kIdle);
}

TEST_F(FunctionManagerTest, vpmRevert)
{
    String srcfile{std::string(UNIT_TEST_BASE_DIR) + "/tmp/images/vehiclepkg"};
    String vpkgfile{ota_paths::UCMM_WORK_DIRECTORY + "/vehiclepkg"};

    // prepare vehiclepackage file
    if (swupdate::utl::dirExists(ota_paths::UCMM_WORK_DIRECTORY)) {
        swupdate::utl::deleteAllFiles(ota_paths::UCMM_WORK_DIRECTORY);
    }
    swupdate::utl::createPath(vpkgfile.c_str());
    swupdate::utl::copyFile(srcfile.c_str(), vpkgfile.c_str());

    ASSERT_EQ(functionManager->m_currentFunction->getFuncId(), FuncId::kIdle);
    ASSERT_FALSE(ucmRequesterMgr->revertedApp1);
    ASSERT_FALSE(ucmRequesterMgr->revertedApp2);

    auto msgPtr = std::make_unique<VpmRevertReq>();
    SeqId id = ucmmProvider->getEvent().setMsgId(*msgPtr.get());
    ucmmProvider->getEvent().sendEvent(EventId::EventFunctionManager, std::move(msgPtr));
    while (!ucmmProvider->recvRes) {
        sleep(1);
    }

    ASSERT_TRUE(ucmRequesterMgr->revertedApp1);
    ASSERT_TRUE(ucmRequesterMgr->revertedApp2);

    ASSERT_EQ(functionManager->m_currentFunction->getFuncId(), FuncId::kIdle);
}

TEST_F(FunctionManagerTest, vpmRollback)
{
    String srcfile{std::string(UNIT_TEST_BASE_DIR) + "/tmp/images/vehiclepkg"};
    String vpkgfile{ota_paths::UCMM_WORK_DIRECTORY + "/vehiclepkg"};

    // prepare vehiclepackage file
    if (swupdate::utl::dirExists(ota_paths::UCMM_WORK_DIRECTORY)) {
        swupdate::utl::deleteAllFiles(ota_paths::UCMM_WORK_DIRECTORY);
    }
    swupdate::utl::createPath(vpkgfile.c_str());
    swupdate::utl::copyFile(srcfile.c_str(), vpkgfile.c_str());

    functionManager->changeFunc(FuncId::kCampaign);
    ASSERT_EQ(functionManager->m_currentFunction->getFuncId(), FuncId::kCampaign);
    FuncCampaign* campaign = dynamic_cast<FuncCampaign*>(functionManager->m_currentFunction.get());
    ASSERT_NE(campaign, nullptr);
    campaign->m_phase.reset();
    campaign->changePhase(PhaseId::kActivating);
    ASSERT_EQ(campaign->m_phase->getPhaseId(), PhaseId::kActivating);

    ASSERT_FALSE(ucmRequesterMgr->rollbackedApp1);
    ASSERT_FALSE(ucmRequesterMgr->rollbackedApp2);

    auto msgPtr = std::make_unique<VpmRollbackReq>();
    SeqId id = ucmmProvider->getEvent().setMsgId(*msgPtr.get());
    ucmmProvider->getEvent().sendEvent(EventId::EventFunctionManager, std::move(msgPtr));
    while (!ucmmProvider->recvRes) {
        sleep(1);
    }

    ASSERT_TRUE(ucmRequesterMgr->rollbackedApp1);
    ASSERT_TRUE(ucmRequesterMgr->rollbackedApp2);

    ASSERT_EQ(functionManager->m_currentFunction->getFuncId(), FuncId::kIdle);
}

}  // namespace swupdate_ut
}  // namespace bsw
}  // namespace bosch