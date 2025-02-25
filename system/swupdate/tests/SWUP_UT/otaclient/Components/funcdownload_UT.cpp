/// ==============================================================================

/// C O P Y R I G H T
/// ------------------------------------------------------------------------------
/// Copyright (c) 2022 by Robert Bosch GmbH. All rights reserved.
///
/// The reproduction, distribution and utilization of this file as
/// well as the communication of its contents to others without express
/// authorization is prohibited. Offenders will be held liable for the
/// payment of damages. All rights reserved in the event of the grant
/// of a patent, utility model or design.
/// ==============================================================================

/// @file         tests/SWUP_UT/otaclient/campaignphaseactivate_UT.cpp
/// @brief
/// @copyright    Robert Bosch GmbH 2022
/// @author       ULU4sgh
/// @version
/// @remarks

#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wctor-dtor-privacy"
#pragma GCC diagnostic ignored "-Wsign-compare"
#include <cstring>
#include <gtest/gtest.h>
#pragma GCC diagnostic pop
#include <memory>

#define private public

#include "typesdefine.hpp"
#include "logger.hpp"
#include "consolechannel.hpp"
#include "logcontextcapturer.hpp"
#include "functionmanager.hpp"
#include "message_fun.hpp"
#include "monkey.hpp"
#include "message_security.hpp"
#include "message_ucmm.hpp"
#include "commonconst.hpp"
#include "upgradehistory.hpp"
#include "funcdownload.hpp"
#include "campaignphasebase.hpp"
#include "upgradehistory.hpp"
#include "message_diag.hpp"
//#include "ucmmrequester.hpp"
#include "jsonpersistence.hpp"

namespace bosch
{
namespace bsw
{
namespace swupdate_ut
{
using namespace bosch::bsw::otaclient;
using namespace bosch::bsw::swupdate::log;
using namespace bosch::bsw::swupdate::com;
using namespace bosch::bsw::swupdate::per;

class FuncDownload_Test : public ::testing::Test
{
public:
    virtual void TearDown()
    {
        STUB;
    }

    virtual void SetUp()
    {
        STUB;
        ConsoleChannel::Ptr consoleChannel = std::make_unique<ConsoleChannel>(String("ConsoleChannel"), LogLevel::LInfo);
        logger = Logger::get();
        logger->add(consoleChannel);
        logger->setLevel(LogLevel::LTrace);

        persistence = std::make_shared<JsonPersistence>(String("./ota.db"));
        dataMgr = std::make_shared<DataMgr>(logger, persistence);
        parameterRefPtr = new ComponentParameterRef(logger, persistence, dataMgr);
        PkgMgr::Ptr pkgMgr = std::make_shared<PkgMgr>(*parameterRefPtr);

        eventPtr = std::make_shared<EventService>(std::make_unique<Event>(EventId::EventFunctionManager));
        funcDownload = std::make_unique<FuncDownload>(*parameterRefPtr, eventPtr->m_event, pkgMgr);
    }
    Logger::Ptr logger{nullptr};
    DataMgr::Ptr dataMgr{nullptr};
    Persistence::Ptr persistence{nullptr};
    FuncDownload::Ptr funcDownload{nullptr};
    EventService::Ptr eventPtr{nullptr};
    ComponentParameterRef* parameterRefPtr{nullptr};
};

TEST_F(FuncDownload_Test, diagCreateFile)
{
    auto msgPtr = std::make_unique<SecurityLifeCycleRes>(true);
    funcDownload->diagCreateFile(*msgPtr);

    auto MsgPtr1 = std::make_unique<DiagRequestFileReq>();
    funcDownload->diagCreateFile(*MsgPtr1);

    system("touch /tmp/update/bsw/FuncDownload_Test_diagCreateFile");
    MsgPtr1->setFilepath("/tmp/update/bsw/FuncDownload_Test_diagCreateFile");
    funcDownload->diagCreateFile(*MsgPtr1);

    // system("mkdir /tmp/update/bsw/FuncDownload_Test");
    system("rm -rf /tmp/update/bsw/FuncDownload_Test");
    MsgPtr1->setFilepath("/tmp/update/bsw/FuncDownload_Test/diagCreateFile");
    funcDownload->diagCreateFile(*MsgPtr1);

    system("rm /tmp/update/bsw/FuncDownload_Test_diagCreateFile");
    system("rm -rf /tmp/update/bsw/FuncDownload_Test");
}

TEST_F(FuncDownload_Test, diagTransferData)
{
    auto msgPtr = std::make_unique<SecurityLifeCycleRes>(true);
    funcDownload->diagTransferData(*msgPtr);

    auto msgPtr_1 = std::make_unique<DiagTransferDataReq>();
    funcDownload->diagTransferData(*msgPtr_1);
    Vector<UInt8> t_data = {1, 2, 3};
    msgPtr_1->m_data = t_data;
    system("mkdir /tmp/update/bsw/FuncDownload_Test");
    system("touch /tmp/update/bsw/FuncDownload_Test/diagCreateFile");
    funcDownload->m_fs = std::make_unique<std::fstream>("/tmp/update/bsw/FuncDownload_Test/diagCreateFile", std::ios::in | std::ios::out | std::ios::app);
    funcDownload->diagTransferData(*msgPtr_1);
    system("rm -rf /tmp/update/bsw/FuncDownload_Test");
}

TEST_F(FuncDownload_Test, diagTransferExit)
{
    auto msgPtr = std::make_unique<SecurityLifeCycleRes>(true);
    funcDownload->diagTransferExit(*msgPtr);

    auto msgPtr_1 = std::make_unique<DiagTransferExitReq>();
    funcDownload->diagTransferExit(*msgPtr_1);

    system("mkdir /tmp/update/bsw/FuncDownload_Test");
    system("touch /tmp/update/bsw/FuncDownload_Test/diagCreateFile");

    funcDownload->m_fs = std::make_unique<std::fstream>("/tmp/update/bsw/FuncDownload_Test/diagCreateFile", std::ios::in | std::ios::out | std::ios::app);
    funcDownload->diagTransferExit(*msgPtr_1);
    system("rm -rf /tmp/update/bsw/FuncDownload_Test");
}

TEST_F(FuncDownload_Test, proc)
{
    auto msgPtr = std::make_unique<SecurityLifeCycleRes>(true);
    funcDownload->proc(*msgPtr);

    auto MsgPtr1 = std::make_unique<DiagRequestFileReq>();
    funcDownload->proc(*MsgPtr1);
}
}  // namespace swupdate_ut
}  // namespace bsw
}  // namespace bosch