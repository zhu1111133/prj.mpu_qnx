//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2018-2022 by DENSO Corporation. All rights reserved.
//
// This file is property of DENSO Corporation. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
//
/// @file      tests/VRTE_UT/updaterequestinterfaceimpl_UT/updaterequestinterfaceimpl_UT.cpp
/// @brief     Unit test of CUpdateRequestSkeletonImpl class
/// @copyright DENSO Corporation 2018-2022
/// @author    VRTE StM Team
//
//=============================================================================

/// <ts_dt>Description</ts_dt><ts_dd>Unit test for the CComponentRequestSkeletonImpl class.</ts_dd>

#include "external_interfaces/update_request/updaterequestinterfaceimpl.hpp"

#include "bosch/vrte/stm/processconfig.hpp"
#include "bosch/vrte/stm/stringutils.hpp"
#include "bosch/vrte/stm/types.hpp"

// Mocks
#include "bosch/vrte/stm/ecucfg/mock_configmanagerproject.h"
#include "mocks/bosch/vrte/stm/ecucfg/mock_configmanager.h"
#include "mocks/bosch/vrte/stm/eh/mock_eventhandler.h"
#include "mocks/bosch/vrte/stm/mock_logging.h"
#include "mocks/bosch/vrte/stm/persistency/mock_ipersistencyhandler.h"

#include <gtest/gtest.h>

using ::testing::_;
using ::testing::AnyNumber;
using ::testing::DoAll;
using ::testing::Return;
using ::testing::SetArgReferee;

namespace ara
{
namespace sm
{
namespace update_request
{
namespace skeleton
{
struct UpdateRequestSkeleton::OfferServiceReturn UpdateRequestSkeleton::offerServiceReturn;
}  // namespace skeleton
}  // namespace update_request
}  // namespace sm
}  // namespace ara

namespace bosch
{
namespace vrte
{
namespace stm
{
namespace eh
{
namespace test
{

// Subclass CUpdateRequestSkeletonImpl in order to make protected methods accessible.
class CUpdateRequestSkeletonImplPublic : public CUpdateRequestSkeletonImpl
{
public:
    CUpdateRequestSkeletonImplPublic(CIEventHandler&                    f_eh,
                                     ecucfg::CIConfigManager&           f_ecucfg,
                                     persistency::CIPersistencyHandler& f_persistency)
        : CUpdateRequestSkeletonImpl(f_eh, f_ecucfg, f_persistency)
    {
    }

    // Make toStdVector public
    std::vector<std::string> doToStdVector(const ara::sm::FunctionGroupList& f_fgs)
    {
        return toStdVector(f_fgs);
    }

    // Make m_baseTimeout overwritable.
    void setBaseTimeout(std::chrono::milliseconds f_timeout)
    {
        m_baseTimeout = f_timeout;
    }

    // Make m_startupTimeout overwritable.
    void setStartupTimeout(std::chrono::milliseconds f_timeout)
    {
        m_startupTimeout = f_timeout;
    }
};

class CUpdateRequestSkeletonImpl_UT : public ::testing::Test
{
protected:
    void SetUp() override
    {
        EXPECT_CALL(m_persistency, flush()).Times(AnyNumber());
    }

    /// @brief Send a response message to the plugin using a different thread context.
    std::thread sendResponse(std::shared_ptr<CUpdateRequestSkeletonImplPublic>& f_plugin,
                             uint64_t                                           f_event,
                             const std::string&                                 f_data = std::string())
    {
        return std::thread([f_plugin, f_event, f_data]() { f_plugin->acceptEventFromEh(f_event, f_data); });
    }

    /// @brief Create an update request interface plugin object.
    std::shared_ptr<CUpdateRequestSkeletonImplPublic> create(bool f_session = false)
    {
        // The constructor will always register at EH and read update session from persistency.
        EXPECT_CALL(m_eh, intRegisterAtEventHandler(_, _, _)).Times(1).WillOnce(Return(EStdReturnType::OK));
        EXPECT_CALL(m_eh, intRemoveClientAtEventHandler(_, _, _)).Times(1).WillOnce(Return(EStdReturnType::OK));
        EXPECT_CALL(m_persistency, isInitializedSuccess()).Times(1).WillOnce(Return(true));

        // UpdateRequestIF reads the update session flag on start.
        EXPECT_CALL(m_persistency, readFromFile(PER_KEY_UPDATE_SESSION, _))
            .Times(1)
            .WillOnce(
                DoAll(SetArgReferee<1>(f_session ? PER_VALUE_UPDATE_SESSION_ACTIVE : PER_VALUE_UPDATE_SESSION_INACTIVE),
                      Return(true)));
        EXPECT_CALL(m_ecucfg, getDuration(ecucfg::UPDATE_REQUEST_BASE_RESPONSE_TIMEOUT_PARAMETER_NAME, _))
            .WillOnce(Return(ecucfg::UPDATE_REQUEST_BASE_RESPONSE_TIMEOUT_DEFAULT_VALUE));
        EXPECT_CALL(m_ecucfg, getStmConfigParameter(_, ecucfg::REJECT_UPDATE_FG_LIST_PARAMETER_NAME, _, _))
            .WillOnce(DoAll(SetArgReferee<0>("MachineFG;PlatformFG"), Return(true)));

        return std::make_shared<CUpdateRequestSkeletonImplPublic>(m_eh, m_ecucfg, m_persistency);
    }

    /// @brief Simulate a StartUpdate call AND the STM responses.
    /// @param f_plugin     Plugin
    /// @param f_success    Whether to simulate success or failure response from STM.
    void StartUpdate(std::shared_ptr<CUpdateRequestSkeletonImplPublic>& f_plugin, bool f_success = true)
    {
        std::thread responseThread;

        // Simulate response from OSM.
        EXPECT_CALL(m_eh, acceptEvent(EV_EH_START_UPDATE, "")).Times(1).WillOnce(::testing::InvokeWithoutArgs([&]() {
            responseThread = sendResponse(f_plugin, f_success ? EV_OSM_START_UPDATE_OK : EV_OSM_START_UPDATE_REQ_NOK);
        }));

        if (f_success)
        {
            // StartUpdate will reset persistency values.
            EXPECT_CALL(m_persistency, writeToFile(PER_KEY_VERIFY_UPDATE, PER_VALUE_NULL))
                .Times(1)
                .WillOnce(Return(true));
            EXPECT_CALL(m_persistency, writeToFile(PER_KEY_UPDATE_SESSION, PER_VALUE_UPDATE_SESSION_ACTIVE))
                .Times(1)
                .WillOnce(Return(true));
        }
        else
        {
            EXPECT_CALL(m_persistency, writeToFile(PER_KEY_VERIFY_UPDATE, _)).Times(0);
            EXPECT_CALL(m_persistency, writeToFile(PER_KEY_UPDATE_SESSION, _)).Times(0);
        }

        auto res = f_plugin->RequestUpdateSession();
        EXPECT_EQ(res.get().stmerror, ara::sm::stmStateManagementErrorType(f_success ? 0 : 10));

        responseThread.join();
    }

    /// @brief Simulate a PrepareUpdate call AND the STM responses.
    /// @param f_plugin     Plugin
    /// @param f_fgs        Function group list
    /// @param f_success    Whether to simulate success or failure response from STM.
    void PrepareUpdate(std::shared_ptr<CUpdateRequestSkeletonImplPublic>& f_plugin,
                       const ara::sm::FunctionGroupList&                  f_fgs,
                       bool                                               f_success = true)
    {
        std::string data = JoinStrings(f_plugin->doToStdVector(f_fgs), FUNCTION_GROUP_LIST_DELIMITER);

        for (auto rejectUpdateFG : m_rejectUpdateFGList)
        {
            if (std::find(f_fgs.begin(), f_fgs.end(), rejectUpdateFG) != f_fgs.end())
            {
                auto res = f_plugin->PrepareUpdate(f_fgs);
                EXPECT_EQ(res.get().stmerror, ara::sm::stmStateManagementErrorType(f_success ? 0 : 5));
                return;
            }
        }
        // if FunctionGroupList is all allowed
        {
            // Simulate response from STM.
            std::thread responseThread;
            EXPECT_CALL(m_eh, acceptEvent(EV_EH_PREPARE_UPDATE, data))
                .Times(1)
                .WillOnce(::testing::InvokeWithoutArgs([&]() {
                    responseThread =
                        sendResponse(f_plugin, f_success ? EV_EH_PREPARE_UPDATE_SUCCESS : EV_EH_PREPARE_UPDATE_FAILURE);
                }));

            auto res = f_plugin->PrepareUpdate(f_fgs);
            EXPECT_EQ(res.get().stmerror, ara::sm::stmStateManagementErrorType(f_success ? 0 : 7));

            responseThread.join();
        }
    }

    /// @brief Simulate a VerifyUpdate call AND the STM responses.
    /// @param f_plugin     Plugin
    /// @param f_fgs        Function group list
    /// @param f_success    Whether to simulate success or failure response from STM.
    void VerifyUpdate(std::shared_ptr<CUpdateRequestSkeletonImplPublic>& f_plugin,
                      const ara::sm::FunctionGroupList&                  f_fgs,
                      bool                                               f_success = true)
    {
        std::string data = JoinStrings(f_plugin->doToStdVector(f_fgs), FUNCTION_GROUP_LIST_DELIMITER);

        for (auto rejectUpdateFG : m_rejectUpdateFGList)
        {
            if (std::find(f_fgs.begin(), f_fgs.end(), rejectUpdateFG) != f_fgs.end())
            {
                auto res = f_plugin->PrepareUpdate(f_fgs);
                EXPECT_EQ(res.get().stmerror, ara::sm::stmStateManagementErrorType(f_success ? 0 : 5));
                return;
            }
        }
        // if FunctionGroupList is all allowed
        {
            // Simulate response from STM.
            std::thread responseThread;
            EXPECT_CALL(m_eh, acceptEvent(EV_EH_VERIFY_UPDATE, data))
                .Times(1)
                .WillOnce(::testing::InvokeWithoutArgs([&]() {
                    responseThread =
                        sendResponse(f_plugin, f_success ? EV_EH_VERIFY_UPDATE_SUCCESS : EV_EH_VERIFY_UPDATE_FAILURE);
                }));

            // Verify will reload ecucfg.
            EXPECT_CALL(m_ecucfg, reloadEcuCfg()).Times(1).WillOnce(Return(true));

            // Verify will fetch the stored function group list and update it.
            if (f_success)
            {
                EXPECT_CALL(m_persistency, readFromFile(PER_KEY_VERIFY_UPDATE, _))
                    .Times(1)
                    .WillOnce(DoAll(SetArgReferee<1>(PER_VALUE_NULL), Return(true)));
                EXPECT_CALL(m_persistency, writeToFile(PER_KEY_VERIFY_UPDATE, data)).Times(1).WillOnce(Return(true));
            }
            else
            {
                EXPECT_CALL(m_persistency, readFromFile(PER_KEY_VERIFY_UPDATE, _)).Times(0);
                EXPECT_CALL(m_persistency, writeToFile(PER_KEY_VERIFY_UPDATE, data)).Times(0);
            }
            auto res = f_plugin->VerifyUpdate(f_fgs);
            EXPECT_EQ(res.get().stmerror, ara::sm::stmStateManagementErrorType(f_success ? 0 : 6));

            responseThread.join();
        }
    }

    /// @brief Simulate a PrepareRollback call AND the STM responses.
    /// @param f_plugin     Plugin
    /// @param f_fgs        Function group list
    /// @param f_success    Whether to simulate success or failure response from STM.
    void PrepareRollback(std::shared_ptr<CUpdateRequestSkeletonImplPublic>& f_plugin,
                         const ara::sm::FunctionGroupList&                  f_fgs,
                         bool                                               f_success = true)
    {
        std::string data = JoinStrings(f_plugin->doToStdVector(f_fgs), FUNCTION_GROUP_LIST_DELIMITER);

        for (auto rejectUpdateFG : m_rejectUpdateFGList)
        {
            if (std::find(f_fgs.begin(), f_fgs.end(), rejectUpdateFG) != f_fgs.end())
            {
                auto res = f_plugin->PrepareUpdate(f_fgs);
                EXPECT_EQ(res.get().stmerror, ara::sm::stmStateManagementErrorType(f_success ? 0 : 5));
                return;
            }
        }
        // if FunctionGroupList is all allowed
        {
            // Simulate response from STM.
            std::thread responseThread;
            EXPECT_CALL(m_eh, acceptEvent(EV_EH_PREPARE_ROLLBACK, data))
                .Times(1)
                .WillOnce(::testing::InvokeWithoutArgs([&]() {
                    responseThread = sendResponse(f_plugin, f_success ? EV_EH_PREPARE_ROLLBACK_UPDATE_SUCCESS
                                                                      : EV_EH_PREPARE_ROLLBACK_UPDATE_FAILURE);
                }));
            if (f_success)
            {
                // PrepareRollback will reset persistency values.
                EXPECT_CALL(m_persistency, writeToFile(PER_KEY_VERIFY_UPDATE, PER_VALUE_NULL))
                    .Times(1)
                    .WillOnce(Return(true));
                EXPECT_CALL(m_persistency, writeToFile(PER_KEY_UPDATE_SESSION, PER_VALUE_UPDATE_SESSION_ACTIVE))
                    .Times(1)
                    .WillOnce(Return(true));
            }
            else
            {
                EXPECT_CALL(m_persistency, writeToFile(PER_KEY_VERIFY_UPDATE, _)).Times(0);
                EXPECT_CALL(m_persistency, writeToFile(PER_KEY_UPDATE_SESSION, _)).Times(0);
            }
            auto res = f_plugin->PrepareRollback(f_fgs);
            EXPECT_EQ(res.get().stmerror, ara::sm::stmStateManagementErrorType(f_success ? 0 : 8));

            responseThread.join();
        }
    }

    /// @brief Simulate a ResetMachine call AND the STM responses.
    /// @param f_plugin     Plugin
    /// @param f_success    Whether to simulate success or failure response from STM.
    void ResetMachine(std::shared_ptr<CUpdateRequestSkeletonImplPublic>& f_plugin, bool f_success = true)
    {
        std::string data = std::string("MachineFG") + FUNCTION_GROUP_STATE_ADD_DELIMITER + "RestartOS";
        std::thread responseThread;
        EXPECT_CALL(m_eh, acceptEvent(EV_EH_RESET_MACHINE_SET_FG_STATE, data))
            .Times(1)
            .WillOnce(::testing::InvokeWithoutArgs([&]() {
                responseThread =
                    sendResponse(f_plugin, f_success ? EV_FGM_SET_FG_STATE_SUCCESS : EV_FGM_SET_FG_STATE_FAIL, data);
            }));

        auto res = f_plugin->ResetMachine();
        EXPECT_EQ(res.get().stmerror, ara::sm::stmStateManagementErrorType(f_success ? 0 : 11));

        responseThread.join();
    }

    /// @brief Simulate a ResetMachine call AND the STM responses.
    /// @param f_plugin     Plugin
    /// @param f_fgs        Function group list to be read from persistency.
    /// @param f_success    Whether to simulate success or failure response from STM.
    void StopUpdate(std::shared_ptr<CUpdateRequestSkeletonImplPublic>& f_plugin,
                    const ara::sm::FunctionGroupList&                  f_fgs,
                    bool                                               f_success = true)
    {
        std::string data = JoinStrings(f_plugin->doToStdVector(f_fgs), FUNCTION_GROUP_LIST_DELIMITER);

        // Simulate STOP_UPDATE response from STM
        std::thread responseThread;
        EXPECT_CALL(m_eh, acceptEvent(EV_EH_STOP_UPDATE, data)).Times(1).WillOnce(::testing::InvokeWithoutArgs([&]() {
            responseThread = sendResponse(f_plugin, f_success ? EV_EH_STOP_UPDATE_SUCCESS : EV_EH_STOP_UPDATE_FAILURE);
        }));

        // StopUpdate will read the stored function group list and then clear the stored function group list and update
        // flag.
        EXPECT_CALL(m_persistency, readFromFile(PER_KEY_VERIFY_UPDATE, _))
            .Times(1)
            .WillOnce(DoAll(SetArgReferee<1>(data), Return(true)));
        EXPECT_CALL(m_persistency, writeToFile(PER_KEY_VERIFY_UPDATE, PER_VALUE_NULL)).Times(1).WillOnce(Return(true));
        EXPECT_CALL(m_persistency, writeToFile(PER_KEY_UPDATE_SESSION, PER_VALUE_UPDATE_SESSION_INACTIVE))
            .Times(1)
            .WillOnce(Return(true));

        bosch::vrte::stm::testing::CCaptureTraces traces;
        auto                                      res = f_plugin->StopUpdateSession();
        if (f_success)
        {
            EXPECT_TRUE(traces.contains(CLogger::LogLevel::Info, "UpdateRequest::StopUpdateSession() successful"));
        }
        else
        {
            EXPECT_TRUE(traces.contains(CLogger::LogLevel::Error, "UpdateRequest::StopUpdateSession() failed"));
        }
        EXPECT_EQ(res.get().stmerror, ara::sm::stmStateManagementErrorType(f_success ? 0 : 5));

        responseThread.join();
    }

    const std::string PER_VALUE_NULL = "null";

    testing::CMockEventHandler                     m_eh;
    ecucfg::testing::CMockConfigManager            m_ecucfg;
    persistency::testing::CMockIPersistencyHandler m_persistency;
    std::vector<std::string>                       m_rejectUpdateFGList = {"MachineFG", "PlatformFG"};
};

/// <dt>Description</dt><dd>Create instance of the CUpdateRequestSkeletonImpl class</dd>
/// <dt>Expected result</dt><dd>Instance is created and service is offered </dd>
TEST_F(CUpdateRequestSkeletonImpl_UT, instanceCreated_bad)
{
    EXPECT_CALL(m_eh, intRegisterAtEventHandler(_, _, _)).Times(1).WillOnce(Return(EStdReturnType::NOT_OK));
    EXPECT_CALL(m_eh, intRemoveClientAtEventHandler(_, _, _)).Times(1).WillOnce(Return(EStdReturnType::OK));
    EXPECT_CALL(m_persistency, isInitializedSuccess()).Times(1).WillOnce(Return(true));

    EXPECT_CALL(m_persistency, readFromFile(PER_KEY_UPDATE_SESSION, _))
        .Times(1)
        .WillOnce(DoAll(SetArgReferee<1>(PER_VALUE_UPDATE_SESSION_INACTIVE), Return(true)));

    bosch::vrte::stm::testing::CCaptureTraces traces;
    auto plugin = std::make_shared<CUpdateRequestSkeletonImpl>(m_eh, m_ecucfg, m_persistency);

    EXPECT_TRUE(traces.contains(CLogger::LogLevel::Error, "UpdateRequest Interface failed to register at EH"));
}

/// <dt>Description</dt><dd>At construction OfferService fails</dd>
/// <dt>Expected result</dt><dd>Situation is logged</dd>
TEST_F(CUpdateRequestSkeletonImpl_UT, offerServiceFails_logIsPrinted)
{
    EXPECT_CALL(m_eh, intRegisterAtEventHandler(_, _, _)).Times(1).WillOnce(Return(EStdReturnType::OK));
    EXPECT_CALL(m_eh, intRemoveClientAtEventHandler(_, _, _)).Times(1).WillOnce(Return(EStdReturnType::OK));
    EXPECT_CALL(m_persistency, isInitializedSuccess()).Times(1).WillOnce(Return(true));
    bosch::vrte::stm::testing::CCaptureTraces traces;
    ara::sm::update_request::skeleton::UpdateRequestSkeleton::offerServiceReturn.setError();
    auto plugin = std::make_shared<CUpdateRequestSkeletonImpl>(m_eh, m_ecucfg, m_persistency);
    EXPECT_TRUE(traces.contains(CLogger::LogLevel::Error, "OfferService failed: "));
}

/// <dt>Description</dt><dd>Test the function acceptEventFromEh from the CUpdateRequestSkeletonImpl class</dd>
/// <dt>Expected result</dt><dd>the acceptEventFromEh returns normaly </dd>
TEST_F(CUpdateRequestSkeletonImpl_UT, acceptEventFromEh)
{
    auto plugin = create();
    plugin->acceptEventFromEh(0xFFFFFFFF, "");
}

/// <dt>Description</dt><dd>Test the function StopUpdateSession from the CUpdateRequestSkeletonImpl class</dd>
/// <dt>Expected result</dt><dd>Error trace because update session was not started before</dd>
TEST_F(CUpdateRequestSkeletonImpl_UT, StopUpdateSession)
{
    auto plugin = create();

    bosch::vrte::stm::testing::CCaptureTraces traces;
    auto                                      res = plugin->StopUpdateSession();
    EXPECT_TRUE(traces.contains(CLogger::LogLevel::Error, "UpdateRequest::StopUpdateSession() rejected"));

    EXPECT_EQ(res.get().stmerror, ara::sm::stmStateManagementErrorType(5));
}

/// <dt>Description</dt><dd>Test the function StartUpdateSession from the CUpdateRequestSkeletonImpl class</dd>
/// <dt>Expected result</dt><dd>StopUpdate closes but with FGM errors. EcuCfg reload is still called.</dd>
TEST_F(CUpdateRequestSkeletonImpl_UT, StopUpdateSession_failed_and_close)
{
    auto plugin = create();
    plugin->acceptEventFromEh(SM_STARTUP_FINISHED);
    StartUpdate(plugin);
    VerifyUpdate(plugin, {"FG1", "FG10"});
    StopUpdate(plugin, {"FG1", "FG10"}, false);

    // StopUpdate failed, but the next update session can be started.
    StartUpdate(plugin);

    while (plugin.use_count() > 1)
    {
        std::this_thread::sleep_for(std::chrono::milliseconds(100));
    }
}

/// <dt>Description</dt><dd>Calling StopUpdateSession() in a running update session.</dd>
/// <dt>Expected result</dt><dd>StopUpdateSession() succeeds and gives corresponding trace.</dd>
TEST_F(CUpdateRequestSkeletonImpl_UT, StopUpdateSession_successfull)
{
    auto plugin = create();
    plugin->acceptEventFromEh(SM_STARTUP_FINISHED);
    StartUpdate(plugin);
    VerifyUpdate(plugin, {"FG1", "FG10"});
    StopUpdate(plugin, {"FG1", "FG10"});

    while (plugin.use_count() > 1)
    {
        std::this_thread::sleep_for(std::chrono::milliseconds(100));
    }
}

/// <dt>Description</dt><dd>Test the function StartUpdateSession from the CUpdateRequestSkeletonImpl class</dd>
/// <dt>Expected result</dt><dd>Call rejected since session is already started... 5</dd>
TEST_F(CUpdateRequestSkeletonImpl_UT, StartUpdateSession_SessionAlreadyStarted)
{
    auto plugin = create();
    plugin->acceptEventFromEh(SM_STARTUP_FINISHED);

    StartUpdate(plugin);

    auto res = plugin->RequestUpdateSession();
    EXPECT_EQ(res.get().stmerror, ara::sm::stmStateManagementErrorType(9));
}

/// <dt>Description</dt><dd>Test the function StartUpdateSession from the CUpdateRequestSkeletonImpl class</dd>
/// <dt>Expected result</dt><dd>OSM fails transition, so StartUpdateSession fails</dd>
TEST_F(CUpdateRequestSkeletonImpl_UT, StartUpdateSession_failed)
{
    auto plugin = create();
    plugin->acceptEventFromEh(SM_STARTUP_FINISHED);
    StartUpdate(plugin, false);

    while (plugin.use_count() > 1)
    {
        std::this_thread::sleep_for(std::chrono::milliseconds(100));
    }
}

/// <dt>Description</dt><dd>Call StartUpdateSession() before SM_STARTUP_FINISHED was received.</dd>
/// <dt>Expected result</dt><dd>Request is rejected.</dd>
TEST_F(CUpdateRequestSkeletonImpl_UT, StartUpdateSession_StartupManagerNotFinished_failed)
{
    auto plugin = create();
    auto res    = plugin->RequestUpdateSession();
    EXPECT_EQ(res.get().stmerror, ara::sm::stmStateManagementErrorType(5));
}

/// <dt>Description</dt><dd>Test the function ResetMachine when session is not initiated</dd>
/// <dt>Expected result</dt><dd>Requesting machine reset is rejected.</dd>
TEST_F(CUpdateRequestSkeletonImpl_UT, ResetMachine_noSession_rejectedimeout)
{
    auto plugin = create();
    auto res    = plugin->ResetMachine();
    EXPECT_EQ(res.get().stmerror, ara::sm::stmStateManagementErrorType(5));
}

/// <dt>Description</dt><dd>Test the function ResetMachine from the CUpdateRequestSkeletonImpl class</dd>
/// <dt>Expected result</dt><dd>MachineFG;Restart is raised and success error is returned</dd>
TEST_F(CUpdateRequestSkeletonImpl_UT, ResetMachine)
{
    auto plugin = create();
    plugin->acceptEventFromEh(SM_STARTUP_FINISHED);
    StartUpdate(plugin);
    ResetMachine(plugin);

    while (plugin.use_count() > 1)
    {
        std::this_thread::sleep_for(std::chrono::milliseconds(100));
    }
}

/// <dt>Description</dt><dd>Test the function ResetMachine from the CUpdateRequestSkeletonImpl class</dd>
/// <dt>Expected result</dt><dd>MachineFG;Restart is raised and reset transition fails.</dd>
TEST_F(CUpdateRequestSkeletonImpl_UT, ResetMachine_failed)
{
    auto plugin = create();
    plugin->acceptEventFromEh(SM_STARTUP_FINISHED);
    StartUpdate(plugin);
    ResetMachine(plugin, false);

    while (plugin.use_count() > 1)
    {
        std::this_thread::sleep_for(std::chrono::milliseconds(100));
    }
}

/// <dt>Description</dt><dd>Test the function PrepareUpdate from the CUpdateRequestSkeletonImpl class</dd>
/// <dt>Expected result</dt><dd>When < session is not initiate shall return error 5/dd>
TEST_F(CUpdateRequestSkeletonImpl_UT, PrepareUpdate_no_session)
{
    auto plugin = create();
    auto res    = plugin->PrepareUpdate({"FG_TEST"});
    EXPECT_EQ(res.get().stmerror, ara::sm::stmStateManagementErrorType(5));
}

/// <dt>Description</dt><dd>Test the function PrepareUpdate from the CUpdateRequestSkeletonImpl class</dd>
/// <dt>Expected result</dt><dd>PrepareUpdate works with multiple function groups request.</dd>
TEST_F(CUpdateRequestSkeletonImpl_UT, PrepareUpdate_multiple_fgs_ok)
{
    auto plugin = create();
    plugin->acceptEventFromEh(SM_STARTUP_FINISHED);
    StartUpdate(plugin);
    PrepareUpdate(plugin, {"FG1", "FG2", "FG3"});

    while (plugin.use_count() > 1)
    {
        std::this_thread::sleep_for(std::chrono::milliseconds(100));
    }
}

/// <dt>Description</dt><dd>Test the function PrepareUpdate from the CUpdateRequestSkeletonImpl class</dd>
/// <dt>Expected result</dt><dd>When A registered function group is given but kFailed is returned</dd>
TEST_F(CUpdateRequestSkeletonImpl_UT, PrepareUpdate_bad_return)
{
    auto plugin = create();
    plugin->acceptEventFromEh(SM_STARTUP_FINISHED);
    StartUpdate(plugin);
    PrepareUpdate(plugin, {"FG1", "FG2", "FG3"}, false);

    while (plugin.use_count() > 1)
    {
        std::this_thread::sleep_for(std::chrono::milliseconds(100));
    }
}

/// <dt>Description</dt><dd>Test the function PrepareUpdate from the CUpdateRequestSkeletonImpl class</dd>
/// <dt>Expected result</dt><dd>When A registered function group is given it success</dd>
TEST_F(CUpdateRequestSkeletonImpl_UT, PrepareUpdate_ok)
{
    auto plugin = create();
    plugin->acceptEventFromEh(SM_STARTUP_FINISHED);
    StartUpdate(plugin);
    PrepareUpdate(plugin, {"UpdateFG"});

    while (plugin.use_count() > 1)
    {
        std::this_thread::sleep_for(std::chrono::milliseconds(100));
    }
}

/// <dt>Description</dt><dd>Test the function PrepareUpdate from the CUpdateRequestSkeletonImpl class</dd>
/// <dt>Expected result</dt><dd>When MachineFG is in the Updated Fgs list then session is not initiate shall return
/// error 5/dd>
TEST_F(CUpdateRequestSkeletonImpl_UT, PrepareUpdate_machinefg_failed)
{
    auto plugin = create();
    auto res    = plugin->PrepareUpdate({"MachineFG"});
    EXPECT_EQ(res.get().stmerror, ara::sm::stmStateManagementErrorType(5));
}

/// <dt>Description</dt><dd>Test the function PrepareUpdate from the CUpdateRequestSkeletonImpl class</dd>
/// <dt>Expected result</dt><dd>When PlatformFG is in the Updated Fgs list then session is not initiate shall return
/// error 5/dd>
TEST_F(CUpdateRequestSkeletonImpl_UT, PrepareUpdate_platformfg_failed)
{
    auto plugin = create();
    auto res    = plugin->PrepareUpdate({"PlatformFG"});
    EXPECT_EQ(res.get().stmerror, ara::sm::stmStateManagementErrorType(5));
}

/// <dt>Description</dt><dd>Test the function VerifyUpdate from the CUpdateRequestSkeletonImpl class</dd>
/// <dt>Expected result</dt><dd>When the session is not initiate shall return error 5 and no reloading of EcuCfg shall
/// be triggered.</dd>
TEST_F(CUpdateRequestSkeletonImpl_UT, VerifyUpdate_no_session)
{
    auto plugin = create();

    // No called to reloading shall happen, since the kRejected should come first.
    EXPECT_CALL(m_ecucfg, reloadEcuCfg()).Times(0);

    auto res = plugin->VerifyUpdate({"FG_TEST"});
    EXPECT_EQ(res.get().stmerror, ara::sm::stmStateManagementErrorType(5));
}

/// <dt>Description</dt><dd>Test the function VerifyUpdate from the CUpdateRequestSkeletonImpl class</dd>
/// <dt>Expected result</dt><dd>When A registered function group is given but kFailed is returned. The reloading of
/// EcuCfg shall still be called.</dd>
TEST_F(CUpdateRequestSkeletonImpl_UT, VerifyUpdate_bad_return)
{
    auto plugin = create();
    plugin->acceptEventFromEh(SM_STARTUP_FINISHED);
    StartUpdate(plugin);
    VerifyUpdate(plugin, {"UpdateFG"}, false);

    while (plugin.use_count() > 1)
    {
        std::this_thread::sleep_for(std::chrono::milliseconds(100));
    }
}

/// <dt>Description</dt><dd>Test the function VerifyUpdate from the CUpdateRequestSkeletonImpl class</dd>
/// <dt>Expected result</dt><dd>When A registered function group is given but kFailed is returned, since reloading
/// failed.</dd>
TEST_F(CUpdateRequestSkeletonImpl_UT, VerifyUpdate_reloading_failed)
{
    auto plugin = create();
    plugin->acceptEventFromEh(SM_STARTUP_FINISHED);
    StartUpdate(plugin);

    std::string fg   = "UpdateFG";
    std::string data = fg + FUNCTION_GROUP_STATE_ADD_DELIMITER + "Verify";

    // simulating reloading fails
    EXPECT_CALL(m_ecucfg, reloadEcuCfg()).Times(1).WillOnce(Return(false));

    // therefore no state transition call is expected any more, errorCode 6 is returned immediately
    EXPECT_CALL(m_eh, acceptEvent(EV_EH_VERIFY_UPDATE, _)).Times(0);

    auto res = plugin->VerifyUpdate({fg});
    EXPECT_EQ(res.get().stmerror, ara::sm::stmStateManagementErrorType(6));
}

/// <dt>Description</dt><dd>Test the function VerifyUpdate from the CUpdateRequestSkeletonImpl class</dd>
/// <dt>Expected result</dt><dd>When MachineFG is in the Updated Fgs list then session is not initiate shall return
/// error 5/dd>
TEST_F(CUpdateRequestSkeletonImpl_UT, VerifyUpdate_machinefg_failed)
{
    auto plugin = create();
    auto res    = plugin->VerifyUpdate({"MachineFG"});
    EXPECT_EQ(res.get().stmerror, ara::sm::stmStateManagementErrorType(5));
}

/// <dt>Description</dt><dd>Test the function VerifyUpdate from the CUpdateRequestSkeletonImpl class</dd>
/// <dt>Expected result</dt><dd>When PlatformFG is in the Updated Fgs list then session is not initiate shall return
/// error 5/dd>
TEST_F(CUpdateRequestSkeletonImpl_UT, VerifyUpdate_platformfg_failed)
{
    auto plugin = create();
    auto res    = plugin->VerifyUpdate({"PlatformFG"});
    EXPECT_EQ(res.get().stmerror, ara::sm::stmStateManagementErrorType(5));
}

/// <dt>Description</dt><dd>Test the function VerifyUpdate from the CUpdateRequestSkeletonImpl class</dd>
/// <dt>Expected result</dt><dd>When A registered function group is given it success. The reload of EcuCfg shall be
/// called.</dd>
TEST_F(CUpdateRequestSkeletonImpl_UT, VerifyUpdate_ok)
{
    auto plugin = create();
    plugin->acceptEventFromEh(SM_STARTUP_FINISHED);
    StartUpdate(plugin);
    VerifyUpdate(plugin, {"FG1", "FG4"});

    while (plugin.use_count() > 1)
    {
        std::this_thread::sleep_for(std::chrono::milliseconds(100));
    }
}

/// <dt>Description</dt><dd>Calling VerifyUpdate() twice in a row.</dd>
/// <dt>Expected result</dt><dd>reloadEcuCfg() is only called once, and both function group lists are persisted.</dd>
TEST_F(CUpdateRequestSkeletonImpl_UT, VerifyUpdate_calledTwiceInARow_onlyOneEcuReloadAndBothFgListsStored)
{
    auto plugin = create();
    plugin->acceptEventFromEh(SM_STARTUP_FINISHED);
    StartUpdate(plugin);

    std::string ab   = JoinStrings({"a", "b"}, FUNCTION_GROUP_LIST_DELIMITER);
    std::string abcd = JoinStrings({"a", "b", "c", "d"}, FUNCTION_GROUP_LIST_DELIMITER);

    // At consecutive calls of VerifyUpdate the ecucfg shall only be reloaded once.
    EXPECT_CALL(m_ecucfg, reloadEcuCfg()).WillOnce(Return(true));

    // Simulate response from STM.
    std::vector<std::thread> responseThreads;
    EXPECT_CALL(m_eh, acceptEvent(EV_EH_VERIFY_UPDATE, _)).Times(2).WillRepeatedly(::testing::InvokeWithoutArgs([&]() {
        responseThreads.push_back(sendResponse(plugin, EV_EH_VERIFY_UPDATE_SUCCESS));
    }));

    EXPECT_CALL(m_persistency, readFromFile(PER_KEY_VERIFY_UPDATE, _))
        .Times(2)
        // On the first VerifyUpdate(), persistency will return "null" as fg list.
        .WillOnce(DoAll(SetArgReferee<1>(PER_VALUE_NULL), Return(true)))
        // On the second VerifyUpdate(), persistency will return "a,b" as fg list.
        .WillOnce(DoAll(SetArgReferee<1>(ab), Return(true)));

    // This is the first writeToFile("a,b");
    EXPECT_CALL(m_persistency, writeToFile(PER_KEY_VERIFY_UPDATE, ab)).Times(1).WillOnce(Return(true));
    // This is the first writeToFile("a,b,c,d");
    EXPECT_CALL(m_persistency, writeToFile(PER_KEY_VERIFY_UPDATE, abcd)).Times(1).WillOnce(Return(true));

    auto res = plugin->VerifyUpdate({"a", "b"});
    EXPECT_EQ(res.get().stmerror, ara::sm::stmStateManagementErrorType(0));
    res = plugin->VerifyUpdate({"c", "d"});
    EXPECT_EQ(res.get().stmerror, ara::sm::stmStateManagementErrorType(0));

    for (auto& t : responseThreads)
    {
        t.join();
    }
}

/// <dt>Description</dt><dd>Calling VerifyUpdate() twice with intermediate PrepareUpdate.</dd>
/// <dt>Expected result</dt><dd>reloadEcuCfg() is called two times.</dd>
TEST_F(CUpdateRequestSkeletonImpl_UT, VerifyUpdate_calledTwiceWithIntermediatePrepareUpdate_twoEcuReloads)
{
    auto plugin = create();
    plugin->acceptEventFromEh(SM_STARTUP_FINISHED);
    StartUpdate(plugin);

    // With an intermediate call of PrepareUpdate the second of two VerifyUpdate calls shall reload the ecucfg again.
    // So we expect two calls of reloadEcuCfg() for this test case.
    EXPECT_CALL(m_ecucfg, reloadEcuCfg()).Times(2).WillRepeatedly(Return(true));

    // Simulate response from STM.
    std::vector<std::thread> responseThreads;
    EXPECT_CALL(m_eh, acceptEvent(EV_EH_VERIFY_UPDATE, _)).Times(2).WillRepeatedly(::testing::InvokeWithoutArgs([&]() {
        responseThreads.push_back(sendResponse(plugin, EV_EH_VERIFY_UPDATE_SUCCESS));
    }));

    // Concrete values of PER_KEY_VERIFY_UPDATE are not of interest for this test.
    // So always return true for read and write access.
    EXPECT_CALL(m_persistency, readFromFile(PER_KEY_VERIFY_UPDATE, _)).WillRepeatedly(Return(true));
    EXPECT_CALL(m_persistency, writeToFile(PER_KEY_VERIFY_UPDATE, _)).WillRepeatedly(Return(true));

    auto res = plugin->VerifyUpdate({"a", "b"});
    EXPECT_EQ(res.get().stmerror, ara::sm::stmStateManagementErrorType(0));

    // With each PrepareUpdate the next VerifyUpdate shall again reload the ecucfg.
    PrepareUpdate(plugin, {"UpdateFG"});

    res = plugin->VerifyUpdate({"c", "d"});
    EXPECT_EQ(res.get().stmerror, ara::sm::stmStateManagementErrorType(0));

    for (auto& t : responseThreads)
    {
        t.join();
    }
}

/// <dt>Description</dt><dd>Calling VerifyUpdate() twice with intermediate PrepareRollback.</dd>
/// <dt>Expected result</dt><dd>reloadEcuCfg() is called two times.</dd>
TEST_F(CUpdateRequestSkeletonImpl_UT, VerifyUpdate_calledTwiceWithIntermediatePrepareRollback_twoEcuReloads)
{
    auto plugin = create();
    plugin->acceptEventFromEh(SM_STARTUP_FINISHED);
    StartUpdate(plugin);

    // With an intermediate call of PrepareRollback the second of two VerifyUpdate calls shall reload the ecucfg again.
    // So we expect two calls of reloadEcuCfg() for this test case.
    EXPECT_CALL(m_ecucfg, reloadEcuCfg()).Times(2).WillRepeatedly(Return(true));

    // Simulate response from STM.
    std::vector<std::thread> responseThreads;
    EXPECT_CALL(m_eh, acceptEvent(EV_EH_VERIFY_UPDATE, _)).Times(2).WillRepeatedly(::testing::InvokeWithoutArgs([&]() {
        responseThreads.push_back(sendResponse(plugin, EV_EH_VERIFY_UPDATE_SUCCESS));
    }));

    // Concrete values of PER_KEY_VERIFY_UPDATE are not of interest for this test.
    // So always return true for read and write access.
    EXPECT_CALL(m_persistency, readFromFile(PER_KEY_VERIFY_UPDATE, _)).WillRepeatedly(Return(true));
    EXPECT_CALL(m_persistency, writeToFile(PER_KEY_VERIFY_UPDATE, _)).WillRepeatedly(Return(true));

    auto res = plugin->VerifyUpdate({"a", "b"});
    EXPECT_EQ(res.get().stmerror, ara::sm::stmStateManagementErrorType(0));

    // With each PrepareRollback the next VerifyUpdate shall again reload the ecucfg.
    PrepareRollback(plugin, {"UpdateFG"});

    res = plugin->VerifyUpdate({"c", "d"});
    EXPECT_EQ(res.get().stmerror, ara::sm::stmStateManagementErrorType(0));

    for (auto& t : responseThreads)
    {
        t.join();
    }
}

/// <dt>Description</dt><dd>Test the function PrepareRollback from the CUpdateRequestSkeletonImpl class</dd>
/// <dt>Expected result</dt><dd>When < session is not initiate shall return error 5/dd>
TEST_F(CUpdateRequestSkeletonImpl_UT, PrepareRollback_no_session)
{
    auto plugin = create();
    auto res    = plugin->PrepareRollback({"FG_TEST"});
    EXPECT_EQ(res.get().stmerror, ara::sm::stmStateManagementErrorType(5));
}

/// <dt>Description</dt><dd>Test the function PrepareRollback from the CUpdateRequestSkeletonImpl class</dd>
/// <dt>Expected result</dt><dd>When MachineFG is in the Updated Fgs list then session is not initiate shall return
/// error 5/dd>
TEST_F(CUpdateRequestSkeletonImpl_UT, PrepareRollback_machinefg_failed)
{
    auto plugin = create();
    auto res    = plugin->PrepareRollback({"MachineFG"});
    EXPECT_EQ(res.get().stmerror, ara::sm::stmStateManagementErrorType(5));
}

/// <dt>Description</dt><dd>Test the function PrepareRollback from the CUpdateRequestSkeletonImpl class</dd>
/// <dt>Expected result</dt><dd>When PlatformFG is in the Updated Fgs list then session is not initiate shall return
/// error 5/dd>
TEST_F(CUpdateRequestSkeletonImpl_UT, PrepareRollback_platformfg_failed)
{
    auto plugin = create();
    auto res    = plugin->PrepareRollback({"PlatformFG"});
    EXPECT_EQ(res.get().stmerror, ara::sm::stmStateManagementErrorType(5));
}

/// <dt>Description</dt><dd>Test the function PrepareRollback from the CUpdateRequestSkeletonImpl class</dd>
/// <dt>Expected result</dt><dd>When A registered function group is given but kFailed is returned</dd>
TEST_F(CUpdateRequestSkeletonImpl_UT, PrepareRollback_bad_return)
{
    auto plugin = create();
    plugin->acceptEventFromEh(SM_STARTUP_FINISHED);
    StartUpdate(plugin);
    PrepareRollback(plugin, {"FG5", "FG6"}, false);

    while (plugin.use_count() > 1)
    {
        std::this_thread::sleep_for(std::chrono::milliseconds(100));
    }
}

/// <dt>Description</dt><dd>Test the function PrepareRollback from the CUpdateRequestSkeletonImpl class</dd>
/// <dt>Expected result</dt><dd>When A registered function group is given it success</dd>
TEST_F(CUpdateRequestSkeletonImpl_UT, PrepareRollback)
{
    auto plugin = create();

    plugin->acceptEventFromEh(SM_STARTUP_FINISHED);
    std::this_thread::sleep_for(std::chrono::milliseconds(100));

    StartUpdate(plugin);
    PrepareRollback(plugin, {"FG5", "FG6"});

    while (plugin.use_count() > 1)
    {
        std::this_thread::sleep_for(std::chrono::milliseconds(100));
    }
}

/// <dt>Description</dt><dd>Persistency says we have an active update session. After SM finishes and OSM agrees,
/// PrepareUpdate should be allowed.</dd> <dt>Expected result</dt><dd>PrepareUpdate succeeds without a previous
/// StartUpdateSession()/dd>
TEST_F(CUpdateRequestSkeletonImpl_UT, persistedSession_StartupManagerFinishes_OsmResponsesSuccess_PrepareUpdateAllowed)
{
    auto plugin = create(true);

    std::thread responseThread;
    EXPECT_CALL(m_eh, acceptEvent(EV_EH_START_UPDATE, "")).Times(1).WillOnce(::testing::InvokeWithoutArgs([&]() {
        responseThread = sendResponse(plugin, EV_OSM_START_UPDATE_OK);
    }));

    EXPECT_CALL(m_persistency, readFromFile(PER_KEY_VERIFY_UPDATE, _))
        .Times(1)
        .WillOnce(DoAll(SetArgReferee<1>(PER_VALUE_NULL), Return(true)));

    EXPECT_CALL(m_eh, acceptEvent(EV_EH_PERSISTED_VERIFY_UPDATE_FGS, _)).Times(0);

    plugin->acceptEventFromEh(SM_STARTUP_FINISHED);
    std::this_thread::sleep_for(std::chrono::milliseconds(100));

    PrepareUpdate(plugin, {"FG1"});

    responseThread.join();
}

/// <dt>Description</dt><dd>Test the function StartUpdateSession from the CUpdateRequestSkeletonImpl class when session
/// and verify update fgs are persisted</dd> <dt>Expected result</dt><dd>StartUpdateSession is successful and verify
/// update fg list is published</dd>
TEST_F(CUpdateRequestSkeletonImpl_UT, persistedSessionWithVerifyUpdateFgs_StartUpdateSession_successful)
{
    auto plugin = create(true);

    EXPECT_CALL(m_persistency, readFromFile(PER_KEY_VERIFY_UPDATE, _))
        .Times(1)
        .WillOnce(DoAll(SetArgReferee<1>("FG1;FG2;FG3"), Return(true)));

    EXPECT_CALL(m_eh, acceptEvent(EV_EH_PERSISTED_VERIFY_UPDATE_FGS, "FG1;FG2;FG3")).Times(1);

    std::thread responseThread;
    EXPECT_CALL(m_eh, acceptEvent(EV_EH_START_UPDATE, "")).Times(1).WillOnce(::testing::InvokeWithoutArgs([&]() {
        responseThread = sendResponse(plugin, EV_OSM_START_UPDATE_OK);
    }));

    plugin->acceptEventFromEh(SM_STARTUP_FINISHED);
    std::this_thread::sleep_for(std::chrono::milliseconds(100));

    PrepareUpdate(plugin, {"FG1"});

    responseThread.join();
}

/// <dt>Description</dt><dd>Persistency says we have an active update session. After SM finishes but OSM denies,
/// PrepareUpdate should NOT be allowed.</dd> <dt>Expected result</dt><dd>PrepareUpdate is being rejected/dd>
TEST_F(CUpdateRequestSkeletonImpl_UT,
       persistedSession_StartupManagerFinishes_OsmResponsesFailure_PrepareUpdateNotAllowed)
{
    auto plugin = create(true);

    std::thread responseThread;
    EXPECT_CALL(m_eh, acceptEvent(EV_EH_START_UPDATE, "")).Times(1).WillOnce(::testing::InvokeWithoutArgs([&]() {
        responseThread = sendResponse(plugin, EV_OSM_START_UPDATE_REQ_NOK);
    }));

    // onStartupFinished() will reset persistency values in case Startup fails.
    EXPECT_CALL(m_persistency, writeToFile(PER_KEY_VERIFY_UPDATE, PER_VALUE_NULL)).Times(1).WillOnce(Return(true));
    EXPECT_CALL(m_persistency, writeToFile(PER_KEY_UPDATE_SESSION, PER_VALUE_UPDATE_SESSION_INACTIVE))
        .Times(1)
        .WillOnce(Return(true));

    plugin->acceptEventFromEh(SM_STARTUP_FINISHED);
    std::this_thread::sleep_for(std::chrono::milliseconds(100));

    auto res = plugin->PrepareUpdate({"FG_TEST"});
    EXPECT_EQ(res.get().stmerror, ara::sm::stmStateManagementErrorType(5));

    responseThread.join();
}

/// <dt>Description</dt><dd>Persistency says we have an active update session. After SM finishes but OSM does not
/// respond in time, the startup thread should time out.</dd> <dt>Expected result</dt><dd>Startup thread times out./dd>
TEST_F(CUpdateRequestSkeletonImpl_UT, persistedSession_StartupManagerFinishes_StartupThreadTimesOut)
{
    auto plugin = create(true);
    plugin->setStartupTimeout(std::chrono::milliseconds(10));

    EXPECT_CALL(m_eh, acceptEvent(EV_EH_START_UPDATE, "")).Times(1);

    // onStartupFinished() will reset persistency values in case Startup fails.
    EXPECT_CALL(m_persistency, writeToFile(PER_KEY_VERIFY_UPDATE, PER_VALUE_NULL)).Times(1).WillOnce(Return(true));
    EXPECT_CALL(m_persistency, writeToFile(PER_KEY_UPDATE_SESSION, PER_VALUE_UPDATE_SESSION_INACTIVE))
        .Times(1)
        .WillOnce(Return(true));

    bosch::vrte::stm::testing::CCaptureTraces traces;
    plugin->acceptEventFromEh(SM_STARTUP_FINISHED);
    std::this_thread::sleep_for(std::chrono::milliseconds(100));

    EXPECT_TRUE(traces.contains(CLogger::LogLevel::Error,
                                "Start update session is ongoing, but the OSM could not set to state Update."));
    EXPECT_TRUE(traces.contains(CLogger::LogLevel::Error, "timed out."));

    while (plugin.use_count() > 1)
    {
        std::this_thread::sleep_for(std::chrono::milliseconds(100));
    }
}

/// <dt>Description</dt><dd>Persistency says we have an active update session. Since SM does not send
/// SM_STARTUP_FINISHED, no further update method is allowed.</dd> <dt>Expected result</dt><dd>All update methods are
/// being rejected./dd>
TEST_F(CUpdateRequestSkeletonImpl_UT, persistedSession_StartupManagerDoesNotFinish_UpdateStepsNotAllowed)
{
    auto plugin = create(true);
    auto res0   = plugin->RequestUpdateSession();
    EXPECT_EQ(res0.get().stmerror, ara::sm::stmStateManagementErrorType(5));
    auto res1 = plugin->PrepareUpdate({"FG_TEST"});
    EXPECT_EQ(res1.get().stmerror, ara::sm::stmStateManagementErrorType(5));
    auto res2 = plugin->VerifyUpdate({"FG_TEST"});
    EXPECT_EQ(res2.get().stmerror, ara::sm::stmStateManagementErrorType(5));
    auto res3 = plugin->PrepareRollback({"FG_TEST"});
    EXPECT_EQ(res3.get().stmerror, ara::sm::stmStateManagementErrorType(5));
}

/// <dt>Description</dt><dd>Calling a second update method before the first one finished still results in both being
/// handle subsequently.</dd> <dt>Expected result</dt><dd>Methods are being handled subsequently./dd>
TEST_F(CUpdateRequestSkeletonImpl_UT, twoCommandsAtOnce_processedSequentially)
{
    auto plugin = create();
    plugin->acceptEventFromEh(SM_STARTUP_FINISHED);
    StartUpdate(plugin);

    // Simulate response from STM.
    std::vector<std::thread> responseThreads;
    EXPECT_CALL(m_eh, acceptEvent(EV_EH_PREPARE_UPDATE, "FG1")).Times(1).WillOnce(::testing::InvokeWithoutArgs([&]() {
        responseThreads.push_back(sendResponse(plugin, EV_EH_PREPARE_UPDATE_SUCCESS));
    }));
    EXPECT_CALL(m_eh, acceptEvent(EV_EH_PREPARE_UPDATE, "FG2")).Times(1).WillOnce(::testing::InvokeWithoutArgs([&]() {
        responseThreads.push_back(sendResponse(plugin, EV_EH_PREPARE_UPDATE_FAILURE));
    }));

    auto res1 = plugin->PrepareUpdate({"FG1"});
    auto res2 = plugin->PrepareUpdate({"FG2"});
    EXPECT_EQ(res1.get().stmerror, ara::sm::stmStateManagementErrorType(0));
    EXPECT_EQ(res2.get().stmerror, ara::sm::stmStateManagementErrorType(7));

    for (auto& t : responseThreads)
    {
        t.join();
    }
}

/// <dt>Description</dt><dd>Calling the destructor while the startup thread is still waiting for a response from
/// OSM.</dd> <dt>Expected result</dt><dd>The thread is being aborted and joined without us having to wait the entire
/// timeout time./dd>
TEST_F(CUpdateRequestSkeletonImpl_UT, destructor_onStartupFinishedStillRunning_threadJoinedBeforeTimeout)
{
    auto plugin = create(true);
    EXPECT_CALL(m_eh, acceptEvent(EV_EH_START_UPDATE, "")).Times(1);  // not responding

    EXPECT_CALL(m_persistency, writeToFile(PER_KEY_VERIFY_UPDATE, PER_VALUE_NULL)).Times(1).WillOnce(Return(true));
    EXPECT_CALL(m_persistency, writeToFile(PER_KEY_UPDATE_SESSION, PER_VALUE_UPDATE_SESSION_INACTIVE))
        .Times(1)
        .WillOnce(Return(true));

    plugin->acceptEventFromEh(SM_STARTUP_FINISHED);
}

/// <dt>Description</dt><dd>SM_STARTUP_FINISHED is being received twice.</dd>
/// <dt>Expected result</dt><dd>The second time the event is being ignored./dd>
TEST_F(CUpdateRequestSkeletonImpl_UT, acceptEventFromEh_StartupFinishedTwice_onlyFirstHandled)
{
    auto plugin = create(true);
    plugin->setStartupTimeout(std::chrono::milliseconds(100));
    EXPECT_CALL(m_eh, acceptEvent(EV_EH_START_UPDATE, "")).Times(1);  // not responding

    EXPECT_CALL(m_persistency, writeToFile(PER_KEY_VERIFY_UPDATE, PER_VALUE_NULL)).Times(1).WillOnce(Return(true));
    EXPECT_CALL(m_persistency, writeToFile(PER_KEY_UPDATE_SESSION, PER_VALUE_UPDATE_SESSION_INACTIVE))
        .Times(1)
        .WillOnce(Return(true));

    plugin->acceptEventFromEh(SM_STARTUP_FINISHED);
    plugin->acceptEventFromEh(SM_STARTUP_FINISHED);
}

/// <dt>Description</dt><dd>Receive SH Alive Token event from EH</dd>
/// <dt>Expected result</dt><dd>Send Alive Token Response to EH</dd>
TEST_F(CUpdateRequestSkeletonImpl_UT, acceptEventFromEh_respondToShAliveToken)
{
    auto plugin = create(false);
    EXPECT_CALL(m_eh, acceptEvent(EV_SH_ALIVE_TOKEN_RESPONSE, "PLUGIN_UPDATE_REQUEST")).Times(1);
    plugin->acceptEventFromEh(EV_SH_ALIVE_TOKEN, "");
}

/// <dt>Description</dt><dd>At construction check persistency initialization failed </dd>
/// <dt>Expected result</dt><dd>Situation is logged</dd>
TEST_F(CUpdateRequestSkeletonImpl_UT, initPersistencyFailed_logIsPrinted)
{
    EXPECT_CALL(m_eh, intRegisterAtEventHandler(_, _, _)).Times(1).WillOnce(Return(EStdReturnType::OK));
    EXPECT_CALL(m_eh, intRemoveClientAtEventHandler(_, _, _)).Times(1).WillOnce(Return(EStdReturnType::OK));
    EXPECT_CALL(m_persistency, isInitializedSuccess()).Times(1).WillOnce(Return(false));
    bosch::vrte::stm::testing::CCaptureTraces traces;
    auto plugin = std::make_shared<CUpdateRequestSkeletonImpl>(m_eh, m_ecucfg, m_persistency);
    EXPECT_TRUE(traces.contains(
        CLogger::LogLevel::Error,
        "Not offering service for UpdateRequest, because persistency initialization was not successful"));
}

}  // namespace test
}  // namespace eh
}  // namespace stm
}  // namespace vrte
}  // namespace bosch
