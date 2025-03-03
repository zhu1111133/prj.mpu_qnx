//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2018-2022 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
//
/// @file      tests/VRTE_UT/startupmanagerproject_UT/startupmanagerproject_UT.cpp
/// @brief     Unit test of startupmanagerproject.hpp
/// @copyright Robert Bosch GmbH 2018-2022
/// @author    VRTE StM Team
//
//=============================================================================

#include <gtest/gtest.h>

#include "ara/per/key_value_storage.h"
#include "ara/per/mock_persistency.h"
#include "bosch/vrte/stm/processconfig.hpp"
#include "bosch/vrte/stm/sm/fgstartupconfiguration.hpp"
#include "bosch/vrte/stm/sm/startupmanagerproject.hpp"
#include "mocks/bosch/vrte/stm/eh/mock_eventhandler.h"
#include "mocks/bosch/vrte/stm/persistency/mock_ipersistencyhandler.h"

namespace ara
{
namespace per
{
ara::core::Result<SharedHandle<KeyValueStorage>> GKeyValueStorage::g_openKeyValueStorageResult =
    ara::core::Result<SharedHandle<KeyValueStorage>>::FromValue();
}  // namespace per
}  // namespace ara

using namespace bosch::vrte::stm;
using namespace bosch::vrte::stm::sm;
using ::testing::_;
using ::testing::DoAll;
using ::testing::Return;
using ::testing::SetArgReferee;

class CStartupManagerProjectTest : public CStartupManagerProject
{
public:
    CStartupManagerProjectTest(eh::CIEventHandler&                f_eh,
                               persistency::CIPersistencyHandler& f_persistency,
                               const std::string&                 f_subsystemName)
        : CStartupManagerProject(f_eh, f_persistency, f_subsystemName)
    {
    }

    const std::map<std::string, FGStartupConfiguration>& getDataBaseFG()
    {
        return m_databaseFG;
    }

    bool test_addToFGDatabase(const FGStartupConfiguration& f_fgInfo)
    {
        return addToFGDatabase(f_fgInfo);
    }

    void test_machineStateStartupReached()
    {
        machineStateStartupReached();
    }

    bool test_isMachineStateStartupReached() const
    {
        return isMachineStateStartupReached();
    }

    void test_handleEvent(uint64_t f_event, const std::string& f_data)
    {
        handleEvent(f_event, f_data);
    }
};

/// <dt>Description</dt><dd>Test activation of FGs and startup status when update session
/// is active/dd> <dt>Expected result</dt><dd>FGs that shall be active in update session are activated and startup is
/// reached</dd>
TEST(CStartupManagerProject_Test, check_PlatformFG_ActivatedSuccessfully_StartupFinished_WhenUpdateSessionIsActive)
{
    eh::testing::CMockEventHandler                 eh;
    persistency::testing::CMockIPersistencyHandler persistencyHandler;

    // update session is active
    EXPECT_CALL(persistencyHandler, readFromFile(PER_KEY_UPDATE_SESSION, _))
        .Times(1)
        .WillOnce(DoAll(SetArgReferee<1>(PER_VALUE_UPDATE_SESSION_ACTIVE), Return(true)));

    CStartupManagerProjectTest sm(eh, persistencyHandler, "SM");

    EXPECT_CALL(eh, acceptEvent(EV_EH_SET_FG_STATE, CreateFGRequestData({"PlatformFG"}, "On"))).Times(1);
    EXPECT_CALL(eh, acceptEvent(EV_EH_SET_FG_STATE, CreateFGRequestData({"DefaultFG"}, "On"))).Times(0);
    EXPECT_CALL(eh, acceptEvent(SM_STARTUP_FINISHED, _)).Times(1);

    EXPECT_FALSE(sm.test_isMachineStateStartupReached());

    sm.test_handleEvent(EV_FGM_INITIAL_MACHINESTATE_TRANSITION_SUCCESS, "");

    EXPECT_TRUE(sm.test_isMachineStateStartupReached());
}

/// <dt>Description</dt><dd>Test activation of FGs and startup status when update session
/// is not active and sync point is not resolved/dd> <dt>Expected result</dt><dd>Not all FGs are activated and startup
/// is not finished</dd>
TEST(CStartupManagerProject_Test,
     check_PlatformFG_ActivatedSuccessfully_StartupFinished_WhenUpdateSessionIsNotActive_PlatformFGNotStarted)
{
    eh::testing::CMockEventHandler                 eh;
    persistency::testing::CMockIPersistencyHandler persistencyHandler;

    // no update session
    EXPECT_CALL(persistencyHandler, readFromFile(PER_KEY_UPDATE_SESSION, _))
        .Times(1)
        .WillOnce(DoAll(SetArgReferee<1>(PER_VALUE_UPDATE_SESSION_INACTIVE), Return(true)));

    CStartupManagerProjectTest sm(eh, persistencyHandler, "SM");

    EXPECT_CALL(eh, acceptEvent(EV_EH_SET_FG_STATE, CreateFGRequestData({"PlatformFG"}, "On"))).Times(1);
    EXPECT_CALL(eh, acceptEvent(EV_EH_SET_FG_STATE, CreateFGRequestData({"DefaultFG"}, "On"))).Times(0);
    EXPECT_CALL(eh, acceptEvent(SM_STARTUP_FINISHED, _)).Times(0);

    sm.test_machineStateStartupReached();
}

/// <dt>Description</dt><dd>Test activation of FGs and startup status when update session
/// is not active and sync point is resolved/dd> <dt>Expected result</dt><dd>All FGs are activated and startup is
/// finished</dd>
TEST(CStartupManagerProject_Test,
     check_DefaultFG_PlatformFG_ActivatedSuccessfully_StartupFinished_WhenUpdateSessionIsNotActive_PlatformFGStarted)
{
    eh::testing::CMockEventHandler                 eh;
    persistency::testing::CMockIPersistencyHandler persistencyHandler;

    // no update session
    EXPECT_CALL(persistencyHandler, readFromFile(PER_KEY_UPDATE_SESSION, _))
        .Times(1)
        .WillOnce(DoAll(SetArgReferee<1>(PER_VALUE_UPDATE_SESSION_INACTIVE), Return(true)));

    CStartupManagerProjectTest sm(eh, persistencyHandler, "SM");

    EXPECT_CALL(eh, acceptEvent(EV_EH_SET_FG_STATE, CreateFGRequestData({"PlatformFG"}, "On"))).Times(1);
    EXPECT_CALL(eh, acceptEvent(EV_EH_SET_FG_STATE, CreateFGRequestData({"DefaultFG"}, "On"))).Times(1);
    EXPECT_CALL(eh, acceptEvent(SM_STARTUP_FINISHED, _)).Times(1);

    sm.test_machineStateStartupReached();

    sm.test_handleEvent(EV_FGM_SET_FG_STATE_SUCCESS,
                        std::string("PlatformFG") + FUNCTION_GROUP_STATE_ADD_DELIMITER + "On");
}

// <dt>Description</dt><dd>Check activation order of two FGs when their sync point is resolved</dd>
/// <dt>Expected result</dt><dd>FGs are activated in parallel and startup is finished</dd>
TEST(CStartupManagerProject_Test, checkActivatinOrderOfTwoFgs_WhenTheirSyncPointResolved)
{
    eh::testing::CMockEventHandler                 eh;
    persistency::testing::CMockIPersistencyHandler persistencyHandler;

    // no update session
    EXPECT_CALL(persistencyHandler, readFromFile(PER_KEY_UPDATE_SESSION, _)).Times(1).WillOnce(Return(false));

    CStartupManagerProjectTest sm(eh, persistencyHandler, "SM");

    // add new FG synched to start of PlatformFG to test parallel activation
    sm.test_addToFGDatabase(
        FGStartupConfiguration{"ApplicationStateFG",
                               EV_EH_SET_FG_STATE,
                               "Init",
                               {FGSyncPoint{"PlatformFG", FGSyncPoint::SyncPointType::kFGActivated}}});

    EXPECT_CALL(eh, acceptEvent(EV_EH_SET_FG_STATE, CreateFGRequestData({"PlatformFG"}, "On"))).Times(1);
    EXPECT_CALL(eh, acceptEvent(EV_EH_SET_FG_STATE, CreateFGRequestData({"DefaultFG"}, "On"))).Times(1);
    EXPECT_CALL(eh, acceptEvent(EV_EH_SET_FG_STATE, CreateFGRequestData({"ApplicationStateFG"}, "Init"))).Times(1);
    EXPECT_CALL(eh, acceptEvent(SM_STARTUP_FINISHED, _)).Times(1);

    sm.test_machineStateStartupReached();

    // resolve the sync point
    sm.test_handleEvent(EV_FGM_SET_FG_STATE_SUCCESS,
                        std::string("PlatformFG") + FUNCTION_GROUP_STATE_ADD_DELIMITER + "On");
}

// <dt>Description</dt><dd>Test sync point status when improper events are received</dd>
/// <dt>Expected result</dt><dd>Sync point is not resolved</dd>
TEST(CStartupManagerProject_Test, handleEvent_improperEvent_noDependencyIsResolved)
{
    eh::testing::CMockEventHandler                 eh;
    persistency::testing::CMockIPersistencyHandler persistencyHandler;

    // no update session
    EXPECT_CALL(persistencyHandler, readFromFile(PER_KEY_UPDATE_SESSION, _)).Times(1).WillOnce(Return(false));

    CStartupManagerProjectTest sm(eh, persistencyHandler, "SM");

    // add new FG synched to start of PlatformFG
    sm.test_addToFGDatabase(
        FGStartupConfiguration{"ApplicationStateFG",
                               EV_EH_SET_FG_STATE,
                               "Init",
                               {FGSyncPoint{"PlatformFG", FGSyncPoint::SyncPointType::kFGActivated}}});

    EXPECT_CALL(eh, acceptEvent(EV_EH_SET_FG_STATE, CreateFGRequestData({"PlatformFG"}, "On"))).Times(1);
    EXPECT_CALL(eh, acceptEvent(EV_EH_SET_FG_STATE, CreateFGRequestData({"DefaultFG"}, "On"))).Times(0);
    EXPECT_CALL(eh, acceptEvent(EV_EH_SET_FG_STATE, CreateFGRequestData({"ApplicationStateFG"}, "Init"))).Times(0);
    EXPECT_CALL(eh, acceptEvent(SM_STARTUP_FINISHED, _)).Times(0);

    sm.test_machineStateStartupReached();

    // send improper events
    sm.test_handleEvent(EV_INVALID, std::string("DefaultFG") + FUNCTION_GROUP_STATE_ADD_DELIMITER + "On");
}

/// <dt>Description</dt><dd>Check the size of map m_databaseFG and the return value of method addToFGDatabase() when an
/// FG already exists in database</dd> <dt>Expected result</dt><dd>The size of map m_databaseFG is equal 2 and
/// addToFGDatabase() returns false</dd>
TEST(CStartupManagerProject_Test, configStartupFG_bAddToFgDatabase_ReturnsFalse)
{
    eh::testing::CMockEventHandler                 eh;
    persistency::testing::CMockIPersistencyHandler persistencyHandler;

    EXPECT_CALL(persistencyHandler, readFromFile(PER_KEY_UPDATE_SESSION, _))
        .Times(1)
        .WillOnce(DoAll(SetArgReferee<1>(PER_VALUE_UPDATE_SESSION_INACTIVE), Return(true)));

    CStartupManagerProjectTest sm(eh, persistencyHandler, "SM");

    EXPECT_EQ(sm.getDataBaseFG().size(), 2U);

    EXPECT_FALSE(sm.test_addToFGDatabase(FGStartupConfiguration{"DefaultFG", EV_EH_SET_FG_STATE, "Dummy"}));
    EXPECT_FALSE(sm.test_addToFGDatabase(FGStartupConfiguration{"PlatformFG", EV_EH_SET_FG_STATE, "Dummy"}));

    for (const auto& fg : {"DefaultFG", "PlatformFG"})
    {
        auto it = sm.getDataBaseFG().find(fg);

        EXPECT_NE(it, sm.getDataBaseFG().end());
        if (it != sm.getDataBaseFG().end())
        {
            EXPECT_EQ(it->first, fg);

            EXPECT_EQ((it->second).activation.event, EV_EH_SET_FG_STATE);
            EXPECT_NE((it->second).activation.eventData, "Dummy");
        }
    }

    EXPECT_EQ(sm.getDataBaseFG().size(), 2U);
}

/// <dt>Description</dt><dd>Check the configuration when persistency returns update session status as false</dd>
/// <dt>Expected result</dt><dd>The size of map m_databaseFG is equal to 1</dd>
TEST(CStartupManagerProject_Test, configStartupFG_UpdateSessionIsTrue_OneFGConfigured)
{
    eh::testing::CMockEventHandler                 eh;
    persistency::testing::CMockIPersistencyHandler persistencyHandler;

    EXPECT_CALL(persistencyHandler, readFromFile(PER_KEY_UPDATE_SESSION, _))
        .Times(1)
        .WillOnce(DoAll(SetArgReferee<1>(PER_VALUE_UPDATE_SESSION_ACTIVE), Return(true)));

    CStartupManagerProjectTest sm(eh, persistencyHandler, "SM");

    EXPECT_EQ(sm.getDataBaseFG().size(), 1);

    auto it = sm.getDataBaseFG().find("PlatformFG");

    EXPECT_NE(it, sm.getDataBaseFG().end());
    if (it != sm.getDataBaseFG().end())
    {
        EXPECT_EQ((it->second).name, "PlatformFG");
        EXPECT_EQ((it->second).activation.event, EV_EH_SET_FG_STATE);
        EXPECT_EQ((it->second).activation.eventData, "On");
        EXPECT_EQ((it->second).fgDependencies.size(), 0U);
    }
}

/// <dt>Description</dt><dd>Check the configuration when persistency returns update session status as true</dd>
/// <dt>Expected result</dt><dd>The size of map m_databaseFG is equal to 2</dd>
TEST(CStartupManagerProject_Test, configStartupFG_UpdateSessionIsFalse_TwoFGsConfigured)
{
    eh::testing::CMockEventHandler                 eh;
    persistency::testing::CMockIPersistencyHandler persistencyHandler;

    EXPECT_CALL(persistencyHandler, readFromFile(PER_KEY_UPDATE_SESSION, _))
        .Times(1)
        .WillOnce(DoAll(SetArgReferee<1>(PER_VALUE_UPDATE_SESSION_INACTIVE), Return(true)));

    CStartupManagerProjectTest sm(eh, persistencyHandler, "SM");

    EXPECT_EQ(sm.getDataBaseFG().size(), 2);

    {
        auto it = sm.getDataBaseFG().find("PlatformFG");

        EXPECT_NE(it, sm.getDataBaseFG().end());
        if (it != sm.getDataBaseFG().end())
        {
            EXPECT_EQ((it->second).name, "PlatformFG");
            EXPECT_EQ((it->second).activation.event, EV_EH_SET_FG_STATE);
            EXPECT_EQ((it->second).activation.eventData, "On");
            EXPECT_EQ((it->second).fgDependencies.size(), 0U);
        }
    }

    {
        auto it = sm.getDataBaseFG().find("DefaultFG");

        EXPECT_NE(it, sm.getDataBaseFG().end());
        if (it != sm.getDataBaseFG().end())
        {
            EXPECT_EQ((it->second).name, "DefaultFG");
            EXPECT_EQ((it->second).activation.event, EV_EH_SET_FG_STATE);
            EXPECT_EQ((it->second).activation.eventData, "On");
            EXPECT_EQ((it->second).fgDependencies.size(), 1U);
            if ((it->second).fgDependencies.size())
            {
                EXPECT_EQ((it->second).fgDependencies.front().fgName, "PlatformFG");
                EXPECT_EQ((it->second).fgDependencies.front().syncType, FGSyncPoint::SyncPointType::kFGActivated);
            }
        }
    }
}

/// <dt>Description</dt><dd>Check startup scenario when events are received through acceptEvent()</dd>
/// <dt>Expected result</dt><dd>Startup scenario executes successfully</dd>
TEST(CStartupManagerProject_Test, checkStartupScenarioWhenEventloopInvolved_StartupFinishedSuccessfully)
{
    eh::testing::CMockEventHandler                 eh;
    persistency::testing::CMockIPersistencyHandler persistencyHandler;

    EXPECT_CALL(persistencyHandler, readFromFile(PER_KEY_UPDATE_SESSION, _))
        .Times(1)
        .WillOnce(DoAll(SetArgReferee<1>(PER_VALUE_UPDATE_SESSION_INACTIVE), Return(true)));

    CStartupManagerProjectTest sm(eh, persistencyHandler, "SM");

    EXPECT_CALL(eh, acceptEvent(EV_SM_GET_INITIAL_MACHINESTATE_TRANSITION_RESULT, _)).Times(1);
    EXPECT_CALL(eh, acceptEvent(EV_EH_SET_FG_STATE, CreateFGRequestData({"PlatformFG"}, "On"))).Times(1);
    EXPECT_CALL(eh, acceptEvent(EV_EH_SET_FG_STATE, CreateFGRequestData({"DefaultFG"}, "On"))).Times(1);
    EXPECT_CALL(eh, acceptEvent(SM_STARTUP_FINISHED, _)).Times(1);
    sm.run();

    sm.acceptEvent(EV_FGM_INITIAL_MACHINESTATE_TRANSITION_SUCCESS, "");
    sm.acceptEvent(EV_FGM_SET_FG_STATE_SUCCESS, std::string("PlatformFG") + FUNCTION_GROUP_STATE_ADD_DELIMITER + "On");
}
