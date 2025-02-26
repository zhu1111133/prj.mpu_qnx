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
/// @file      tests/VRTE_UT/sm_startupmanager/startupmanager_UT.cpp
/// @brief     Unittest of Startup Manager
/// @copyright Robert Bosch GmbH 2018-2022
/// @author    VRTE StM Team
//
//=============================================================================

/// <ts_dt>Description</ts_dt><ts_dd>Unit test for the CStartupManager class.</ts_dd>

#define STM_LOG_CONTEXT SM

#include "bosch/vrte/stm/logging.hpp"

#include "bosch/vrte/stm/cm/mock_componentmanager.h"
#include "bosch/vrte/stm/eh/mock_eventhandler.h"
#include "bosch/vrte/stm/sm/startupmanager.hpp"
#include "bosch/vrte/stm/types.hpp"
#include <condition_variable>
#include <gtest/gtest.h>
#include <map>
#include <string>
#include <tuple>

using ::testing::_;
using ::testing::AtLeast;
using ::testing::InvokeWithoutArgs;
using ::testing::Return;
using namespace bosch::vrte::stm::eh::testing;

namespace bosch
{
namespace vrte
{
namespace stm
{
namespace testing
{

using namespace sm;

class StartupManager_Config : public CStartupManager
{
public:
    StartupManager_Config(eh::CIEventHandler& f_eh, const std::string& f_subsystemName)
        : CStartupManager(f_eh, f_subsystemName)
    {
    }

    bool getStartUpFinished()
    {
        return m_startupFinished;
    }

    void configureStartupFG()
    {
        // In exactly Sequences FGs need to be started
        if (false == addToFGDatabase(FGStartupConfiguration{"ApplicationStateFG", EV_EH_SET_FG_STATE, "Init"}))
        {
            LOG_ERROR() << "Could not Add function group ApplicationStateFG to database";
        }
    }

    std::list<std::string> getListOfFGRemainingToStart()
    {
        return m_listOfFGRemainingToStart;
    }

    std::map<std::string, FGStartupConfiguration>& getFGDatabase()
    {
        return m_databaseFG;
    }

    void add2FGDatabase(std::string f_fgName, FGStartupConfiguration& f_fgInfo)
    {
        m_databaseFG.insert(std::make_pair(f_fgName, f_fgInfo));
    }

    void add2ListOfFGRemainingToStart(std::string f_fgName)
    {
        m_listOfFGRemainingToStart.push_back(f_fgName);
    }

    CEventLoop& getEvent()
    {
        return m_events;
    }

    MOCK_METHOD2(handleEvent, void(uint64_t f_event, const std::string& f_data));

    void callHandleEvent(uint64_t f_event, const std::string& f_data)
    {
        CStartupManager::handleEvent(f_event, f_data);
    }

    std::set<FGSyncPoint, SyncPointCompare>& getUnresolvedFGSyncPoints()
    {
        return m_setUnresolvedFGSyncPoints;
    }

    bool test_addToFGDatabase(const FGStartupConfiguration& f_fgInfo)
    {
        return addToFGDatabase(f_fgInfo);
    }

    void test_resolveFGSyncPoint(const FGSyncPoint& f_syncPoint)
    {
        resolveFGSyncPoint(f_syncPoint);
    }

    void test_machineStateStartupReached()
    {
        machineStateStartupReached();
    }

    void test_processRemainingFGs()
    {
        processRemainingFGs();
    }

    bool test_isMachineStateStartupReached() const
    {
        return isMachineStateStartupReached();
    }

    void test_activateNextFGs()
    {
        activateNextFGs();
    }

    bool test_inDatabase(std::string f_fgName) const
    {
        return inDatabase(f_fgName);
    }

    bool test_hasUnresolvedDependencies(const FGStartupConfiguration& f_fgInfo) const
    {
        return hasUnresolvedDependencies(f_fgInfo);
    }

    void test_onStartupFinishedReached()
    {
        onStartupFinishedReached();
    }
};

class StartupManager_Test : public ::testing::Test
{
public:
    StartupManager_Config sm;
    CMockEventHandler     eh;

    StartupManager_Test()
        : sm(eh, "SM")
    {
    }

    ~StartupManager_Test() {}
};

class StartupManagerParameterizedBasedOnFixture
    : public StartupManager_Test,
      public ::testing::WithParamInterface<
          std::tuple<std::string, std::string, uint64_t, bool, std::string, FGSyncPoint::SyncPointType, bool>>
{
};

TEST_P(StartupManagerParameterizedBasedOnFixture, Test)
{
    FGStartupConfiguration appStateFG{std::get<0>(GetParam()),
                                      std::get<2>(GetParam()),
                                      std::get<1>(GetParam()),
                                      {FGSyncPoint{std::get<4>(GetParam()), std::get<5>(GetParam())}}};

    bool expectValue = std::get<6>(GetParam());

    sm.add2FGDatabase(appStateFG.name, appStateFG);

    if (!std::get<3>(GetParam()))
    {
        sm.getUnresolvedFGSyncPoints().insert(FGSyncPoint{std::get<4>(GetParam()), std::get<5>(GetParam())});
    }

    EXPECT_EQ(sm.test_hasUnresolvedDependencies(appStateFG), expectValue);
}

/// <dt>Description</dt><dd>Check the return value of method inDatabase() when method hasUnresolvedDependencies() is
/// called</dd> <dt>Expected result</dt><dd>Method inDatabase() returns false</dd>
INSTANTIATE_TEST_CASE_P(
    inDatabase_ReturnsFalse_When_isOKToActivate_IsCalled,
    StartupManagerParameterizedBasedOnFixture,
    ::testing::Values(std::make_tuple(
        "FG1", "On", EV_EH_SET_FG_STATE, false, "FG2", FGSyncPoint::SyncPointType::kFGActivated, true)));

/// <dt>Description</dt><dd>Check the return value of method inDatabase() when method isOKToActivate() is called</dd>
/// <dt>Expected result</dt><dd>Method inDatabase() returns true AND FG did not reach activated sync point</dd>
INSTANTIATE_TEST_CASE_P(
    inDatabase_ReturnsTrue_FG_DidNotReachActivatedSync_When_isOKToActivate_IsCalled,
    StartupManagerParameterizedBasedOnFixture,
    ::testing::Values(std::make_tuple(
        "FG1", "On", EV_EH_SET_FG_STATE, false, "FG1", FGSyncPoint::SyncPointType::kFGActivated, true)));

/// <dt>Description</dt><dd>Check the return value of method inDatabase() when method isOKToActivate() is called</dd>
/// <dt>Expected result</dt><dd>Method inDatabase() returns true AND FG reached activated sync point</dd>
INSTANTIATE_TEST_CASE_P(
    inDatabase_ReturnsTrue_FG_ReachedActivatedSync_When_isOKToActivate_IsCalled,
    StartupManagerParameterizedBasedOnFixture,
    ::testing::Values(std::make_tuple(
        "FG1", "On", EV_EH_SET_FG_STATE, true, "FG1", FGSyncPoint::SyncPointType::kFGActivated, false)));

/// <dt>Description</dt><dd>Check the return value of method inDatabase() when method isOKToActivate() is called</dd>
/// <dt>Expected result</dt><dd>Method inDatabase() returns true AND FG reached unknown sync point</dd>
INSTANTIATE_TEST_CASE_P(
    inDatabase_ReturnsTrue_FG_ReachedUnknownSync_When_isOKToActivate_IsCalled,
    StartupManagerParameterizedBasedOnFixture,
    ::testing::Values(std::make_tuple(
        "FG1", "On", EV_EH_SET_FG_STATE, true, "FG1", FGSyncPoint::SyncPointType::kFreeDefined, false)));

/// <dt>Description</dt><dd>Check the acceptEvent() will be called</dd>
/// <dt>Expected result</dt><dd>acceptEvent(EV_EH_SET_FG_STATE) and acceptEvent(SM_STARTUP_FINISHED) are
/// called</dd>
TEST_F(StartupManager_Test, checkForFGToActivate_Test)
{
    EXPECT_CALL(eh, acceptEvent(EV_EH_SET_FG_STATE, _)).Times(AtLeast(1));
    EXPECT_CALL(eh, acceptEvent(SM_STARTUP_FINISHED, _)).Times(1);

    sm.configureStartupFG();
    sm.test_activateNextFGs();
    sm.test_activateNextFGs();
}

/// <dt>Description</dt><dd>Check the return value of method addToFGDatabase() when adding an already existing FG</dd>
/// <dt>Expected result</dt><dd>Method addToFGDatabase() returns false</dd>
TEST_F(StartupManager_Test, addToFgDatabase_AlreadyExistFG_ReturnFalse_Test)
{
    sm.configureStartupFG();  // inserts the same FG into database
    EXPECT_FALSE(sm.test_addToFGDatabase(
        FGStartupConfiguration{"ApplicationStateFG", EV_EH_SET_FG_STATE, "Init"}));  // duplicate insertion
}

/// <dt>Description</dt><dd>Check the return value of method addToFGDatabase()</dd>
/// <dt>Expected result</dt><dd>Method addToFGDatabase() returns true</dd>
TEST_F(StartupManager_Test, addToFgDatabase_ReturnsTrue_Test)
{
    EXPECT_TRUE(sm.test_addToFGDatabase(FGStartupConfiguration{"ApplicationStateFG", EV_EH_SET_FG_STATE, "Init"}));
}

/// <dt>Description</dt><dd>Check the size of vector m_listOfFGRemainingToStart after calling method
/// addToFGDatabase()</dd>
/// <dt>Expected result</dt><dd>The size of vector m_listOfFGRemainingToStart is greater than
/// 0</dd>
TEST_F(StartupManager_Test, TheSizeOfListOfFGRemainingToStart_GreaterThan0_AfterAddToFgDatabase_Test)
{
    EXPECT_EQ(sm.getListOfFGRemainingToStart().size(), 0);

    sm.test_addToFGDatabase(FGStartupConfiguration{"ApplicationStateFG", EV_EH_SET_FG_STATE, "Init"});

    EXPECT_NE(sm.getListOfFGRemainingToStart().size(), 0);

    sm.test_addToFGDatabase(FGStartupConfiguration{"ApplicationStateFG2", EV_EH_SET_FG_STATE, "Init"});

    EXPECT_EQ(sm.getListOfFGRemainingToStart().size(), 2);
}

/// <dt>Description</dt><dd>Check the Startup Finished Reached</dd>
/// <dt>Expected result</dt><dd>Method acceptEvent(SM_STARTUP_FINISHED) is called and m_startupFinished is true</dd>
TEST_F(StartupManager_Test, vOnStartupFinishedReached_Test)
{
    EXPECT_CALL(eh, acceptEvent(SM_STARTUP_FINISHED, _)).Times(1);

    sm.test_onStartupFinishedReached();

    EXPECT_TRUE(sm.getStartUpFinished());
}

/// <dt>Description</dt><dd>Check FG is not found in the database when it was not inserted into it</dd>
/// <dt>Expected result</dt><dd>Method inDatabase() returns false</dd>
TEST_F(StartupManager_Test, inDatabase_ReturnsFalse_Test)
{
    sm.configureStartupFG();

    std::string fgName = "";
    EXPECT_FALSE(sm.test_inDatabase(fgName));
}

/// <dt>Description</dt><dd>Check FG is not found in the database when it was inserted into it</dd>
/// <dt>Expected result</dt><dd>Method inDatabase() returns true</dd>
TEST_F(StartupManager_Test, inDatabase_ReturnsTrue_Test)
{
    sm.configureStartupFG();

    std::string fgName = "ApplicationStateFG";
    EXPECT_TRUE(sm.test_inDatabase(fgName));
}

/// <dt>Description</dt><dd>Check the size of vector m_listOfFGRemainingToStart after calling activateNextFGs() when
/// all FGs have no dependency</dd> <dt>Expected result</dt><dd>The size of vector m_listOfFGRemainingToStart is 0</dd>
TEST_F(StartupManager_Test, vectorListOfFGRemainingToStart_Equals0_AfterCall_activateNextFGs_Test)
{
    EXPECT_CALL(eh, acceptEvent(EV_EH_SET_FG_STATE, CreateFGRequestData({"ApplicationStateFG"}, "Init"))).Times(1);
    EXPECT_CALL(eh, acceptEvent(EV_EH_SET_FG_STATE, CreateFGRequestData({"DefaultFG"}, "Init"))).Times(1);
    EXPECT_CALL(eh, acceptEvent(SM_STARTUP_FINISHED, _)).Times(1);

    sm.test_addToFGDatabase(FGStartupConfiguration{"ApplicationStateFG", EV_EH_SET_FG_STATE, "Init"});
    sm.test_addToFGDatabase(FGStartupConfiguration{"DefaultFG", EV_EH_SET_FG_STATE, "Init"});

    sm.test_activateNextFGs();
    EXPECT_EQ(sm.getListOfFGRemainingToStart().size(), 0);
}

/// <dt>Description</dt><dd>Check the size of vector m_listOfFGRemainingToStart when inDatabase() returns false</dd>
/// <dt>Expected result</dt><dd>The size of vector m_listOfFGRemainingToStart is kept</dd>
TEST_F(StartupManager_Test, vectorListOfFGRemainingToStart_KeepSize_BecauseOf_inDatabase_ReturnsFalse)
{
    sm.add2ListOfFGRemainingToStart("DefaultFG");  // not in database

    EXPECT_EQ(sm.getFGDatabase().size(), 0);
    EXPECT_EQ(sm.getListOfFGRemainingToStart().size(), 1);

    sm.test_activateNextFGs();

    EXPECT_EQ(sm.getListOfFGRemainingToStart().size(), 1);
}

/// <dt>Description</dt><dd>Check the size of vector m_listOfFGRemainingToStart when hasUnresolvedDependencies() returns
/// true</dd> <dt>Expected result</dt><dd>The size of vector m_listOfFGRemainingToStart is decreased by 1</dd>
TEST_F(StartupManager_Test,
       vectorListOfFGRemainingToStart_DecreaseSizeBy1_BecauseOf_hasUnresolvedDependencies_ReturnsFalse)
{
    EXPECT_CALL(eh, acceptEvent(EV_EH_SET_FG_STATE, CreateFGRequestData({"DefaultFG"}, "Init"))).Times(1);
    EXPECT_CALL(eh, acceptEvent(SM_STARTUP_FINISHED, _)).Times(1);

    sm.test_addToFGDatabase(FGStartupConfiguration{"DefaultFG", EV_EH_SET_FG_STATE, "Init"});

    EXPECT_EQ(sm.getFGDatabase().size(), 1);
    EXPECT_EQ(sm.getListOfFGRemainingToStart().size(), 1);

    sm.test_activateNextFGs();

    EXPECT_EQ(sm.getListOfFGRemainingToStart().size(), 0);
}

/// <dt>Description</dt><dd>Run sm</dd>
/// <dt>Expected result</dt><dd>Get MachineFG Startup event is sent out</dd>
TEST_F(StartupManager_Test, runSM_GetMachineStartupIsRequested)
{
    EXPECT_CALL(eh, acceptEvent(EV_SM_GET_INITIAL_MACHINESTATE_TRANSITION_RESULT, "")).Times(1);
    sm.run();
}

/// <dt>Description</dt><dd>Test the MachineStartupReached while got the GetState Startup MachineFG FG
/// successfully</dd> <dt>Expected result</dt><dd>The function isMachineStateStartupReached() returns true</dd>
TEST_F(StartupManager_Test, check_isMachineStateStartupReached_IsTrue_WhenInitialMachineStateIsReceived)
{
    // since no configuration, startup finishes
    EXPECT_CALL(eh, acceptEvent(SM_STARTUP_FINISHED, _)).Times(1);
    EXPECT_FALSE(sm.test_isMachineStateStartupReached());

    sm.callHandleEvent(EV_FGM_INITIAL_MACHINESTATE_TRANSITION_SUCCESS, "");

    EXPECT_TRUE(sm.test_isMachineStateStartupReached());
    EXPECT_TRUE(sm.getStartUpFinished());
}

/// <dt>Description</dt><dd>Test the MachineStartupReached while got the GetState Startup Default FG
/// successfully</dd> <dt>Expected result</dt><dd>The function isMachineStateStartupReached() returns false</dd>
TEST_F(StartupManager_Test, check_isMachineStateStartupReached_IsFalse_WhenUnrelatedGetStateSuccessEventIsReceived)
{
    EXPECT_CALL(eh, acceptEvent(SM_STARTUP_FINISHED, _)).Times(0);
    EXPECT_FALSE(sm.test_isMachineStateStartupReached());

    sm.callHandleEvent(EV_INVALID, "");

    EXPECT_FALSE(sm.test_isMachineStateStartupReached());
    EXPECT_FALSE(sm.getStartUpFinished());
}

/// <dt>Description</dt><dd>Machine state startup is reached when no FG is configured to start</dd>
/// <dt>Expected result</dt><dd>SM start up is reached</dd>
TEST_F(StartupManager_Test, SM_StartupIsReached_When_MachineStartupIsReached_and_NoFGToStart)
{
    EXPECT_CALL(eh, acceptEvent(SM_STARTUP_FINISHED, _)).Times(1);
    EXPECT_FALSE(sm.test_isMachineStateStartupReached());
    EXPECT_FALSE(sm.getStartUpFinished());

    sm.test_machineStateStartupReached();

    EXPECT_TRUE(sm.test_isMachineStateStartupReached());
    EXPECT_TRUE(sm.getStartUpFinished());
}

/// <dt>Description</dt><dd>Check if activation is possible after SM startup is reached</dd>
/// <dt>Expected result</dt><dd>No activation is expected</dd>
TEST_F(StartupManager_Test, noActivationAfterSMStartupIsReached)
{
    EXPECT_CALL(eh, acceptEvent(EV_EH_SET_FG_STATE, CreateFGRequestData({"DefaultFG"}, "unknown"))).Times(0);
    EXPECT_CALL(eh, acceptEvent(SM_STARTUP_FINISHED, _)).Times(1);

    sm.test_machineStateStartupReached();

    EXPECT_TRUE(sm.test_isMachineStateStartupReached());
    EXPECT_TRUE(sm.getStartUpFinished());
    EXPECT_EQ(sm.getListOfFGRemainingToStart().size(), 0);

    sm.test_addToFGDatabase(FGStartupConfiguration{"DefaultFG", EV_EH_SET_FG_STATE, "Init"});
    sm.test_machineStateStartupReached();

    EXPECT_TRUE(sm.test_isMachineStateStartupReached());
    EXPECT_TRUE(sm.getStartUpFinished());
    EXPECT_EQ(sm.getListOfFGRemainingToStart().size(), 1);

    sm.test_processRemainingFGs();

    EXPECT_TRUE(sm.getStartUpFinished());
    EXPECT_EQ(sm.getListOfFGRemainingToStart().size(), 1);
}

/// <dt>Description</dt><dd>Check if activation is possible for an FG until its all dependencies are resolved</dd>
/// <dt>Expected result</dt><dd>Activation is only possible when FG has no unresolved dependency</dd>
TEST_F(StartupManager_Test, doNotActivateFGUntilAllDependenciesAreResolved)
{
    EXPECT_CALL(eh, acceptEvent(EV_EH_SET_FG_STATE, CreateFGRequestData({"DefaultFG"}, "Init"))).Times(1);
    EXPECT_CALL(eh, acceptEvent(EV_EH_SET_FG_STATE, CreateFGRequestData({"PlatformFG"}, "Init"))).Times(1);

    // has two dependencies
    sm.test_addToFGDatabase(
        FGStartupConfiguration{"ApplicationStateFG",
                               EV_EH_SET_FG_STATE,
                               "Init",
                               {FGSyncPoint{"DefaultFG", FGSyncPoint::SyncPointType::kFGActivated},
                                FGSyncPoint{"PlatformFG", FGSyncPoint::SyncPointType::kFGActivated}}});

    sm.test_addToFGDatabase(FGStartupConfiguration{"DefaultFG", EV_EH_SET_FG_STATE, "Init"});
    sm.test_addToFGDatabase(FGStartupConfiguration{"PlatformFG", EV_EH_SET_FG_STATE, "Init"});

    EXPECT_EQ(sm.getListOfFGRemainingToStart().size(), 3U);

    sm.test_machineStateStartupReached();

    EXPECT_TRUE(sm.test_isMachineStateStartupReached());
    EXPECT_FALSE(sm.getStartUpFinished());
    EXPECT_EQ(sm.getListOfFGRemainingToStart().size(), 1U);
    if (sm.getListOfFGRemainingToStart().size())
    {
        EXPECT_EQ(sm.getListOfFGRemainingToStart().front(),
                  "ApplicationStateFG");  // not activated, still has 2 unresolved dependencies
    }

    sm.test_resolveFGSyncPoint(
        FGSyncPoint{"DefaultFG", FGSyncPoint::SyncPointType::kFGActivated});  // resolve one of the dependencies
    sm.test_processRemainingFGs();

    sm.test_resolveFGSyncPoint(
        FGSyncPoint{"DefaultFG", FGSyncPoint::SyncPointType::kFGActivated});  // try to resolve the same once more
    sm.test_processRemainingFGs();

    EXPECT_FALSE(sm.getStartUpFinished());
    EXPECT_EQ(sm.getListOfFGRemainingToStart().size(), 1U);
    if (sm.getListOfFGRemainingToStart().size())
    {
        EXPECT_EQ(sm.getListOfFGRemainingToStart().front(),
                  "ApplicationStateFG");  // not activated, still has 1 unresolved dependencies
    }

    EXPECT_CALL(eh, acceptEvent(EV_EH_SET_FG_STATE, CreateFGRequestData({"ApplicationStateFG"}, "Init"))).Times(1);
    EXPECT_CALL(eh, acceptEvent(SM_STARTUP_FINISHED, _)).Times(1);

    sm.test_resolveFGSyncPoint(
        FGSyncPoint{"PlatformFG", FGSyncPoint::SyncPointType::kFGActivated});  // resolve last dependency
    sm.test_processRemainingFGs();

    EXPECT_TRUE(sm.getStartUpFinished());
    EXPECT_EQ(sm.getListOfFGRemainingToStart().size(), 0U);  // activated
}

/// <dt>Description</dt><dd>Check if an activation is triggered if a sync point resolved information is received for an
/// unknown FG</dd> <dt>Expected result</dt><dd>Activation is not triggered</dd>
TEST_F(StartupManager_Test, resolveFGSyncPoint_undefinedFG_noActivation)
{
    EXPECT_CALL(eh, acceptEvent(EV_EH_SET_FG_STATE, CreateFGRequestData({"DefaultFG"}, "Init"))).Times(1);
    EXPECT_CALL(eh, acceptEvent(EV_EH_SET_FG_STATE, CreateFGRequestData({"ApplicationStateFG"}, "Init"))).Times(0);
    EXPECT_CALL(eh, acceptEvent(SM_STARTUP_FINISHED, _)).Times(0);

    // has a dependency
    sm.test_addToFGDatabase(
        FGStartupConfiguration{"ApplicationStateFG",
                               EV_EH_SET_FG_STATE,
                               "Init",
                               {FGSyncPoint{"DefaultFG", FGSyncPoint::SyncPointType::kFGActivated}}});

    sm.test_addToFGDatabase(FGStartupConfiguration{"DefaultFG", EV_EH_SET_FG_STATE, "Init"});

    EXPECT_EQ(sm.getListOfFGRemainingToStart().size(), 2U);

    sm.test_machineStateStartupReached();  // DefaultFG is activated

    EXPECT_TRUE(sm.test_isMachineStateStartupReached());
    EXPECT_FALSE(sm.getStartUpFinished());
    EXPECT_EQ(sm.getListOfFGRemainingToStart().size(), 1U);
    if (sm.getListOfFGRemainingToStart().size())
    {
        EXPECT_EQ(sm.getListOfFGRemainingToStart().front(),
                  "ApplicationStateFG");  // not activated, still has 1 unresolved dependencies
    }

    sm.test_resolveFGSyncPoint(FGSyncPoint{"UndefinedFG", FGSyncPoint::SyncPointType::kFGActivated});
    sm.test_processRemainingFGs();

    EXPECT_FALSE(sm.getStartUpFinished());
    EXPECT_EQ(sm.getListOfFGRemainingToStart().size(), 1U);
    if (sm.getListOfFGRemainingToStart().size())
    {
        EXPECT_EQ(sm.getListOfFGRemainingToStart().front(),
                  "ApplicationStateFG");  // not activated, still has 1 unresolved dependencies
    }
}

/// <dt>Description</dt><dd>Check insertion and removal functions of unresolvedFGSyncPoints</dd>
/// <dt>Expected result</dt><dd>Items are inserted to and removed from the list correctly</dd>
TEST_F(StartupManager_Test, testUnresolvedFGSyncPoints)
{
    auto&                    unresolvedFGSyncPoints = sm.getUnresolvedFGSyncPoints();
    std::vector<std::string> fgs{"DefaultFG11", "DefaultFG12", "DefaultFG112", "DefaultFG111",
                                 "DefaultFG1",  "DefaultFG2",  "UpdateFG",     "PlatformFG"};

    for (auto i = 0U; i < 3U; ++i)
    {
        for (const auto fg : fgs)
        {
            unresolvedFGSyncPoints.insert(FGSyncPoint{fg, FGSyncPoint::SyncPointType::kFGActivated});
            unresolvedFGSyncPoints.insert(FGSyncPoint{fg, FGSyncPoint::SyncPointType::kFreeDefined});
        }
    }

    EXPECT_EQ(unresolvedFGSyncPoints.size(), fgs.size() * 2);  // one for each of kFGActivated and kFreeDefined

    // undefined FGs
    EXPECT_FALSE(unresolvedFGSyncPoints.erase(FGSyncPoint{"DefaultFG", FGSyncPoint::SyncPointType::kFGActivated}));
    EXPECT_FALSE(unresolvedFGSyncPoints.erase(FGSyncPoint{"DefaultFG", FGSyncPoint::SyncPointType::kFreeDefined}));

    // check and remove all
    for (const auto fg : fgs)
    {
        EXPECT_EQ(unresolvedFGSyncPoints.count(FGSyncPoint{fg, FGSyncPoint::SyncPointType::kFGActivated}), 1U);
        EXPECT_TRUE(unresolvedFGSyncPoints.erase(FGSyncPoint{fg, FGSyncPoint::SyncPointType::kFGActivated}));

        EXPECT_EQ(unresolvedFGSyncPoints.count(FGSyncPoint{fg, FGSyncPoint::SyncPointType::kFreeDefined}), 1U);
        EXPECT_TRUE(unresolvedFGSyncPoints.erase(FGSyncPoint{fg, FGSyncPoint::SyncPointType::kFreeDefined}));
    }

    EXPECT_EQ(unresolvedFGSyncPoints.size(), 0U);
}

/// <dt>Description</dt><dd>Check set of unresolved FG sync point after configuring many FG startup information</dd>
/// <dt>Expected result</dt><dd>Set contains a merge of all dependencies</dd>
TEST_F(StartupManager_Test, checkUnresolvedFGSyncPoints_afterConfiguringFGs)
{
    sm.test_addToFGDatabase(
        FGStartupConfiguration{"ApplicationStateFG_1",
                               EV_EH_SET_FG_STATE,
                               "Init",
                               {FGSyncPoint{"DefaultFG_1", FGSyncPoint::SyncPointType::kFGActivated},
                                FGSyncPoint{"DefaultFG_2", FGSyncPoint::SyncPointType::kFGActivated}}});

    sm.test_addToFGDatabase(
        FGStartupConfiguration{"ApplicationStateFG_2",
                               EV_EH_SET_FG_STATE,
                               "Init",
                               {FGSyncPoint{"DefaultFG_2", FGSyncPoint::SyncPointType::kFGActivated},
                                FGSyncPoint{"DefaultFG_3", FGSyncPoint::SyncPointType::kFGActivated}}});

    sm.test_addToFGDatabase(FGStartupConfiguration{"ApplicationStateFG_3", EV_EH_SET_FG_STATE, "Init"});

    sm.test_addToFGDatabase(
        FGStartupConfiguration{"ApplicationStateFG_4",
                               EV_EH_SET_FG_STATE,
                               "Init",
                               {FGSyncPoint{"DefaultFG_4", FGSyncPoint::SyncPointType::kFGActivated},
                                FGSyncPoint{"DefaultFG_5", FGSyncPoint::SyncPointType::kFGActivated}}});

    sm.test_addToFGDatabase(
        FGStartupConfiguration{"ApplicationStateFG_5",
                               EV_EH_SET_FG_STATE,
                               "Init",
                               {FGSyncPoint{"DefaultFG_1", FGSyncPoint::SyncPointType::kFGActivated},
                                FGSyncPoint{"DefaultFG_3", FGSyncPoint::SyncPointType::kFGActivated},
                                FGSyncPoint{"DefaultFG_4", FGSyncPoint::SyncPointType::kFGActivated}}});

    sm.test_addToFGDatabase(
        FGStartupConfiguration{"ApplicationStateFG_6",
                               EV_EH_SET_FG_STATE,
                               "Init",
                               {FGSyncPoint{"DefaultFG_1", FGSyncPoint::SyncPointType::kFreeDefined},
                                FGSyncPoint{"DefaultFG_3", FGSyncPoint::SyncPointType::kFreeDefined},
                                FGSyncPoint{"DefaultFG_4", FGSyncPoint::SyncPointType::kFreeDefined}}});

    auto& unresolvedFGSyncPoints = sm.getUnresolvedFGSyncPoints();

    EXPECT_EQ(unresolvedFGSyncPoints.size(), 8U);  // DefaultFG_[1-5] kFGActivated + DefaultFG_{1,3,4} kFreeDefined
    EXPECT_EQ(unresolvedFGSyncPoints.count(FGSyncPoint{"DefaultFG_1", FGSyncPoint::SyncPointType::kFGActivated}), 1U);
    EXPECT_EQ(unresolvedFGSyncPoints.count(FGSyncPoint{"DefaultFG_2", FGSyncPoint::SyncPointType::kFGActivated}), 1U);
    EXPECT_EQ(unresolvedFGSyncPoints.count(FGSyncPoint{"DefaultFG_3", FGSyncPoint::SyncPointType::kFGActivated}), 1U);
    EXPECT_EQ(unresolvedFGSyncPoints.count(FGSyncPoint{"DefaultFG_4", FGSyncPoint::SyncPointType::kFGActivated}), 1U);
    EXPECT_EQ(unresolvedFGSyncPoints.count(FGSyncPoint{"DefaultFG_5", FGSyncPoint::SyncPointType::kFGActivated}), 1U);
    EXPECT_EQ(unresolvedFGSyncPoints.count(FGSyncPoint{"DefaultFG_1", FGSyncPoint::SyncPointType::kFreeDefined}), 1U);
    EXPECT_EQ(unresolvedFGSyncPoints.count(FGSyncPoint{"DefaultFG_3", FGSyncPoint::SyncPointType::kFreeDefined}), 1U);
    EXPECT_EQ(unresolvedFGSyncPoints.count(FGSyncPoint{"DefaultFG_4", FGSyncPoint::SyncPointType::kFreeDefined}), 1U);

    // initially activate FGs with no dependency
    EXPECT_CALL(eh, acceptEvent(EV_EH_SET_FG_STATE, CreateFGRequestData({"ApplicationStateFG_3"}, "Init"))).Times(1);

    sm.test_machineStateStartupReached();

    sm.test_resolveFGSyncPoint(FGSyncPoint{"DummyFG", FGSyncPoint::SyncPointType::kFGActivated});
    EXPECT_EQ(unresolvedFGSyncPoints.size(), 8U);

    sm.test_resolveFGSyncPoint(FGSyncPoint{"DefaultFG_1", FGSyncPoint::SyncPointType::kFGActivated});
    EXPECT_EQ(unresolvedFGSyncPoints.count(FGSyncPoint{"DefaultFG_1", FGSyncPoint::SyncPointType::kFGActivated}), 0U);
    EXPECT_EQ(unresolvedFGSyncPoints.size(), 7U);

    sm.test_resolveFGSyncPoint(FGSyncPoint{"DefaultFG_4", FGSyncPoint::SyncPointType::kFGActivated});
    EXPECT_EQ(unresolvedFGSyncPoints.count(FGSyncPoint{"DefaultFG_4", FGSyncPoint::SyncPointType::kFGActivated}), 0U);
    EXPECT_EQ(unresolvedFGSyncPoints.size(), 6U);

    sm.test_resolveFGSyncPoint(FGSyncPoint{"DefaultFG_1", FGSyncPoint::SyncPointType::kFreeDefined});
    EXPECT_EQ(unresolvedFGSyncPoints.count(FGSyncPoint{"DefaultFG_1", FGSyncPoint::SyncPointType::kFreeDefined}), 0U);
    EXPECT_EQ(unresolvedFGSyncPoints.size(), 5U);

    sm.test_resolveFGSyncPoint(FGSyncPoint{"DefaultFG_4", FGSyncPoint::SyncPointType::kFreeDefined});
    EXPECT_EQ(unresolvedFGSyncPoints.count(FGSyncPoint{"DefaultFG_4", FGSyncPoint::SyncPointType::kFreeDefined}), 0U);
    EXPECT_EQ(unresolvedFGSyncPoints.size(), 4U);

    // resolve last dependency of ApplicationStateFG_6 and expect an activation
    EXPECT_CALL(eh, acceptEvent(EV_EH_SET_FG_STATE, CreateFGRequestData({"ApplicationStateFG_6"}, "Init"))).Times(1);
    EXPECT_CALL(eh, acceptEvent(SM_STARTUP_FINISHED, _)).Times(0);

    sm.test_resolveFGSyncPoint(FGSyncPoint{"DefaultFG_3", FGSyncPoint::SyncPointType::kFreeDefined});
    sm.test_processRemainingFGs();
    EXPECT_EQ(unresolvedFGSyncPoints.count(FGSyncPoint{"DefaultFG_3", FGSyncPoint::SyncPointType::kFreeDefined}), 0U);
    EXPECT_EQ(unresolvedFGSyncPoints.size(), 3U);  // DefaultFG_{2,3,5} kFGActivated
}

/// <dt>Description</dt><dd>Check the result of the the method acceptEvent()</dd>
/// <dt>Expected result</dt><dd>The method acceptEvent() accepts event successfully</dd>
TEST_F(StartupManager_Test, acceptEvent_Successfully)
{
    std::mutex              mut;
    std::condition_variable condVar;
    bool                    processingDone{false};

    EXPECT_CALL(eh, acceptEvent(EV_SM_GET_INITIAL_MACHINESTATE_TRANSITION_RESULT, _)).Times(1);

    EXPECT_CALL(sm, handleEvent(_, _)).Times(1).WillOnce(InvokeWithoutArgs([&]() {
        std::unique_lock<std::mutex> lock(mut);
        processingDone = true;
        condVar.notify_all();
    }));

    sm.run();

    sm.acceptEvent(EV_FGM_INITIAL_MACHINESTATE_TRANSITION_SUCCESS, "");

    {
        std::unique_lock<std::mutex> lock(mut);
        EXPECT_TRUE(condVar.wait_for(lock, std::chrono::seconds(5), [&processingDone]() { return processingDone; }));
    }
}

class StartupManager_SyncPointFG_Test : public StartupManager_Test
{
public:
    void SetUp()
    {
        // has a dependency
        sm.test_addToFGDatabase(
            FGStartupConfiguration{"ApplicationStateFG",
                                   EV_EH_SET_FG_STATE,
                                   "Init",
                                   {FGSyncPoint{"DefaultFG", FGSyncPoint::SyncPointType::kFGActivated}}});

        sm.test_addToFGDatabase(FGStartupConfiguration{"DefaultFG", EV_EH_SET_FG_STATE, "Init"});
    }
};

/// <dt>Description</dt><dd>Check processRemainingFGs() when initial machine start up has not been reached</dd>
/// <dt>Expected result</dt><dd>No FG state request is sent out and SM startup is not reached</dd>
TEST_F(StartupManager_SyncPointFG_Test, processRemainingFGs_noInitialMachineStartupReached_NoFGActivation)
{
    EXPECT_CALL(eh, acceptEvent(EV_EH_SET_FG_STATE, CreateFGRequestData({"ApplicationStateFG"}, "Init"))).Times(0);
    EXPECT_CALL(eh, acceptEvent(EV_EH_SET_FG_STATE, CreateFGRequestData({"DefaultFG"}, "Init"))).Times(0);
    EXPECT_CALL(eh, acceptEvent(SM_STARTUP_FINISHED, _)).Times(0);

    EXPECT_EQ(sm.getListOfFGRemainingToStart().size(), 2U);

    sm.test_processRemainingFGs();

    EXPECT_EQ(sm.getListOfFGRemainingToStart().size(), 2U);
}

/// <dt>Description</dt><dd>Check processRemainingFGs() when initial machine startup has been reached but the dependency
/// has not been resolved</dd> <dt>Expected result</dt><dd>c</dd>
TEST_F(StartupManager_SyncPointFG_Test,
       processRemainingFGs_initialMachineStartupReached_DependencyIsNotResolved_NonDependentFGActivation)
{
    EXPECT_CALL(eh, acceptEvent(EV_EH_SET_FG_STATE, CreateFGRequestData({"ApplicationStateFG"}, "Init"))).Times(0);
    EXPECT_CALL(eh, acceptEvent(EV_EH_SET_FG_STATE, CreateFGRequestData({"DefaultFG"}, "Init"))).Times(1);
    EXPECT_CALL(eh, acceptEvent(SM_STARTUP_FINISHED, _)).Times(0);

    EXPECT_EQ(sm.getListOfFGRemainingToStart().size(), 2U);

    sm.test_machineStateStartupReached();

    EXPECT_EQ(sm.getListOfFGRemainingToStart().size(), 1U);

    sm.test_processRemainingFGs();

    EXPECT_EQ(sm.getListOfFGRemainingToStart().size(), 1U);
}

/// <dt>Description</dt><dd>Check processRemainingFGs() when both initial machine startup has been reached and the
/// dependency has been resolved</dd> <dt>Expected result</dt><dd>State requests for all FGs are fired and SM startup is
/// reached</dd>
TEST_F(StartupManager_SyncPointFG_Test,
       processRemainingFGs_initialMachineStartupReached_DependencyIsResolved_AllFGsActivated_StartupReached)
{
    EXPECT_CALL(eh, acceptEvent(EV_EH_SET_FG_STATE, CreateFGRequestData({"DefaultFG"}, "Init"))).Times(1);

    EXPECT_EQ(sm.getListOfFGRemainingToStart().size(), 2U);

    sm.test_machineStateStartupReached();

    EXPECT_EQ(sm.getListOfFGRemainingToStart().size(), 1U);

    sm.getUnresolvedFGSyncPoints().erase(FGSyncPoint{"DefaultFG", FGSyncPoint::SyncPointType::kFGActivated});

    EXPECT_CALL(eh, acceptEvent(EV_EH_SET_FG_STATE, CreateFGRequestData({"ApplicationStateFG"}, "Init"))).Times(1);
    EXPECT_CALL(eh, acceptEvent(SM_STARTUP_FINISHED, _)).Times(1);

    sm.test_processRemainingFGs();

    EXPECT_EQ(sm.getListOfFGRemainingToStart().size(), 0U);
}

/// <dt>Description</dt><dd>Check resolveFGSyncPoint() when both initial machine startup has
/// been reached and the dependency has been resolved</dd> <dt>Expected result</dt><dd>State requests for all FGs are
/// fired and SM startup is reached</dd>
TEST_F(StartupManager_SyncPointFG_Test,
       resolveFGSyncPoint_initialMachineStartupReached_DependencyIsResolved_AllFGsActivated_StartupReached)
{
    EXPECT_CALL(eh, acceptEvent(EV_EH_SET_FG_STATE, CreateFGRequestData({"DefaultFG"}, "Init"))).Times(1);

    EXPECT_EQ(sm.getListOfFGRemainingToStart().size(), 2U);

    sm.test_machineStateStartupReached();

    EXPECT_EQ(sm.getListOfFGRemainingToStart().size(), 1U);

    EXPECT_CALL(eh, acceptEvent(EV_EH_SET_FG_STATE, CreateFGRequestData({"ApplicationStateFG"}, "Init"))).Times(1);
    EXPECT_CALL(eh, acceptEvent(SM_STARTUP_FINISHED, _)).Times(1);
    EXPECT_TRUE(
        sm.getUnresolvedFGSyncPoints().count(FGSyncPoint{"DefaultFG", FGSyncPoint::SyncPointType::kFGActivated}));

    sm.test_resolveFGSyncPoint(FGSyncPoint{"DefaultFG", FGSyncPoint::SyncPointType::kFGActivated});
    sm.test_processRemainingFGs();

    EXPECT_FALSE(
        sm.getUnresolvedFGSyncPoints().count(FGSyncPoint{"DefaultFG", FGSyncPoint::SyncPointType::kFGActivated}));
    EXPECT_EQ(sm.getListOfFGRemainingToStart().size(), 0U);
}

/// <dt>Description</dt><dd>Check handlEvent() with unsupported event when both initial machine startup has been reached
/// and the dependency has been resolved</dd> <dt>Expected result</dt><dd>State request for the ones without dependency
/// is fired and SM startup is not reached</dd>
TEST_F(StartupManager_SyncPointFG_Test,
       handleEvent_UnhandledEvent_initialMachineStartupReached_DependencyIsNotResolved_NonDependentFGActivation)
{
    EXPECT_CALL(eh, acceptEvent(EV_EH_SET_FG_STATE, CreateFGRequestData({"ApplicationStateFG"}, "Init"))).Times(0);
    EXPECT_CALL(eh, acceptEvent(EV_EH_SET_FG_STATE, CreateFGRequestData({"DefaultFG"}, "Init"))).Times(1);
    EXPECT_CALL(eh, acceptEvent(SM_STARTUP_FINISHED, _)).Times(0);

    EXPECT_EQ(sm.getListOfFGRemainingToStart().size(), 2U);

    sm.test_machineStateStartupReached();

    EXPECT_EQ(sm.getListOfFGRemainingToStart().size(), 1U);

    sm.getUnresolvedFGSyncPoints().erase(FGSyncPoint{"DefaultFG", FGSyncPoint::SyncPointType::kFGActivated});

    sm.callHandleEvent(EV_INVALID, "DummyFG");  // do not trigger a processRemainingFGs()

    EXPECT_EQ(sm.getListOfFGRemainingToStart().size(), 1U);
}

/// <dt>Description</dt><dd>Check if activation is possible for an FG if its dependency is set to resolved without
/// calling member functions</dd> <dt>Expected result</dt><dd>Activation is not triggered</dd>
TEST_F(StartupManager_Test, handleEvent_SetFGStateSuccess_ResolveFGSyncPoint)
{
    EXPECT_CALL(eh, acceptEvent(EV_EH_SET_FG_STATE, CreateFGRequestData({"DefaultFG"}, "Init"))).Times(1);
    EXPECT_CALL(eh, acceptEvent(EV_EH_SET_FG_STATE, CreateFGRequestData({"ApplicationStateFG"}, "Init"))).Times(1);
    EXPECT_CALL(eh, acceptEvent(SM_STARTUP_FINISHED, _)).Times(1);

    sm.test_addToFGDatabase(
        FGStartupConfiguration{"ApplicationStateFG",
                               EV_EH_SET_FG_STATE,
                               "Init",
                               {FGSyncPoint{"DefaultFG", FGSyncPoint::SyncPointType::kFGActivated}}});

    sm.test_addToFGDatabase(FGStartupConfiguration{"DefaultFG", EV_EH_SET_FG_STATE, "Init"});

    EXPECT_EQ(sm.getListOfFGRemainingToStart().size(), 2U);

    sm.test_machineStateStartupReached();

    EXPECT_TRUE(sm.test_isMachineStateStartupReached());
    EXPECT_FALSE(sm.getStartUpFinished());
    EXPECT_EQ(sm.getListOfFGRemainingToStart().size(), 1U);
    if (sm.getListOfFGRemainingToStart().size())
    {
        EXPECT_EQ(sm.getListOfFGRemainingToStart().front(),
                  "ApplicationStateFG");  // not activated, still has 1 unresolved dependency
    }
    EXPECT_EQ(sm.getUnresolvedFGSyncPoints().size(), 1U);

    sm.callHandleEvent(EV_FGM_SET_FG_STATE_SUCCESS,
                       std::string("DefaultFG") + FUNCTION_GROUP_STATE_ADD_DELIMITER + "Init");

    EXPECT_EQ(sm.getUnresolvedFGSyncPoints().size(), 0U);
    EXPECT_EQ(sm.getListOfFGRemainingToStart().size(), 0U);
    EXPECT_TRUE(sm.getStartUpFinished());
}

/// <dt>Description</dt><dd>Check if a sync point resolution is possible when state change information for an irrelevant
/// FG is received</dd> <dt>Expected result</dt><dd>Sync point is not resolved</dd>
TEST_F(StartupManager_Test, handleEvent_SetFGStateSuccess_IrrelevantFG_DoNotresolveFGSyncPoint)
{
    EXPECT_CALL(eh, acceptEvent(EV_EH_SET_FG_STATE, CreateFGRequestData({"DefaultFG"}, "Init"))).Times(1);
    EXPECT_CALL(eh, acceptEvent(EV_EH_SET_FG_STATE, CreateFGRequestData({"ApplicationStateFG"}, "Init"))).Times(0);
    EXPECT_CALL(eh, acceptEvent(SM_STARTUP_FINISHED, _)).Times(0);

    sm.test_addToFGDatabase(
        FGStartupConfiguration{"ApplicationStateFG",
                               EV_EH_SET_FG_STATE,
                               "Init",
                               {FGSyncPoint{"DefaultFG", FGSyncPoint::SyncPointType::kFGActivated}}});

    sm.test_addToFGDatabase(FGStartupConfiguration{"DefaultFG", EV_EH_SET_FG_STATE, "Init"});

    EXPECT_EQ(sm.getListOfFGRemainingToStart().size(), 2U);

    sm.test_machineStateStartupReached();

    EXPECT_TRUE(sm.test_isMachineStateStartupReached());
    EXPECT_FALSE(sm.getStartUpFinished());
    EXPECT_EQ(sm.getListOfFGRemainingToStart().size(), 1U);
    if (sm.getListOfFGRemainingToStart().size())
    {
        EXPECT_EQ(sm.getListOfFGRemainingToStart().front(),
                  "ApplicationStateFG");  // not activated, still has 1 unresolved dependency
    }
    EXPECT_EQ(sm.getUnresolvedFGSyncPoints().size(), 1U);

    sm.callHandleEvent(EV_FGM_SET_FG_STATE_SUCCESS,
                       std::string("DummyFG") + FUNCTION_GROUP_STATE_ADD_DELIMITER + "Init");

    EXPECT_EQ(sm.getUnresolvedFGSyncPoints().size(), 1U);
    EXPECT_EQ(sm.getListOfFGRemainingToStart().size(), 1U);
    EXPECT_FALSE(sm.getStartUpFinished());
}

/// <dt>Description</dt><dd>Check if a sync point resolution is possible when the received state change information for
/// it is not what expected</dd> <dt>Expected result</dt><dd>Sync point is not resolved</dd>
TEST_F(StartupManager_Test, handleEvent_SetFGStateSuccess_NotExpectedStateInformation_DoNotresolveFGSyncPoint)
{
    EXPECT_CALL(eh, acceptEvent(EV_EH_SET_FG_STATE, CreateFGRequestData({"DefaultFG"}, "Init"))).Times(1);
    EXPECT_CALL(eh, acceptEvent(EV_EH_SET_FG_STATE, CreateFGRequestData({"ApplicationStateFG"}, "Init"))).Times(0);
    EXPECT_CALL(eh, acceptEvent(SM_STARTUP_FINISHED, _)).Times(0);

    sm.test_addToFGDatabase(
        FGStartupConfiguration{"ApplicationStateFG",
                               EV_EH_SET_FG_STATE,
                               "Init",
                               {FGSyncPoint{"DefaultFG", FGSyncPoint::SyncPointType::kFGActivated}}});

    sm.test_addToFGDatabase(FGStartupConfiguration{"DefaultFG", EV_EH_SET_FG_STATE, "Init"});

    EXPECT_EQ(sm.getListOfFGRemainingToStart().size(), 2U);

    sm.test_machineStateStartupReached();

    EXPECT_TRUE(sm.test_isMachineStateStartupReached());
    EXPECT_FALSE(sm.getStartUpFinished());
    EXPECT_EQ(sm.getListOfFGRemainingToStart().size(), 1U);
    if (sm.getListOfFGRemainingToStart().size())
    {
        EXPECT_EQ(sm.getListOfFGRemainingToStart().front(),
                  "ApplicationStateFG");  // not activated, still has 1 unresolved dependency
    }
    EXPECT_EQ(sm.getUnresolvedFGSyncPoints().size(), 1U);

    sm.callHandleEvent(EV_FGM_SET_FG_STATE_SUCCESS,
                       std::string("DefaultFG") + FUNCTION_GROUP_STATE_ADD_DELIMITER + "Off");

    EXPECT_EQ(sm.getUnresolvedFGSyncPoints().size(), 1U);
    EXPECT_EQ(sm.getListOfFGRemainingToStart().size(), 1U);
    EXPECT_FALSE(sm.getStartUpFinished());
}

/// <dt>Description</dt><dd>Check if sync point resolution is possible when state information is missing in the receive
/// state change event</dd> <dt>Expected result</dt><dd>Sync point is not resolved</dd>
TEST_F(StartupManager_Test, handleEvent_SetFGStateSuccess_NoStateInformation_DoNotresolveFGSyncPoint)
{
    EXPECT_CALL(eh, acceptEvent(EV_EH_SET_FG_STATE, CreateFGRequestData({"DefaultFG"}, "Init"))).Times(1);
    EXPECT_CALL(eh, acceptEvent(EV_EH_SET_FG_STATE, CreateFGRequestData({"ApplicationStateFG"}, "Init"))).Times(0);
    EXPECT_CALL(eh, acceptEvent(SM_STARTUP_FINISHED, _)).Times(0);

    sm.test_addToFGDatabase(
        FGStartupConfiguration{"ApplicationStateFG",
                               EV_EH_SET_FG_STATE,
                               "Init",
                               {FGSyncPoint{"DefaultFG", FGSyncPoint::SyncPointType::kFGActivated}}});

    sm.test_addToFGDatabase(FGStartupConfiguration{"DefaultFG", EV_EH_SET_FG_STATE, "Init"});

    EXPECT_EQ(sm.getListOfFGRemainingToStart().size(), 2U);

    sm.test_machineStateStartupReached();

    EXPECT_TRUE(sm.test_isMachineStateStartupReached());
    EXPECT_FALSE(sm.getStartUpFinished());
    EXPECT_EQ(sm.getListOfFGRemainingToStart().size(), 1U);
    if (sm.getListOfFGRemainingToStart().size())
    {
        EXPECT_EQ(sm.getListOfFGRemainingToStart().front(),
                  "ApplicationStateFG");  // not activated, still has 1 unresolved dependency
    }
    EXPECT_EQ(sm.getUnresolvedFGSyncPoints().size(), 1U);

    sm.callHandleEvent(EV_FGM_SET_FG_STATE_SUCCESS, std::string("DefaultFG"));

    EXPECT_EQ(sm.getUnresolvedFGSyncPoints().size(), 1U);
    EXPECT_EQ(sm.getListOfFGRemainingToStart().size(), 1U);
    EXPECT_FALSE(sm.getStartUpFinished());
}

TEST_F(StartupManager_Test,
       handleEvent__receivedEvent_EV_SH_ALIVE_TOKEN__sendEvent_EV_SH_ALIVE_TOKEN_RESPONSE_withOwnSubsystemName)
{
    EXPECT_CALL(eh, acceptEvent(EV_SH_ALIVE_TOKEN_RESPONSE, sm.getSubsystemName())).Times(1);

    sm.callHandleEvent(EV_SH_ALIVE_TOKEN, "");
}

TEST_F(StartupManager_Test, getSubsystemName_nameIsEqualToTheOnePassedViaConstructor)
{
    EXPECT_STREQ("SM", sm.getSubsystemName().c_str());
}

}  // namespace testing
}  // namespace stm
}  // namespace vrte
}  // namespace bosch
