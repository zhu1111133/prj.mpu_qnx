//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2018-2023 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
//
/// @file      tests/VRTE_UT/fsmmanagerosmimpl_UT/fsmmanagerosmimpl_UT.cpp
/// @brief     Unit test for fsmmanagerosm.
/// @copyright Robert Bosch GmbH 2018-2023
/// @author    VRTE StM Team
//
//=============================================================================

#include <sstream>

#include "bosch/vrte/stm/ecucfg/specificprojectconfig.hpp"
#include "bosch/vrte/stm/event.hpp"
#include "bosch/vrte/stm/fgm/functiongroupconfigureproject.hpp"

#include "mocks/bosch/vrte/stm/ecucfg/mock_configmanager.h"
#include "mocks/bosch/vrte/stm/eh/mock_eventhandler.h"
#include "mocks/bosch/vrte/stm/mock_logging.h"
#include "mocks/bosch/vrte/stm/osm/mock_ioperationalstatemanager.h"

#include <gtest/gtest.h>

#include <condition_variable>
#include <memory>
#include <mutex>

#include "bosch/vrte/stm/ecucfg/mock_configmanagerproject.h"
#include "bosch/vrte/stm/mock_ctimeoutthread.h"

#define private public
#define protected public
#define CTimeoutThread MockCTimeOutThread
#include "fsmmanagerosmimpl.hpp"
#undef protected
#undef public
#undef CTimeoutThread

#define LOG_ERROR                                                                                                      \
    ::bosch::vrte::stm::CLogger(::bosch::vrte::stm::CLogger::LogLevel::Error,                                          \
                                ::bosch::vrte::stm::CLogger::Context::STM_LOG_CONTEXT, __FILE__, __LINE__, __func__)   \
        .getStream

#define LOG_WARN                                                                                                       \
    ::bosch::vrte::stm::CLogger(::bosch::vrte::stm::CLogger::LogLevel::Warn,                                           \
                                ::bosch::vrte::stm::CLogger::Context::STM_LOG_CONTEXT, __FILE__, __LINE__, __func__)   \
        .getStream

#define LOG_FATAL LOG_WARN
#define LOG_INFO LOG_WARN
#define LOG_DEBUG LOG_WARN
#define LOG_VERBOSE LOG_WARN

#include "extras/plugins/osm/fsmmanagerosm/fsmmanagerosmimpl.cpp"

bool startTimeoutThreadReturn = true;

using ::testing::_;
using ::testing::DoAll;
using ::testing::Invoke;
using ::testing::Return;
using ::testing::SetArgReferee;

namespace bosch
{
namespace vrte
{
namespace stm
{
namespace osm
{
namespace testing
{

class CFsmManagerOsmImpl_Test : public ::testing::Test
{
protected:
    void SetUp()
    {
        EXPECT_CALL(m_ecucfg, getDuration(ecucfg::PREPARESHUTDOWN_TO_SHUTDOWN_TIMEOUT_DURATION_PARAMETER_NAME, _))
            .WillOnce(Return(ecucfg::PREPARESHUTDOWN_TO_SHUTDOWN_TIMEOUT_DURATION_DEFAULT_VALUE));
        EXPECT_CALL(m_ecucfg, getDuration(ecucfg::SHUTDOWN_PREVENTION_TIMEOUT_PARAMETER_NAME, _))
            .WillOnce(Return(ecucfg::SHUTDOWN_PREVENTION_TIMEOUT_DEFAULT_VALUE));
        EXPECT_CALL(m_ecucfg, getDuration(ecucfg::AFTERRUN_TIMER_PARAMETER_NAME, _))
            .WillOnce(Return(ecucfg::AFTERRUN_TIMEOUT_DEFAULT_VALUE));

        m_fsm = std::make_shared<CFsmManagerOsmImpl>(m_eh, m_osm, m_ecucfg);
    }

    void gotoRUN()
    {
        EXPECT_STREQ("INIT", m_fsm->getCurrentState().c_str());
        EXPECT_CALL(m_eh, acceptEvent(EV_OSM_RUN_ENTERED, _));
        EXPECT_CALL(m_eh, acceptEvent(EV_OSM_RUN_REACHED, _));
        m_fsm->acceptEvent(EV_FGM_INITIAL_MACHINESTATE_TRANSITION_SUCCESS, std::string());
        EXPECT_STREQ("RUN", m_fsm->getCurrentState().c_str());
    }

    void gotoUPDATE()
    {
        gotoRUN();
        EXPECT_CALL(m_eh, acceptEvent(EV_OSM_UPDATE_ENTERED, _));
        EXPECT_CALL(m_eh, acceptEvent(EV_OSM_FSM_UCM_DOMAIN_INFO_SW_UPDATE, _));
        EXPECT_CALL(m_eh, acceptEvent(EV_OSM_START_UPDATE_OK, _));
        EXPECT_CALL(m_eh, acceptEvent(EV_OSM_UPDATE_REACHED, _));
        m_fsm->acceptEvent(EV_EH_START_UPDATE, std::string());
        EXPECT_STREQ("UPDATE", m_fsm->getCurrentState().c_str());
    }

    void gotoPREPARE_SHUTDOWN()
    {
        EXPECT_CALL(m_eh, acceptEvent(EV_OSM_PREPARE_SHUTDOWN_ENTERED, _));
        m_fsm->acceptEvent(EV_EH_SET_FG_STATE, CreateFGRequestData({"MachineFG"}, "Shutdown"));
        EXPECT_STREQ("PREPARE_SHUTDOWN", m_fsm->getCurrentState().c_str());
    }

    void gotoCALIBRATE()
    {
        gotoRUN();
        EXPECT_CALL(m_eh, acceptEvent(EV_OSM_STATE_CALIBRATE_ENTERED, _));
        EXPECT_CALL(m_eh, acceptEvent(EV_OSM_STATE_CALIBRATE_REACHED, _));
        EXPECT_CALL(m_eh, acceptEvent(EV_EH_SET_FG_STATE, CreateFGRequestData({"DefaultFG"}, "Calibrate")));
        m_fsm->acceptEvent(EV_EH_OSM_REQUEST_STATE_CALIBRATE, std::string());
        EXPECT_STREQ("CALIBRATE", m_fsm->getCurrentState().c_str());
    }

    void gotoDIAGNOSTIC()
    {
        gotoRUN();
        EXPECT_CALL(m_eh, acceptEvent(EV_OSM_STATE_DIAGNOSTIC_ENTERED, _));
        EXPECT_CALL(m_eh, acceptEvent(EV_OSM_STATE_DIAGNOSTIC_REACHED, _));
        m_fsm->acceptEvent(EV_EH_OSM_REQUEST_STATE_DIAGNOSTIC, std::string());
        EXPECT_STREQ("DIAGNOSTIC", m_fsm->getCurrentState().c_str());
    }

    void gotoDIAGNOSTICRESET()
    {
        gotoRUN();
        EXPECT_CALL(m_eh, acceptEvent(EV_OSM_STATE_DIAGNOSTICRESET_ENTERED, _));
        EXPECT_CALL(m_eh, acceptEvent(EV_OSM_STATE_DIAGNOSTICRESET_REACHED, _));
        EXPECT_CALL(m_eh, acceptEvent(EV_OSM_REQUEST_RESET_OK, _));
        m_fsm->acceptEvent(EV_EH_OSM_REQUEST_STATE_DIAGNOSTICRESET, std::string());
        EXPECT_STREQ("DIAGNOSTICRESET", m_fsm->getCurrentState().c_str());
    }

    CMockIOperationalStateManager       m_osm;
    eh::testing::CMockEventHandler      m_eh;
    ecucfg::testing::CMockConfigManager m_ecucfg;
    std::shared_ptr<CFsmManagerOsmImpl> m_fsm;
};

TEST_F(CFsmManagerOsmImpl_Test, getCurrentState_init_returnsInit)
{
    EXPECT_STREQ("INIT", m_fsm->getCurrentState().c_str());
}

TEST_F(CFsmManagerOsmImpl_Test, acceptEventSetFgInvalid_init_unparsableError)
{
    bosch::vrte::stm::testing::CCaptureTraces traces;
    m_fsm->acceptEvent(EV_EH_SET_FG_STATE, std::string());
    EXPECT_TRUE(traces.contains(CLogger::LogLevel::Error, "Could not parse"));
}

TEST_F(CFsmManagerOsmImpl_Test, acceptEventUnhandleEvent_init_nothing)
{
    m_fsm->acceptEvent(EV_INVALID, std::string());
}

TEST_F(CFsmManagerOsmImpl_Test, acceptEventMachineFgInvalidState_init_warningTrace)
{
    bosch::vrte::stm::testing::CCaptureTraces traces;
    m_fsm->acceptEvent(EV_EH_SET_FG_STATE, CreateFGRequestData({"MachineFG"}, "Invalid"));
    EXPECT_TRUE(traces.contains(CLogger::LogLevel::Warn, "not supported"));
}

TEST_F(CFsmManagerOsmImpl_Test, acceptEventOtherFG_init_nothing)
{
    m_fsm->acceptEvent(EV_EH_SET_FG_STATE, CreateFGRequestData({"OtherFG"}, "Off"));
}

TEST_F(CFsmManagerOsmImpl_Test, acceptEventMachineFgShutdown_rapidShutdown_prepareShutdownTimeoutEvent)
{
    m_fsm->m_prepareShutdownTimeout = std::chrono::milliseconds(10);

    EXPECT_CALL(m_eh, acceptEvent(EV_OSM_PREPARE_SHUTDOWN_ENTERED, _));
    EXPECT_CALL(m_eh, acceptEvent(EV_EH_SET_FG_STATE, CreateFGRequestData({"DefaultFG"}, "Off")));
    EXPECT_CALL(m_eh, acceptEvent(EV_EH_SET_FG_STATE, CreateFGRequestData({"PlatformFG"}, "Off")));
    EXPECT_CALL(m_eh, acceptEvent(EV_EH_SET_FG_STATE, CreateFGRequestData({"MachineFG"}, "Shutdown_Entered")));
    EXPECT_CALL(m_eh, acceptEvent(EV_OSM_POINT_OF_NO_RETURN_REACHED, _));
    EXPECT_CALL(m_eh, acceptEvent(EV_OSM_SHUTDOWN_ENTERED, _));
    std::mutex              mutex;
    std::condition_variable condition;
    bool                    timeout{false};
    EXPECT_CALL(m_eh, acceptEvent(EV_OSM_PREPARE_SHUTDOWN_REACHED, _)).WillOnce(Invoke([&]() {
        // Wake up test thread
        std::unique_lock<std::mutex> lock(mutex);
        timeout = true;
        lock.unlock();
        condition.notify_all();
    }));

    std::unique_lock<std::mutex> lock(mutex);
    m_fsm->acceptEvent(EV_EH_SET_FG_STATE, CreateFGRequestData({"MachineFG"}, "Shutdown"));
    EXPECT_TRUE(condition.wait_for(lock, std::chrono::seconds(5), [&] { return timeout; }));

    // The thread which sets the current state string is not this thread. so sometimes, the following
    // check will fail, because the string still contains "PREPARE_SHUTDOWN".
    // EXPECT_STREQ("SHUTDOWN", m_fsm->getCurrentState().c_str());
}

TEST_F(CFsmManagerOsmImpl_Test, acceptEventMachineFgShutdown_noRapidShutdown_delayThreadStarted)
{
    // @todo: As soon as CTimeoutThread mock is available, check that start() was called.
    m_fsm->m_rapidShutdown = false;
    EXPECT_CALL(m_eh, acceptEvent(EV_OSM_PREPARE_SHUTDOWN_ENTERED, _)).Times(0);
    m_fsm->acceptEvent(EV_EH_SET_FG_STATE, CreateFGRequestData({"MachineFG"}, "Shutdown"));
}

TEST_F(CFsmManagerOsmImpl_Test, acceptEventMachineFgRestart_rapidShutdown_prepareShutdownTimeoutEvent)
{
    m_fsm->m_prepareShutdownTimeout = std::chrono::milliseconds(10);

    EXPECT_CALL(m_eh, acceptEvent(EV_OSM_PREPARE_SHUTDOWN_ENTERED, _));
    EXPECT_CALL(m_eh, acceptEvent(EV_EH_SET_FG_STATE, CreateFGRequestData({"DefaultFG"}, "Off")));
    EXPECT_CALL(m_eh, acceptEvent(EV_EH_SET_FG_STATE, CreateFGRequestData({"PlatformFG"}, "Off")));
    EXPECT_CALL(m_eh, acceptEvent(EV_EH_SET_FG_STATE, CreateFGRequestData({"MachineFG"}, "Shutdown_Entered")));
    EXPECT_CALL(m_eh, acceptEvent(EV_OSM_POINT_OF_NO_RETURN_REACHED, _));
    EXPECT_CALL(m_eh, acceptEvent(EV_OSM_SHUTDOWN_ENTERED, _));
    std::mutex              mutex;
    std::condition_variable condition;
    bool                    timeout{false};
    EXPECT_CALL(m_eh, acceptEvent(EV_OSM_PREPARE_SHUTDOWN_REACHED, _)).WillOnce(Invoke([&]() {
        // Wake up test thread
        std::unique_lock<std::mutex> lock(mutex);
        timeout = true;
        lock.unlock();
        condition.notify_all();
    }));

    std::unique_lock<std::mutex> lock(mutex);
    m_fsm->acceptEvent(EV_EH_SET_FG_STATE, CreateFGRequestData({"MachineFG"}, "Restart"));
    EXPECT_TRUE(condition.wait_for(lock, std::chrono::seconds(5), [&] { return timeout; }));

    // The thread which sets the current state string is not this thread. so sometimes, the following
    // check will fail, because the string still contains "PREPARE_SHUTDOWN".
    // EXPECT_STREQ("SHUTDOWN", m_fsm->getCurrentState().c_str());
}

TEST_F(CFsmManagerOsmImpl_Test, acceptEventMachineFgRestart_noRapidShutdown_delayThreadStarted)
{
    // @todo: As soon as CTimeoutThread mock is available, check that start() was called.
    m_fsm->m_rapidShutdown = false;
    EXPECT_CALL(m_eh, acceptEvent(EV_OSM_PREPARE_SHUTDOWN_ENTERED, _)).Times(0);
    m_fsm->acceptEvent(EV_EH_SET_FG_STATE, CreateFGRequestData({"MachineFG"}, "Restart"));
}

TEST_F(CFsmManagerOsmImpl_Test, acceptEventEcuersRequest_init_toggleMember)
{
    EXPECT_TRUE(m_fsm->m_rapidShutdown);
    EXPECT_CALL(m_eh, acceptEvent(EV_OSM_ECUERS_ACCEPTED, std::string("0")));
    m_fsm->acceptEvent(EV_EH_ECUERS_REQUEST, std::string("0"));
    EXPECT_FALSE(m_fsm->m_rapidShutdown);
    EXPECT_CALL(m_eh, acceptEvent(EV_OSM_ECUERS_ACCEPTED, std::string("1")));
    m_fsm->acceptEvent(EV_EH_ECUERS_REQUEST, std::string("1"));
    EXPECT_TRUE(m_fsm->m_rapidShutdown);
}

TEST_F(CFsmManagerOsmImpl_Test, acceptEventEcuersRequestInvalidData_init_errorEvent)
{
    EXPECT_CALL(m_eh, acceptEvent(EV_OSM_ECUERS_REJECTED, std::string("ResetTypeNotSupported")));
    m_fsm->acceptEvent(EV_EH_ECUERS_REQUEST, std::string("invalid"));
}

TEST_F(CFsmManagerOsmImpl_Test, acceptEventSetFgSuccessUnknownFG_init_noAction)
{
    m_fsm->acceptEvent(EV_FGM_SET_FG_STATE_SUCCESS, CreateFGRequestData({"UnknownFG"}, "Off"));
}

TEST_F(CFsmManagerOsmImpl_Test, acceptEventSetFgSuccessMachineFGShutdown_noInShutdown_setMachineFGShutdownReached)
{
    EXPECT_STRNE("SHUTDOWN", m_fsm->getCurrentState().c_str());
    m_fsm->acceptEvent(EV_FGM_SET_FG_STATE_SUCCESS, CreateFGRequestData({"MachineFG"}, "Shutdown"));
}

TEST_F(CFsmManagerOsmImpl_Test, acceptEventSetFgSuccessMachineFGShutdown_inShutdown_setMachineFGShutdownReached)
{
    // go into shutdown
    EXPECT_CALL(m_eh, acceptEvent(EV_OSM_PREPARE_SHUTDOWN_ENTERED, _));
    m_fsm->acceptEvent(EV_EH_SET_FG_STATE, CreateFGRequestData({"MachineFG"}, "Shutdown"));
    EXPECT_CALL(m_eh, acceptEvent(EV_OSM_PREPARE_SHUTDOWN_REACHED, _));
    EXPECT_CALL(m_eh, acceptEvent(EV_EH_SET_FG_STATE, CreateFGRequestData({"DefaultFG"}, "Off")));
    EXPECT_CALL(m_eh, acceptEvent(EV_EH_SET_FG_STATE, CreateFGRequestData({"PlatformFG"}, "Off")));
    EXPECT_CALL(m_eh, acceptEvent(EV_EH_SET_FG_STATE, CreateFGRequestData({"MachineFG"}, "Shutdown_Entered")));
    EXPECT_CALL(m_eh, acceptEvent(EV_OSM_POINT_OF_NO_RETURN_REACHED, _));
    EXPECT_CALL(m_eh, acceptEvent(EV_OSM_SHUTDOWN_ENTERED, _));
    m_fsm->acceptEvent(EV_CM_ALL_COMP_OSM_PREPARE_SHUTDOWN, std::string());
    EXPECT_STREQ("SHUTDOWN", m_fsm->getCurrentState().c_str());

    EXPECT_CALL(m_eh, acceptEvent(EV_EH_SET_FG_STATE, CreateFGRequestData({"MachineFG"}, "Shutdown_Reached")));
    EXPECT_CALL(m_eh, acceptEvent(EV_OSM_SHUTDOWN_REACHED, _));
    EXPECT_CALL(m_eh, acceptEvent(EV_OSM_SHUTDOWN_REACHED_TRUE, _));
    m_fsm->acceptEvent(EV_FGM_SET_FG_STATE_SUCCESS, CreateFGRequestData({"MachineFG"}, "Shutdown"));
}

TEST_F(CFsmManagerOsmImpl_Test, acceptEventActivityToggling_init_eventUpdatesActivityFlag)
{
    EXPECT_FALSE(m_fsm->m_diagActivity);
    m_fsm->acceptEvent(EV_EH_DIAG_ACTIVITY_ACTIVE, std::string());
    EXPECT_TRUE(m_fsm->m_diagActivity);
    m_fsm->acceptEvent(EV_EH_DIAG_ACTIVITY_INACTIVE, std::string());
    EXPECT_FALSE(m_fsm->m_diagActivity);
}

TEST_F(CFsmManagerOsmImpl_Test, acceptEventUcmActivityTimeout_inUPDATE_inRUN)
{
    gotoUPDATE();
    EXPECT_TRUE(m_fsm->m_ucmActivity);

    EXPECT_CALL(m_eh, acceptEvent(EV_OSM_UPDATE_EXIT, _));
    EXPECT_CALL(m_eh, acceptEvent(EV_OSM_RUN_ENTERED, _));
    EXPECT_CALL(m_eh, acceptEvent(EV_OSM_RUN_REACHED, _));
    m_fsm->acceptEvent(EV_OSM_FSM_UCM_ACTIVITY_TIMEOUT, std::string());
    EXPECT_FALSE(m_fsm->m_ucmActivity);

    EXPECT_STREQ("RUN", m_fsm->getCurrentState().c_str());
}

TEST_F(CFsmManagerOsmImpl_Test, acceptEventAllCompOsmPrepareShutdown_inPREPARE_SHUTDOWN_inSHUTDOWN)
{
    gotoPREPARE_SHUTDOWN();

    EXPECT_CALL(m_eh, acceptEvent(EV_OSM_PREPARE_SHUTDOWN_REACHED, _));
    EXPECT_CALL(m_eh, acceptEvent(EV_EH_SET_FG_STATE, CreateFGRequestData({"DefaultFG"}, "Off")));
    EXPECT_CALL(m_eh, acceptEvent(EV_EH_SET_FG_STATE, CreateFGRequestData({"PlatformFG"}, "Off")));
    EXPECT_CALL(m_eh, acceptEvent(EV_OSM_POINT_OF_NO_RETURN_REACHED, _));
    EXPECT_CALL(m_eh, acceptEvent(EV_EH_SET_FG_STATE, CreateFGRequestData({"MachineFG"}, "Shutdown_Entered")));
    EXPECT_CALL(m_eh, acceptEvent(EV_OSM_SHUTDOWN_ENTERED, _));

    m_fsm->acceptEvent(EV_CM_ALL_COMP_OSM_PREPARE_SHUTDOWN, std::string());
    EXPECT_STREQ("SHUTDOWN", m_fsm->getCurrentState().c_str());
}

TEST_F(CFsmManagerOsmImpl_Test, acceptEventPrepareShutdownTimeout_inPREPARE_SHUTDOWN_inSHUTDOWN)
{
    gotoPREPARE_SHUTDOWN();

    EXPECT_CALL(m_eh, acceptEvent(EV_OSM_PREPARE_SHUTDOWN_REACHED, _));
    EXPECT_CALL(m_eh, acceptEvent(EV_EH_SET_FG_STATE, CreateFGRequestData({"DefaultFG"}, "Off")));
    EXPECT_CALL(m_eh, acceptEvent(EV_EH_SET_FG_STATE, CreateFGRequestData({"PlatformFG"}, "Off")));
    EXPECT_CALL(m_eh, acceptEvent(EV_OSM_POINT_OF_NO_RETURN_REACHED, _));
    EXPECT_CALL(m_eh, acceptEvent(EV_EH_SET_FG_STATE, CreateFGRequestData({"MachineFG"}, "Shutdown_Entered")));
    EXPECT_CALL(m_eh, acceptEvent(EV_OSM_SHUTDOWN_ENTERED, _));

    m_fsm->acceptEvent(EV_OSM_FSM_PREPARE_SHUTDOWN_TIMEOUT, std::string());
    EXPECT_STREQ("SHUTDOWN", m_fsm->getCurrentState().c_str());
}

TEST_F(CFsmManagerOsmImpl_Test, acceptEventRequestStateDiagnostic_inRUN_inDIAGNOSTIC)
{
    gotoRUN();

    EXPECT_CALL(m_eh, acceptEvent(EV_OSM_STATE_DIAGNOSTIC_ENTERED, _));
    EXPECT_CALL(m_eh, acceptEvent(EV_OSM_STATE_DIAGNOSTIC_REACHED, _));
    m_fsm->acceptEvent(EV_EH_OSM_REQUEST_STATE_DIAGNOSTIC, std::string());

    EXPECT_STREQ("DIAGNOSTIC", m_fsm->getCurrentState().c_str());
}

TEST_F(CFsmManagerOsmImpl_Test, acceptEventRequestStateCalibrate_inRUN_inCALIBRATE)
{
    gotoRUN();

    EXPECT_CALL(m_eh, acceptEvent(EV_OSM_STATE_CALIBRATE_ENTERED, _));
    EXPECT_CALL(m_eh, acceptEvent(EV_OSM_STATE_CALIBRATE_REACHED, _));
    EXPECT_CALL(m_eh, acceptEvent(EV_EH_SET_FG_STATE, CreateFGRequestData({"DefaultFG"}, "Calibrate")));
    m_fsm->acceptEvent(EV_EH_OSM_REQUEST_STATE_CALIBRATE, std::string());

    EXPECT_STREQ("CALIBRATE", m_fsm->getCurrentState().c_str());
}

TEST_F(CFsmManagerOsmImpl_Test, acceptEventRequestStateRun_inCALIBRATE_inRUN)
{
    gotoCALIBRATE();

    EXPECT_CALL(m_eh, acceptEvent(EV_OSM_RUN_REACHED, _));
    EXPECT_CALL(m_eh, acceptEvent(EV_EH_SET_FG_STATE, CreateFGRequestData({"DefaultFG"}, "On")));
    m_fsm->acceptEvent(EV_EH_OSM_REQUEST_STATE_RUN, std::string());

    EXPECT_STREQ("RUN", m_fsm->getCurrentState().c_str());
}

TEST_F(CFsmManagerOsmImpl_Test, acceptEventRequestStateRun_inDIAGNOSTIC_inRUN)
{
    gotoDIAGNOSTIC();

    EXPECT_CALL(m_eh, acceptEvent(EV_OSM_RUN_REACHED, _));
    m_fsm->acceptEvent(EV_EH_OSM_REQUEST_STATE_RUN, std::string());

    EXPECT_STREQ("RUN", m_fsm->getCurrentState().c_str());
}

TEST_F(CFsmManagerOsmImpl_Test, acceptEventStartUpdate_inINIT_ErrorEventSent)
{
    EXPECT_CALL(m_eh, acceptEvent(EV_OSM_START_UPDATE_REQ_NOK, _));
    m_fsm->acceptEvent(EV_EH_START_UPDATE, std::string());
    EXPECT_STREQ("INIT", m_fsm->getCurrentState().c_str());
    EXPECT_FALSE(m_fsm->m_ucmActivity);
}

TEST_F(CFsmManagerOsmImpl_Test, acceptEventStartUpdate_inRUN_inUPDATE)
{
    gotoRUN();

    EXPECT_FALSE(m_fsm->m_ucmActivity);

    EXPECT_CALL(m_eh, acceptEvent(EV_OSM_UPDATE_ENTERED, _));
    EXPECT_CALL(m_eh, acceptEvent(EV_OSM_FSM_UCM_DOMAIN_INFO_SW_UPDATE, _));
    EXPECT_CALL(m_eh, acceptEvent(EV_OSM_START_UPDATE_OK, _));
    EXPECT_CALL(m_eh, acceptEvent(EV_OSM_UPDATE_REACHED, _));
    m_fsm->acceptEvent(EV_EH_START_UPDATE, std::string());

    EXPECT_STREQ("UPDATE", m_fsm->getCurrentState().c_str());
    EXPECT_TRUE(m_fsm->m_ucmActivity);
}

TEST_F(CFsmManagerOsmImpl_Test, acceptEventStartUpdate_inUPDATE_ErrorEventSent)
{
    gotoUPDATE();

    EXPECT_CALL(m_eh, acceptEvent(EV_OSM_START_UPDATE_REQ_NOK, _));
    m_fsm->acceptEvent(EV_EH_START_UPDATE, std::string());
}

TEST_F(CFsmManagerOsmImpl_Test, acceptEventStopUpdate_inUPDATE_inRUN)
{
    gotoUPDATE();

    EXPECT_CALL(m_eh, acceptEvent(EV_OSM_UPDATE_EXIT, _));
    EXPECT_CALL(m_eh, acceptEvent(EV_OSM_RUN_ENTERED, _));
    EXPECT_CALL(m_eh, acceptEvent(EV_OSM_RUN_REACHED, _));
    m_fsm->acceptEvent(EV_EH_STOP_UPDATE, std::string());

    EXPECT_FALSE(m_fsm->m_ucmActivity);
}

TEST_F(CFsmManagerOsmImpl_Test, acceptEventResetMachineSetFgState_inUPDATE_inRUN)
{
    EXPECT_CALL(m_eh, acceptEvent(EV_OSM_PREPARE_SHUTDOWN_ENTERED, _));
    m_fsm->acceptEvent(EV_EH_RESET_MACHINE_SET_FG_STATE, std::string());
    EXPECT_STREQ("PREPARE_SHUTDOWN", m_fsm->getCurrentState().c_str());
}

TEST_F(CFsmManagerOsmImpl_Test, acceptEventOsmRequestStateDiagnosticReset_inINIT_ErrorEvent)
{
    EXPECT_CALL(m_eh, acceptEvent(EV_OSM_REQUEST_RESET_NOK, _));
    m_fsm->acceptEvent(EV_EH_OSM_REQUEST_STATE_DIAGNOSTICRESET, std::string());
}

TEST_F(CFsmManagerOsmImpl_Test, acceptEventOsmRequestStateDiagnosticReset_inRUN_inDIAGNOSTICRESET)
{
    gotoRUN();

    EXPECT_CALL(m_eh, acceptEvent(EV_OSM_STATE_DIAGNOSTICRESET_ENTERED, _));
    EXPECT_CALL(m_eh, acceptEvent(EV_OSM_STATE_DIAGNOSTICRESET_REACHED, _));
    EXPECT_CALL(m_eh, acceptEvent(EV_OSM_REQUEST_RESET_OK, _));
    m_fsm->acceptEvent(EV_EH_OSM_REQUEST_STATE_DIAGNOSTICRESET, std::string());
    EXPECT_STREQ("DIAGNOSTICRESET", m_fsm->getCurrentState().c_str());
}

TEST_F(CFsmManagerOsmImpl_Test, acceptEventOsmRequestStateDiagnosticReset_inUPDATE_ErrorEvent)
{
    gotoUPDATE();

    EXPECT_CALL(m_eh, acceptEvent(EV_OSM_REQUEST_RESET_NOK, _));
    m_fsm->acceptEvent(EV_EH_OSM_REQUEST_STATE_DIAGNOSTICRESET, std::string());
}

TEST_F(CFsmManagerOsmImpl_Test, acceptEventOsmRequestStateDiagnosticReset_inDIAGNOSTICRESET_SuccessEvent)
{
    gotoDIAGNOSTICRESET();

    EXPECT_CALL(m_eh, acceptEvent(EV_OSM_REQUEST_RESET_OK, _));
    m_fsm->acceptEvent(EV_EH_OSM_REQUEST_STATE_DIAGNOSTICRESET, std::string());
}

TEST_F(CFsmManagerOsmImpl_Test, acceptEventEcurrExecResetDone_inDIAGNOSTICRESET_inRUN)
{
    gotoDIAGNOSTICRESET();

    EXPECT_CALL(m_eh, acceptEvent(EV_OSM_RUN_ENTERED, _));
    EXPECT_CALL(m_eh, acceptEvent(EV_OSM_RUN_REACHED, _));
    m_fsm->acceptEvent(EV_EH_ECURR_EXEC_RESET_DONE, std::string());
    EXPECT_STREQ("RUN", m_fsm->getCurrentState().c_str());
}

TEST_F(CFsmManagerOsmImpl_Test, acceptEventInitialMachinestateTransitionSuccess_inINIT_inRUN)
{
    EXPECT_CALL(m_eh, acceptEvent(EV_OSM_RUN_ENTERED, _));
    EXPECT_CALL(m_eh, acceptEvent(EV_OSM_RUN_REACHED, _));
    m_fsm->acceptEvent(EV_FGM_INITIAL_MACHINESTATE_TRANSITION_SUCCESS, std::string());
    EXPECT_STREQ("RUN", m_fsm->getCurrentState().c_str());
}

TEST_F(CFsmManagerOsmImpl_Test, preventShutdownTimeout_inUPDATE_inRUN)
{
    gotoRUN();

    m_fsm->m_preventShutdownTimeout = std::chrono::milliseconds(10);

    std::condition_variable condition;
    std::mutex              mutex;
    bool                    backToRun = false;

    EXPECT_CALL(m_eh, acceptEvent(EV_OSM_UPDATE_EXIT, _));
    EXPECT_CALL(m_eh, acceptEvent(EV_OSM_FSM_PREVENTSHUTDOWN_DISABLE, _));
    EXPECT_CALL(m_eh, acceptEvent(EV_OSM_RUN_ENTERED, _));

    // The prevent shutdown timeout will move us back to RUN state.
    EXPECT_CALL(m_eh, acceptEvent(EV_OSM_RUN_REACHED, _)).WillOnce(Invoke([&]() {
        std::unique_lock<std::mutex> lock(mutex);
        backToRun = true;
        lock.unlock();
        condition.notify_all();
    }));

    std::unique_lock<std::mutex> lock(mutex);
    EXPECT_CALL(m_eh, acceptEvent(EV_OSM_UPDATE_ENTERED, _));
    EXPECT_CALL(m_eh, acceptEvent(EV_OSM_FSM_UCM_DOMAIN_INFO_SW_UPDATE, _));
    EXPECT_CALL(m_eh, acceptEvent(EV_OSM_START_UPDATE_OK, _));
    EXPECT_CALL(m_eh, acceptEvent(EV_OSM_UPDATE_REACHED, _));
    m_fsm->acceptEvent(EV_EH_START_UPDATE, std::string());
    EXPECT_TRUE(condition.wait_for(lock, std::chrono::seconds(5), [&]() { return backToRun; }));
}

TEST_F(CFsmManagerOsmImpl_Test, delayShutdownTimeout_inUPDATE_inRUN)
{
    gotoRUN();

    m_fsm->m_rapidShutdown   = false;
    m_fsm->m_afterRunTimeout = std::chrono::milliseconds(10);

    std::mutex              mutex;
    std::condition_variable condition;
    bool                    prepareShutdownEntered{false};
    EXPECT_CALL(m_eh, acceptEvent(EV_OSM_PREPARE_SHUTDOWN_ENTERED, _)).WillOnce(Invoke([&]() {
        // Wake up test thread
        std::unique_lock<std::mutex> lock(mutex);
        prepareShutdownEntered = true;
        lock.unlock();
        condition.notify_all();
    }));

    std::unique_lock<std::mutex> lock(mutex);
    m_fsm->acceptEvent(EV_EH_SET_FG_STATE, CreateFGRequestData({"MachineFG"}, "Shutdown"));
    EXPECT_TRUE(condition.wait_for(lock, std::chrono::seconds(5), [&] { return prepareShutdownEntered; }));
}

TEST_F(CFsmManagerOsmImpl_Test, FailedInStartingPrepareShutdownTimeoutThread)
{
    startTimeoutThreadReturn = false;
    bosch::vrte::stm::testing::CCaptureTraces traces;

    EXPECT_CALL(m_eh, acceptEvent(EV_OSM_PREPARE_SHUTDOWN_ENTERED, _));
    m_fsm->acceptEvent(EV_EH_SET_FG_STATE, CreateFGRequestData({"MachineFG"}, "Shutdown"));
    EXPECT_TRUE(traces.contains(CLogger::LogLevel::Error, "Failed to start shutdown prepare timeout thread."));

    startTimeoutThreadReturn = true;
}

TEST_F(CFsmManagerOsmImpl_Test, FailedInStartingdelayShutdownTimeoutThread)
{
    startTimeoutThreadReturn = false;
    bosch::vrte::stm::testing::CCaptureTraces traces;

    m_fsm->m_rapidShutdown   = false;
    m_fsm->m_afterRunTimeout = std::chrono::milliseconds(10);

    m_fsm->acceptEvent(EV_EH_SET_FG_STATE, CreateFGRequestData({"MachineFG"}, "Shutdown"));
    EXPECT_TRUE(traces.contains(CLogger::LogLevel::Error, "Failed to start shutdown delay thread."));

    startTimeoutThreadReturn = true;
}

TEST_F(CFsmManagerOsmImpl_Test, FailedInStartingPreventShutdownTimeoutThread)
{
    startTimeoutThreadReturn = false;
    bosch::vrte::stm::testing::CCaptureTraces traces;

    gotoRUN();

    EXPECT_FALSE(m_fsm->m_ucmActivity);
    EXPECT_CALL(m_eh, acceptEvent(EV_OSM_UPDATE_ENTERED, _));
    EXPECT_CALL(m_eh, acceptEvent(EV_OSM_FSM_UCM_DOMAIN_INFO_SW_UPDATE, _));
    EXPECT_CALL(m_eh, acceptEvent(EV_OSM_START_UPDATE_OK, _));
    EXPECT_CALL(m_eh, acceptEvent(EV_OSM_UPDATE_REACHED, _));
    m_fsm->acceptEvent(EV_EH_START_UPDATE, std::string());

    EXPECT_TRUE(traces.contains(CLogger::LogLevel::Error, "Failed to start shutdown prevention timeout thread."));
    startTimeoutThreadReturn = true;
}

}  // namespace testing
}  // namespace osm
}  // namespace stm
}  // namespace vrte
}  // namespace bosch
