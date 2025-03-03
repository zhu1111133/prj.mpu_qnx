//====================================================================================
// C O P Y R I G H T
//------------------------------------------------------------------------------------
// © 2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//====================================================================================
/// @file      FGM_SetState_UT.cpp
/// @brief     Unit tests for the FGM SetState method
/// @author    Christopher Schwager
//====================================================================================

#include "../../../deliverables/inc/bosch/vrte/exm/StateClientResult.hpp" // SPONGE

#include "fgm/FuncGroupManager.hpp"
#include "fgm/FuncGroupManagerConfig.hpp"
#include "gtest/gtest.h"
#include "TestMacros.hpp"

#include "function_replacement/Mutex.hpp"

#include "utils/FuncGroupId.hpp"
#include "utils/FuncGroupStateId.hpp"

#include "mocks/Mock_IAppInstanceWorker.hpp"
#include "mocks/Mock_ICriticalError.hpp"
#include "mocks/Mock_IFuncGroupNotificator.hpp"
#include "mocks/Mock_IFuncGroupStaticDataAccessor.hpp"
#include "mocks/Mock_IAppInstPropertiesAccessor.hpp"
#include "mocks/Mock_IFuncGroupUniqueIdTranslator.hpp"

#include "helper/FunctionGroupStaticData.hpp"
#include "helper/FunctionStateStaticData.hpp"

#include <pthread.h>
#include <vector>

namespace
{
/*! AppInstId with an Id of 1 */
exm::AppInstId appWithId_1 = static_cast<exm::AppInstId>(1);
/*! AppInstId with an Id of 3 */
exm::AppInstId appWithId_3 = static_cast<exm::AppInstId>(3);
/*! AppInstId with an Id of 7 */
exm::AppInstId appWithId_7 = static_cast<exm::AppInstId>(7);
/*! AppInstId with an Id of 9 */
exm::AppInstId appWithId_9 = static_cast<exm::AppInstId>(9);
/*! AppInstId with an Id of 255 */
exm::AppInstId appWithId_255 = static_cast<exm::AppInstId>(255);
/*! FuncGroupId with an Id of 1 */
exm::FuncGroupId groupWithId_1 = static_cast<exm::FuncGroupId>(1);
/*! FuncGroupId with an Id of 213 */
exm::FuncGroupId groupWithId_213 = static_cast<exm::FuncGroupId>(213);
/*! FuncGroupStateId with an Id of 3 */
exm::FuncGroupStateId stateWithId_3 = static_cast<exm::FuncGroupStateId>(3);
/*! FuncGroupStateId with an Id of 50 */
exm::FuncGroupStateId stateWithId_50 = static_cast<exm::FuncGroupStateId>(50);
} // namespace

namespace exm
{
namespace testing
{

/// @class    FGM_SetState_UT
/// @brief Fixture for Functional Group Manager SetState unit testing
///
/// @page FGM_SetState_UnitTest
/// @{
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: FGM_SetState_UT
///      :id: TS_UT_FGM_SetState
///      :status: accepted
///      :tags:
///         test_equi_class,
///         no_test_boundary,
///         test_fault_inj
///
///      **Test Environment**
///         The script `ut_setup.py` is used to build the unit tests for Linux and QNX. The same script then copies the built artifacts on a QEMU machine, and calls the script `ut_run.py` to handle the test execution.
///         The build artifacts are the test executables and various dynamic and static libraries.
///         The target image for the Unit tests downloads the required libraries from conan packages.
///
///      **Test Preparation**
///         The Unit Tests are run via the `ut_run.py` script. Once the tests are built, they are copied over to the QEMU machine.
///         Each test is run sequentially due to various system calls which may affect the results if run parallelly. The test script opens a SSH connection to the QEMU machine and runs the test executable.
///         The script collects both the manner in which the test finishes and its output for creating the test reports which will be available as artifacts and also for generating the documentation.
///
///      **Test Scope**
///
///         This test is focusing on Function Group Manager SetState functionality.
///
///      **Test Design**
///
///         Google test with mocked interfaces for FuncGroupManager_GetState and FGM_SetState_UT class.
///
///      **Test Method Rationales**
///
///         The methods do not use the numeric input values, but rather pass them to other functions, or they are not directly included
///         in any mathematical operations or array accesing, so therefore boundary testing is not applicable.
///         The fault injection has been facilitated by calling different methods with wrong input values and / or empty
///         strings / vectors, aswell as using MOCKs for inducing the desired outcome.
///
///      **Test cases**
///
///      .. doxygenpage:: FGM_SetState_TestCases
///         :project: exm_aap_execution_manager
///
/// @endverbatim
/// @}
class FGM_SetState_UT : public ::testing::Test
{
public:
    /*! \brief FGM Set State Test Constructor
     *
     */
    FGM_SetState_UT()
            : staticDataAccessor(),
              appInstanceLauncher(),
              funcGroupNotificator(),
              fgm(staticDataAccessor, appInstanceLauncher, errorReporter),
              appInstanceNotificator(nullptr)
    {
    }

    /*! \brief FGM Set State Test Destructor
     *
     */
    virtual ~FGM_SetState_UT()
    {
        // intentionally left blank
    }

    /*! \brief SetUp Test Fixture
     *
     *  This is called for every test fixture (TEST_F) before the test body execution
     *
     *  \return void
     */
    virtual void SetUp()
    {
        // clear member variables
        fgStaticDataList.clear();
    }

    /*! \brief TearDown Test Fixture
     *
     *  This is called for every test fixture (TEST_F) after the test body execution
     *
     *  \return void
     */
    virtual void TearDown() {}

    /*! \brief Setup SCL mock to expect the start of an AppInstId
     *
     *  \param[in]      appInstId       Application Instance Id
     *
     *  \return void
     */
    void ExpectStartOfAppInstId(const AppInstId& appInstId)
    {
        EXPECT_CALL(appInstanceLauncher, StartAppInst(appInstId, ::testing::NotNull()))
                .Times(1)
                .WillOnce(::testing::DoAll(::testing::SaveArg<1>(&appInstanceNotificator), ::testing::Return(StdReturnType::OK)));
    }

    /*! \brief Setup SCL mock to not expect the start of an AppInstId
     *
     *  \param[in]      appInstId       Application Instance Id
     *
     *  \return void
     */
    void ExpectNoStartOfAppInstId(const AppInstId& appInstId)
    {
        EXPECT_CALL(appInstanceLauncher, StartAppInst(appInstId, ::testing::_)).Times(0);
    }

    /*! \brief Setup SCL mock to expect the stop of an AppInstId
     *
     *  \param[in]      appInstId       Application Instance Id
     *
     *  \return void
     */
    void ExpectStopOfAppInstId(const AppInstId& appInstId)
    {
        EXPECT_CALL(appInstanceLauncher, StopAppInst(appInstId, ::testing::NotNull()))
                .Times(1)
                .WillOnce(::testing::DoAll(::testing::SaveArg<1>(&appInstanceNotificator), ::testing::Return(StdReturnType::OK)));
    }

    /*! \brief Setup SCL mock to not expect the start of an AppInstId
     *
     *  \param[in]      appInstId       Application Instance Id
     *
     *  \return void
     */
    void ExpectNoStopOfAppInstId(const AppInstId& appInstId)
    {
        EXPECT_CALL(appInstanceLauncher, StopAppInst(appInstId, ::testing::_)).Times(0);
    }

    /*! \brief Setup FGC mock to expect no state changes
     *
     *  \return void
     */
    void ExpectNoFuncGroupStateChanges()
    {
        EXPECT_CALL(funcGroupNotificator, FuncGroupStateChanged(::testing::_, ::testing::_)).Times(0);
    }

    /*! \brief Setup SCL mock to expect no start of AppInstIds at all
     *
     *  \return void
     */
    void ExpectNoStopOfAppInstId()
    {
        EXPECT_CALL(appInstanceLauncher, StopAppInst(::testing::_, ::testing::_)).Times(0);
    }

    /*! \brief Setup SCL mock to expect no stop of AppInstIds at all
     *
     *  \return void
     */
    void ExpectNoStartOfAppInstId()
    {
        EXPECT_CALL(appInstanceLauncher, StartAppInst(::testing::_, ::testing::_)).Times(0);
    }

    /*! \brief Setup SCL mock to expect no call to it at all
     *
     *  \return void
     */
    void ExpectNoCallToSCL()
    {
        ExpectNoStartOfAppInstId();
        ExpectNoStopOfAppInstId();
    }

    /*! \brief Setup ErrorReporter mock to expect one call.
     *
     *  \return void
     */
    void ExpectFatalError()
    {
        EXPECT_CALL(errorReporter, report(::testing::_)).Times(1);
    }

    /*! \brief Setup ErrorReporter mock to expect no call.
     *
     *  \return void
     */
    void ExpectNoFatalError()
    {
        EXPECT_CALL(errorReporter, report(::testing::_)).Times(0);
    }

    /*! \brief Verify and clear all mock expectations
     *
     *  \return void
     */
    void VerifyAndClearAllExpectations()
    {
        ::testing::Mock::VerifyAndClearExpectations(&staticDataAccessor);
        ::testing::Mock::VerifyAndClearExpectations(&appInstanceLauncher);
        ::testing::Mock::VerifyAndClearExpectations(&funcGroupNotificator);
        ::testing::Mock::VerifyAndClearExpectations(&errorReporter);
    }

    /*! \brief Setup MFE mock using the fgStaticDataList
     *
     *  \return void
     */
    void SetupFgMock()
    {
        uint32_t i;

        // All calls to the mock shall fail if they are not configured
        ON_CALL(staticDataAccessor, GetListOfAppInstanceIDs(::testing::_, ::testing::_, ::testing::_, ::testing::_, ::testing::_))
                .WillByDefault(::testing::Return(StdReturnType::GENERAL_ERROR));

        for (auto& fgStaticData : fgStaticDataList)
        {
            SetupFunctionGroupOffState(fgStaticData.GetFuncGroupId());

            for (i = 0u; i < fgStaticData.GetNumberOfStates(); i++)
            {
                SetupListOfAppIds(
                        fgStaticData.GetFuncGroupId(),
                        fgStaticData.GetStateIdByIndex(i),
                        fgStaticData.GetAppInstIdsByIndex(i),
                        fgStaticData.GetNumberOfAppInstIdsByIndex(i));
            }

            fgStaticData.FillupAppToGroupList(fglist);
        }

        for (auto& listEntry : fglist)
        {
            SetupListOfFuncGroupIds(listEntry.first, listEntry.second);
        }
    }

    /*! \brief REP Interface Mock */
    Mock_ICriticalError errorReporter;
    /*! \brief MFE Interface Mock */
    ::testing::NiceMock<Mock_IFuncGroupStaticDataAccessor> staticDataAccessor;
    /*! \brief SCL Interface Mock */
    ::testing::NiceMock<Mock_IAppInstanceWorker> appInstanceLauncher;
    /*! \brief FGC Interface Mock */
    ::testing::NiceMock<Mock_IFuncGroupNotificator> funcGroupNotificator;
    /*! \brief MFE Interface Mock */
    ::testing::NiceMock<Mock_IAppInstPropertiesAccessor> appInstancePropertiesAccessor;
    ::testing::NiceMock<exm::testing::Mock_IFuncGroupUniqueIdTranslator> translator;
    /*! \brief Component Under Test */
    FuncGroupManager fgm;
    /*! \brief Pointer to instance of AppInstanceLauncherNotificator */
    IAppInstanceWorkerNotificator* appInstanceNotificator;
    /*! \brief List for Function Group Static Data setup of the MFE Mocks */
    std::vector<FunctionGroupStaticData> fgStaticDataList;

private:
    /*! \brief Setup of the FunctionGroupState OFF
     *
     *  \param[in]      group           Id of the FuncGroup
     *
     *  \return void
     */
    void SetupFunctionGroupOffState(const FuncGroupId& group)
    {
        ON_CALL(staticDataAccessor, GetListOfAppInstanceIDs(group, FuncGroupStateId::OFF, ::testing::_, ::testing::NotNull(), ::testing::_))
                .WillByDefault(::testing::DoAll(::testing::SetArgPointee<3>(0), ::testing::Return(StdReturnType::OK)));
    }

    /*! \brief Setup the AppInstIds of a particular FuncGroupState
     *
     *  \param[in]     group                   Id of the FuncGroup
     *  \param[in]     state                   Id of the FuncGroupState
     *  \param[in]     activeAppInstIds        Pointer to a list of AppInstIds
     *  \param[in]     noOfActiveAppInstIds    Number of AppInstIds in activeAppInstIds
     *
     *  \return void
     */
    void SetupListOfAppIds(
            const FuncGroupId& group,
            const FuncGroupStateId& state,
            const AppInstId* const activeAppInstIds,
            const uint32_t noOfActiveAppInstIds)
    {
        ON_CALL(staticDataAccessor,
                GetListOfAppInstanceIDs(group, state, ::testing::NotNull(), ::testing::NotNull(), ::testing::Ge(noOfActiveAppInstIds)))
                .WillByDefault(::testing::DoAll(
                        ::testing::SetArrayArgument<2>(activeAppInstIds, activeAppInstIds + noOfActiveAppInstIds),
                        ::testing::SetArgPointee<3>(noOfActiveAppInstIds),
                        ::testing::Return(StdReturnType::OK)));
    }

    /*! \brief Setup the list of FuncGroupIds associated with a AppInstId
     *
     *  \param[in]     appInstId           Id of the AppInstId
     *  \param[in]     funcGroupIdList     Vector of FuncGroupIds
     *
     *  \return void
     */
    void SetupListOfFuncGroupIds(const AppInstId& appInstId, std::vector<FuncGroupId>& fgIdlist)
    {
        FuncGroupIds fgIds;
        for (auto& fgId : fgIdlist)
        {
            ASSERT_OK(fgIds.try_push_back(fgId));
        }
        ON_CALL(staticDataAccessor, GetListOfFuncGroupIdsByAppId(appInstId, ::testing::_))
                .WillByDefault(::testing::DoAll(::testing::SetArgReferee<1>(fgIds), ::testing::Return(StdReturnType::OK)));
    }

    /*! \brief Associated list of AppInstIds and FuncGroupIds */
    std::vector<std::pair<AppInstId, std::vector<FuncGroupId>>> fglist;
};

/// @page FGM_SetState_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: SetState Transition from off to another state**
///
/// @endverbatim
/// @}
TEST_F(FGM_SetState_UT, OffToAnotherState)
{
    StdReturnType rv = StdReturnType::GENERAL_ERROR;

    // Mock Setup
    FunctionStateStaticData fsStatic_stateWithId_3(stateWithId_3, {appWithId_1, appWithId_3, appWithId_7});
    FunctionGroupStaticData fgStatic_groupWithId_1(groupWithId_1, {fsStatic_stateWithId_3});
    fgStaticDataList.push_back(fgStatic_groupWithId_1);
    SetupFgMock();

    // Step 1 - Set State

    ExpectStartOfAppInstId(appWithId_1);
    ExpectStartOfAppInstId(appWithId_3);
    ExpectStartOfAppInstId(appWithId_7);
    ExpectNoFuncGroupStateChanges();
    ExpectNoFatalError();
    ExpectNoFatalError();

    rv = fgm.SetState(groupWithId_1, stateWithId_3, funcGroupNotificator);
    ASSERT_EQ(rv, StdReturnType::OK);

    // Step 2 - Notify FGM about application instance status changes

    appInstanceNotificator->AppInstStatusChanged(appWithId_1, AppInstStatus::RUNNING, apl::IProcess::AppTermState::TERM_SUCCESS);
    appInstanceNotificator->AppInstStatusChanged(appWithId_3, AppInstStatus::RUNNING, apl::IProcess::AppTermState::TERM_SUCCESS);
    VerifyAndClearAllExpectations();

    appInstanceNotificator->AppInstStatusChanged(appWithId_7, AppInstStatus::RUNNING, apl::IProcess::AppTermState::TERM_SUCCESS);
}

/// @page FGM_SetState_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: SetState Transition from any to off state**
///
/// @endverbatim
/// @}
TEST_F(FGM_SetState_UT, AnyToOffState)
{
    StdReturnType rv = StdReturnType::GENERAL_ERROR;

    // Mock Setup
    FunctionStateStaticData fsStatic_stateWithId_3(stateWithId_3, {appWithId_1, appWithId_3, appWithId_7});
    FunctionGroupStaticData fgStatic_groupWithId_1(groupWithId_1, {fsStatic_stateWithId_3});
    fgStaticDataList.push_back(fgStatic_groupWithId_1);
    SetupFgMock();

    // Pre - Bring function group into a state

    ExpectStartOfAppInstId(appWithId_1);
    ExpectStartOfAppInstId(appWithId_3);
    ExpectStartOfAppInstId(appWithId_7);
    ExpectNoFatalError();

    rv = fgm.SetState(groupWithId_1, stateWithId_3, funcGroupNotificator);
    ASSERT_EQ(rv, StdReturnType::OK);

    appInstanceNotificator->AppInstStatusChanged(appWithId_1, AppInstStatus::RUNNING, apl::IProcess::AppTermState::TERM_SUCCESS);
    appInstanceNotificator->AppInstStatusChanged(appWithId_3, AppInstStatus::RUNNING, apl::IProcess::AppTermState::TERM_SUCCESS);
    appInstanceNotificator->AppInstStatusChanged(appWithId_7, AppInstStatus::RUNNING, apl::IProcess::AppTermState::TERM_SUCCESS);

    VerifyAndClearAllExpectations();

    // Step 1 - Set State to off

    ExpectStopOfAppInstId(appWithId_1);
    ExpectStopOfAppInstId(appWithId_3);
    ExpectStopOfAppInstId(appWithId_7);
    ExpectNoFuncGroupStateChanges();
    ExpectNoFatalError();

    rv = fgm.SetState(groupWithId_1, FuncGroupStateId::OFF, funcGroupNotificator);
    ASSERT_EQ(rv, StdReturnType::OK);

    appInstanceNotificator->AppInstStatusChanged(appWithId_1, AppInstStatus::TERMINATED, apl::IProcess::AppTermState::TERM_SUCCESS);
    appInstanceNotificator->AppInstStatusChanged(appWithId_3, AppInstStatus::TERMINATED, apl::IProcess::AppTermState::TERM_SUCCESS);

    VerifyAndClearAllExpectations();

    appInstanceNotificator->AppInstStatusChanged(appWithId_7, AppInstStatus::TERMINATED, apl::IProcess::AppTermState::TERM_SUCCESS);
}

/// @page FGM_SetState_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: SetState Transition from any to another state without need to change the AppInstIds**
///
/// @endverbatim
/// @}
TEST_F(FGM_SetState_UT, AnyToOtherStateApplicationSetDoesNotChange)
{
    StdReturnType rv = StdReturnType::GENERAL_ERROR;

    // Mock Setup
    FunctionStateStaticData fsStatic_stateWithId_3(stateWithId_3, {appWithId_1, appWithId_3, appWithId_7});
    FunctionStateStaticData fsStatic_stateWithId_50(stateWithId_50, {appWithId_1, appWithId_3, appWithId_7});

    FunctionGroupStaticData fgStatic_groupWithId_1(groupWithId_1, {fsStatic_stateWithId_3, fsStatic_stateWithId_50});
    fgStaticDataList.push_back(fgStatic_groupWithId_1);
    SetupFgMock();

    // Pre - Bring function group into a state

    ExpectStartOfAppInstId(appWithId_1);
    ExpectStartOfAppInstId(appWithId_3);
    ExpectStartOfAppInstId(appWithId_7);
    ExpectNoFatalError();

    rv = fgm.SetState(groupWithId_1, stateWithId_3, funcGroupNotificator);
    ASSERT_EQ(rv, StdReturnType::OK);

    appInstanceNotificator->AppInstStatusChanged(appWithId_1, AppInstStatus::RUNNING, apl::IProcess::AppTermState::TERM_SUCCESS);
    appInstanceNotificator->AppInstStatusChanged(appWithId_3, AppInstStatus::RUNNING, apl::IProcess::AppTermState::TERM_SUCCESS);
    appInstanceNotificator->AppInstStatusChanged(appWithId_7, AppInstStatus::RUNNING, apl::IProcess::AppTermState::TERM_SUCCESS);

    VerifyAndClearAllExpectations();

    // Step 1 - Switch to another state

    ExpectNoCallToSCL();
    ExpectNoFatalError();

    rv = fgm.SetState(groupWithId_1, stateWithId_50, funcGroupNotificator);
    ASSERT_EQ(rv, StdReturnType::OK);
}

/// @page FGM_SetState_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: SetState Transition from any to another state with need to start additional AppInstIds**
///
/// @endverbatim
/// @}
TEST_F(FGM_SetState_UT, AnyToOtherStateSomeAdditionalAppStarted)
{
    StdReturnType rv = StdReturnType::GENERAL_ERROR;

    // Mock Setup
    FunctionStateStaticData fsStatic_stateWithId_3(stateWithId_3, {appWithId_1, appWithId_3, appWithId_7});
    FunctionStateStaticData fsStatic_stateWithId_50(stateWithId_50, {appWithId_1, appWithId_3, appWithId_7, appWithId_255});

    FunctionGroupStaticData fgStatic_groupWithId_1(groupWithId_1, {fsStatic_stateWithId_3, fsStatic_stateWithId_50});
    fgStaticDataList.push_back(fgStatic_groupWithId_1);
    SetupFgMock();

    // Pre - Bring function group into a state

    ExpectStartOfAppInstId(appWithId_1);
    ExpectStartOfAppInstId(appWithId_3);
    ExpectStartOfAppInstId(appWithId_7);
    ExpectNoFatalError();

    rv = fgm.SetState(groupWithId_1, stateWithId_3, funcGroupNotificator);
    ASSERT_EQ(rv, StdReturnType::OK);

    appInstanceNotificator->AppInstStatusChanged(appWithId_1, AppInstStatus::RUNNING, apl::IProcess::AppTermState::TERM_SUCCESS);
    appInstanceNotificator->AppInstStatusChanged(appWithId_3, AppInstStatus::RUNNING, apl::IProcess::AppTermState::TERM_SUCCESS);
    appInstanceNotificator->AppInstStatusChanged(appWithId_7, AppInstStatus::RUNNING, apl::IProcess::AppTermState::TERM_SUCCESS);

    VerifyAndClearAllExpectations();

    // Step 1 - Switch to another state

    ExpectStartOfAppInstId(appWithId_255);
    ExpectNoFatalError();

    rv = fgm.SetState(groupWithId_1, stateWithId_50, funcGroupNotificator);
    ASSERT_EQ(rv, StdReturnType::OK);

    appInstanceNotificator->AppInstStatusChanged(appWithId_255, AppInstStatus::RUNNING, apl::IProcess::AppTermState::TERM_SUCCESS);
}

/// @page FGM_SetState_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: SetState Transition from any to another state with need to stop some AppInstIds**
///
/// @endverbatim
/// @}
TEST_F(FGM_SetState_UT, AnyToOtherStateSomeAppStopped)
{
    StdReturnType rv = StdReturnType::GENERAL_ERROR;

    // Mock Setup
    FunctionStateStaticData fsStatic_stateWithId_3(stateWithId_3, {appWithId_1, appWithId_3, appWithId_7});
    FunctionStateStaticData fsStatic_stateWithId_50(stateWithId_50, {appWithId_1, appWithId_3});

    FunctionGroupStaticData fgStatic_groupWithId_1(groupWithId_1, {fsStatic_stateWithId_3, fsStatic_stateWithId_50});
    fgStaticDataList.push_back(fgStatic_groupWithId_1);
    SetupFgMock();

    // Pre - Bring function group into a state

    ExpectStartOfAppInstId(appWithId_1);
    ExpectStartOfAppInstId(appWithId_3);
    ExpectStartOfAppInstId(appWithId_7);
    ExpectNoFatalError();

    rv = fgm.SetState(groupWithId_1, stateWithId_3, funcGroupNotificator);
    ASSERT_EQ(rv, StdReturnType::OK);

    appInstanceNotificator->AppInstStatusChanged(appWithId_1, AppInstStatus::RUNNING, apl::IProcess::AppTermState::TERM_SUCCESS);
    appInstanceNotificator->AppInstStatusChanged(appWithId_3, AppInstStatus::RUNNING, apl::IProcess::AppTermState::TERM_SUCCESS);
    appInstanceNotificator->AppInstStatusChanged(appWithId_7, AppInstStatus::RUNNING, apl::IProcess::AppTermState::TERM_SUCCESS);

    VerifyAndClearAllExpectations();

    // Step 1 - Switch to another state

    ExpectStopOfAppInstId(appWithId_7);
    ExpectNoFatalError();

    rv = fgm.SetState(groupWithId_1, stateWithId_50, funcGroupNotificator);
    ASSERT_EQ(rv, StdReturnType::OK);

    appInstanceNotificator->AppInstStatusChanged(appWithId_7, AppInstStatus::TERMINATED, apl::IProcess::AppTermState::TERM_SUCCESS);
}

/// @page FGM_SetState_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: SetState Second FunctionGroup shares the complete running AppInstIds**
///
/// @endverbatim
/// @}
TEST_F(FGM_SetState_UT, AllAppsSharedByFuncGroups)
{
    StdReturnType rv = StdReturnType::GENERAL_ERROR;

    // Mock Setup
    FunctionStateStaticData fsStatic_stateWithId_3(stateWithId_3, {appWithId_1, appWithId_3, appWithId_7});
    FunctionStateStaticData fsStatic_stateWithId_50(stateWithId_50, {appWithId_1, appWithId_3, appWithId_7});

    FunctionGroupStaticData fgStatic_groupWithId_1(groupWithId_1, {fsStatic_stateWithId_3});
    FunctionGroupStaticData fgStatic_groupWithId_213(groupWithId_213, {fsStatic_stateWithId_50});

    fgStaticDataList.push_back(fgStatic_groupWithId_1);
    fgStaticDataList.push_back(fgStatic_groupWithId_213);
    SetupFgMock();

    // Pre - Bring function group into a state

    ExpectStartOfAppInstId(appWithId_1);
    ExpectStartOfAppInstId(appWithId_3);
    ExpectStartOfAppInstId(appWithId_7);
    ExpectNoFatalError();

    rv = fgm.SetState(groupWithId_1, stateWithId_3, funcGroupNotificator);
    ASSERT_EQ(rv, StdReturnType::OK);

    appInstanceNotificator->AppInstStatusChanged(appWithId_1, AppInstStatus::RUNNING, apl::IProcess::AppTermState::TERM_SUCCESS);
    appInstanceNotificator->AppInstStatusChanged(appWithId_3, AppInstStatus::RUNNING, apl::IProcess::AppTermState::TERM_SUCCESS);
    appInstanceNotificator->AppInstStatusChanged(appWithId_7, AppInstStatus::RUNNING, apl::IProcess::AppTermState::TERM_SUCCESS);

    VerifyAndClearAllExpectations();

    // Step 1 - Bring another func group into a state which 100% share the AppInstances

    ExpectNoCallToSCL();
    ExpectNoFatalError();

    rv = fgm.SetState(groupWithId_213, stateWithId_50, funcGroupNotificator);
    ASSERT_EQ(rv, StdReturnType::OK);

    VerifyAndClearAllExpectations();

    // Step 2 - Turn the group off again

    ExpectNoCallToSCL();
    ExpectNoFatalError();

    rv = fgm.SetState(groupWithId_213, FuncGroupStateId::OFF, funcGroupNotificator);
    ASSERT_EQ(rv, StdReturnType::OK);
}

/// @page FGM_SetState_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: SetState Second FunctionGroup shared some AppInstIds**
///
/// @endverbatim
/// @}
TEST_F(FGM_SetState_UT, SomeAppsSharedByFuncGroups)
{
    StdReturnType rv = StdReturnType::GENERAL_ERROR;

    // Mock Setup
    FunctionStateStaticData fsStatic_stateWithId_3(stateWithId_3, {appWithId_1, appWithId_3, appWithId_7});
    FunctionStateStaticData fsStatic_stateWithId_50(stateWithId_50, {appWithId_3, appWithId_9});

    FunctionGroupStaticData fgStatic_groupWithId_1(groupWithId_1, {fsStatic_stateWithId_3});
    FunctionGroupStaticData fgStatic_groupWithId_213(groupWithId_213, {fsStatic_stateWithId_50});

    fgStaticDataList.push_back(fgStatic_groupWithId_1);
    fgStaticDataList.push_back(fgStatic_groupWithId_213);
    SetupFgMock();

    // Pre - Bring function group into a state

    ExpectStartOfAppInstId(appWithId_1);
    ExpectStartOfAppInstId(appWithId_3);
    ExpectStartOfAppInstId(appWithId_7);
    ExpectNoFatalError();

    rv = fgm.SetState(groupWithId_1, stateWithId_3, funcGroupNotificator);
    ASSERT_EQ(rv, StdReturnType::OK);

    appInstanceNotificator->AppInstStatusChanged(appWithId_1, AppInstStatus::RUNNING, apl::IProcess::AppTermState::TERM_SUCCESS);
    appInstanceNotificator->AppInstStatusChanged(appWithId_3, AppInstStatus::RUNNING, apl::IProcess::AppTermState::TERM_SUCCESS);
    appInstanceNotificator->AppInstStatusChanged(appWithId_7, AppInstStatus::RUNNING, apl::IProcess::AppTermState::TERM_SUCCESS);

    VerifyAndClearAllExpectations();

    // Step 1 - Bring another func group into a state which partly shares the AppInstances

    ExpectNoStartOfAppInstId(appWithId_3);
    ExpectStartOfAppInstId(appWithId_9);
    ExpectNoStopOfAppInstId();
    ExpectNoFatalError();

    rv = fgm.SetState(groupWithId_213, stateWithId_50, funcGroupNotificator);
    ASSERT_EQ(rv, StdReturnType::OK);

    appInstanceNotificator->AppInstStatusChanged(appWithId_9, AppInstStatus::RUNNING, apl::IProcess::AppTermState::TERM_SUCCESS);

    VerifyAndClearAllExpectations();

    // Step 2 - Turn the group off again

    ExpectStopOfAppInstId(appWithId_9);
    ExpectNoStopOfAppInstId(appWithId_3);
    ExpectNoStartOfAppInstId();
    ExpectNoFatalError();

    rv = fgm.SetState(groupWithId_213, FuncGroupStateId::OFF, funcGroupNotificator);
    ASSERT_EQ(rv, StdReturnType::OK);

    appInstanceNotificator->AppInstStatusChanged(appWithId_9, AppInstStatus::TERMINATED, apl::IProcess::AppTermState::TERM_SUCCESS);
}

/// @page FGM_SetState_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: SetState Call API using invalid arguments**
///
/// @endverbatim
/// @}
TEST_F(FGM_SetState_UT, InvalidArguments)
{
    StdReturnType rv = StdReturnType::GENERAL_ERROR;

    // Mock Setup
    FunctionStateStaticData fsStatic_stateWithId_3(stateWithId_3, {appWithId_1, appWithId_3, appWithId_7});
    FunctionGroupStaticData fgStatic_groupWithId_1(groupWithId_1, {fsStatic_stateWithId_3});
    fgStaticDataList.push_back(fgStatic_groupWithId_1);
    SetupFgMock();

    // Step 1 - Invalid Function Group Id
    ExpectNoFatalError();

    rv = fgm.SetState(groupWithId_213, stateWithId_3, funcGroupNotificator);
    ASSERT_NE(rv, StdReturnType::OK);
    ExpectNoFatalError();

    rv = fgm.SetState(FuncGroupId::INVALID, stateWithId_3, funcGroupNotificator);
    ASSERT_NE(rv, StdReturnType::OK);

    VerifyAndClearAllExpectations();

    // Step 2 - Invalid state
    ExpectNoFatalError();

    rv = fgm.SetState(groupWithId_213, stateWithId_3, funcGroupNotificator);
    ASSERT_NE(rv, StdReturnType::OK);
    ExpectNoFatalError();

    rv = fgm.SetState(groupWithId_213, FuncGroupStateId::INVALID, funcGroupNotificator);
    ASSERT_NE(rv, StdReturnType::OK);
    ExpectNoFatalError();

    rv = fgm.SetState(groupWithId_213, FuncGroupStateId::ERROR, funcGroupNotificator);
    ASSERT_NE(rv, StdReturnType::OK);
    ExpectNoFatalError();

    rv = fgm.SetState(groupWithId_213, FuncGroupStateId::CANCELED, funcGroupNotificator);
    ASSERT_NE(rv, StdReturnType::OK);

    VerifyAndClearAllExpectations();
}

/// @page FGM_SetState_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: SetState Transition from InTransition to another state without need to change the AppInstIds**
///
/// @endverbatim
/// @}
TEST_F(FGM_SetState_UT, SetNewStateDuringTransitionWithoutNeedToChangeAppSet)
{
    StdReturnType rv = StdReturnType::GENERAL_ERROR;

    // Mock Setup
    FunctionStateStaticData fsStatic_stateWithId_3(stateWithId_3, {appWithId_1, appWithId_3, appWithId_7});
    FunctionStateStaticData fsStatic_stateWithId_50(stateWithId_50, {appWithId_1, appWithId_3, appWithId_7});

    FunctionGroupStaticData fgStatic_groupWithId_1(groupWithId_1, {fsStatic_stateWithId_3, fsStatic_stateWithId_50});
    fgStaticDataList.push_back(fgStatic_groupWithId_1);
    SetupFgMock();

    // Pre - Bring function group into transition

    ExpectStartOfAppInstId(appWithId_1);
    ExpectStartOfAppInstId(appWithId_3);
    ExpectStartOfAppInstId(appWithId_7);
    ExpectNoFatalError();

    rv = fgm.SetState(groupWithId_1, stateWithId_3, funcGroupNotificator);
    ASSERT_EQ(rv, StdReturnType::OK);

    VerifyAndClearAllExpectations();

    // Step 1 - Switch to another state
    ExpectNoCallToSCL();
    ExpectNoFatalError();

    rv = fgm.SetState(groupWithId_1, stateWithId_50, funcGroupNotificator);
    ASSERT_EQ(rv, StdReturnType::OK);

    appInstanceNotificator->AppInstStatusChanged(appWithId_1, AppInstStatus::RUNNING, apl::IProcess::AppTermState::TERM_SUCCESS);
    appInstanceNotificator->AppInstStatusChanged(appWithId_3, AppInstStatus::RUNNING, apl::IProcess::AppTermState::TERM_SUCCESS);
    appInstanceNotificator->AppInstStatusChanged(appWithId_7, AppInstStatus::RUNNING, apl::IProcess::AppTermState::TERM_SUCCESS);
}

/// @page FGM_SetState_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: SetState Transition from InTransition to another state with need to change the AppInstIds**
///
/// @endverbatim
/// @}
TEST_F(FGM_SetState_UT, SetNewStateDuringTransitionWithNeedToChangeAppSet)
{
    StdReturnType rv = StdReturnType::GENERAL_ERROR;

    // Mock Setup
    FunctionStateStaticData fsStatic_stateWithId_3(stateWithId_3, {appWithId_1, appWithId_3, appWithId_7});
    FunctionStateStaticData fsStatic_stateWithId_50(stateWithId_50, {appWithId_1, appWithId_3, appWithId_9});

    FunctionGroupStaticData fgStatic_groupWithId_1(groupWithId_1, {fsStatic_stateWithId_3, fsStatic_stateWithId_50});
    fgStaticDataList.push_back(fgStatic_groupWithId_1);
    SetupFgMock();

    // Pre - Bring function group into transition

    ExpectStartOfAppInstId(appWithId_1);
    ExpectStartOfAppInstId(appWithId_3);
    ExpectStartOfAppInstId(appWithId_7);
    ExpectNoFatalError();

    rv = fgm.SetState(groupWithId_1, stateWithId_3, funcGroupNotificator);
    ASSERT_EQ(rv, StdReturnType::OK);

    VerifyAndClearAllExpectations();

    // Step 1 - Switch to another state
    ExpectStartOfAppInstId(appWithId_9);
    ExpectStopOfAppInstId(appWithId_7);
    ExpectNoFatalError();

    rv = fgm.SetState(groupWithId_1, stateWithId_50, funcGroupNotificator);
    ASSERT_EQ(rv, StdReturnType::OK);

    appInstanceNotificator->AppInstStatusChanged(appWithId_1, AppInstStatus::RUNNING, apl::IProcess::AppTermState::TERM_SUCCESS);
    appInstanceNotificator->AppInstStatusChanged(appWithId_3, AppInstStatus::RUNNING, apl::IProcess::AppTermState::TERM_SUCCESS);
    appInstanceNotificator->AppInstStatusChanged(appWithId_7, AppInstStatus::CANCELLED, apl::IProcess::AppTermState::TERM_SUCCESS);
    appInstanceNotificator->AppInstStatusChanged(appWithId_7, AppInstStatus::TERMINATED, apl::IProcess::AppTermState::TERM_SUCCESS);
    appInstanceNotificator->AppInstStatusChanged(appWithId_9, AppInstStatus::RUNNING, apl::IProcess::AppTermState::TERM_SUCCESS);
}

/// @page FGM_SetState_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: SetState Transition from InTransition to same state**
///
/// @endverbatim
/// @}
TEST_F(FGM_SetState_UT, SetSameStateDuringTransition)
{
    StdReturnType rv = StdReturnType::GENERAL_ERROR;

    // Mock Setup
    FunctionStateStaticData fsStatic_stateWithId_3(stateWithId_3, {appWithId_1, appWithId_3, appWithId_7});

    FunctionGroupStaticData fgStatic_groupWithId_1(groupWithId_1, {fsStatic_stateWithId_3});
    fgStaticDataList.push_back(fgStatic_groupWithId_1);
    SetupFgMock();

    // Pre - Bring function group into transition

    ExpectStartOfAppInstId(appWithId_1);
    ExpectStartOfAppInstId(appWithId_3);
    ExpectStartOfAppInstId(appWithId_7);
    ExpectNoFatalError();

    rv = fgm.SetState(groupWithId_1, stateWithId_3, funcGroupNotificator);
    ASSERT_EQ(rv, StdReturnType::OK);

    appInstanceNotificator->AppInstStatusChanged(appWithId_1, AppInstStatus::RUNNING, apl::IProcess::AppTermState::TERM_SUCCESS);
    appInstanceNotificator->AppInstStatusChanged(appWithId_3, AppInstStatus::RUNNING, apl::IProcess::AppTermState::TERM_SUCCESS);

    VerifyAndClearAllExpectations();

    // Step 1 - Switch to same state

    ExpectNoCallToSCL();
    ExpectNoFatalError();

    rv = fgm.SetState(groupWithId_1, stateWithId_3, funcGroupNotificator);
    ASSERT_NE(rv, StdReturnType::OK);

    appInstanceNotificator->AppInstStatusChanged(appWithId_7, AppInstStatus::RUNNING, apl::IProcess::AppTermState::TERM_SUCCESS);
}

/// @page FGM_SetState_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: SetState No transition while already in state**
///
/// @endverbatim
/// @}
TEST_F(FGM_SetState_UT, SetSameState)
{
    StdReturnType rv = StdReturnType::GENERAL_ERROR;

    // Mock Setup
    FunctionStateStaticData fsStatic_stateWithId_3(stateWithId_3, {appWithId_1, appWithId_3, appWithId_7});

    FunctionGroupStaticData fgStatic_groupWithId_1(groupWithId_1, {fsStatic_stateWithId_3});
    fgStaticDataList.push_back(fgStatic_groupWithId_1);
    SetupFgMock();

    // Pre - Bring function group into the state
    ExpectStartOfAppInstId(appWithId_1);
    ExpectStartOfAppInstId(appWithId_3);
    ExpectStartOfAppInstId(appWithId_7);
    ExpectNoFatalError();

    rv = fgm.SetState(groupWithId_1, stateWithId_3, funcGroupNotificator);
    ASSERT_EQ(rv, StdReturnType::OK);

    appInstanceNotificator->AppInstStatusChanged(appWithId_1, AppInstStatus::RUNNING, apl::IProcess::AppTermState::TERM_SUCCESS);
    appInstanceNotificator->AppInstStatusChanged(appWithId_3, AppInstStatus::RUNNING, apl::IProcess::AppTermState::TERM_SUCCESS);
    appInstanceNotificator->AppInstStatusChanged(appWithId_7, AppInstStatus::RUNNING, apl::IProcess::AppTermState::TERM_SUCCESS);

    VerifyAndClearAllExpectations();

    // Step 1 - Switch to same state

    ExpectNoCallToSCL();
    ExpectNoFatalError();

    rv = fgm.SetState(groupWithId_1, stateWithId_3, funcGroupNotificator);
    ASSERT_EQ(rv, StdReturnType::OK);
}

/// @page FGM_SetState_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: SetState Correct order of starting and stopping**
///
/// @endverbatim
/// @}
TEST_F(FGM_SetState_UT, AppsNotStartedBeforeAllStopped)
{
    StdReturnType rv = StdReturnType::GENERAL_ERROR;

    // Mock Setup
    FunctionStateStaticData fsStatic_stateWithId_3(stateWithId_3, {appWithId_1, appWithId_3, appWithId_7});
    FunctionStateStaticData fsStatic_stateWithId_50(stateWithId_50, {appWithId_1, appWithId_3, appWithId_9});

    FunctionGroupStaticData fgStatic_groupWithId_1(groupWithId_1, {fsStatic_stateWithId_3, fsStatic_stateWithId_50});

    fgStaticDataList.push_back(fgStatic_groupWithId_1);
    SetupFgMock();

    // Pre - Bring function group into a state

    ExpectStartOfAppInstId(appWithId_1);
    ExpectStartOfAppInstId(appWithId_3);
    ExpectStartOfAppInstId(appWithId_7);
    ExpectNoFatalError();

    rv = fgm.SetState(groupWithId_1, stateWithId_3, funcGroupNotificator);
    ASSERT_EQ(rv, StdReturnType::OK);

    appInstanceNotificator->AppInstStatusChanged(appWithId_1, AppInstStatus::RUNNING, apl::IProcess::AppTermState::TERM_SUCCESS);
    appInstanceNotificator->AppInstStatusChanged(appWithId_3, AppInstStatus::RUNNING, apl::IProcess::AppTermState::TERM_SUCCESS);
    appInstanceNotificator->AppInstStatusChanged(appWithId_7, AppInstStatus::RUNNING, apl::IProcess::AppTermState::TERM_SUCCESS);

    VerifyAndClearAllExpectations();

    // Step 1 - Change the state and expect that the apps are first stopped

    ExpectNoStartOfAppInstId();
    ExpectStopOfAppInstId(appWithId_7);
    ExpectNoFuncGroupStateChanges();
    ExpectNoFatalError();

    rv = fgm.SetState(groupWithId_1, stateWithId_50, funcGroupNotificator);
    ASSERT_EQ(rv, StdReturnType::OK);

    VerifyAndClearAllExpectations();

    // Step 2 - Notify the status change and expect the start

    ExpectNoStopOfAppInstId();
    ExpectStartOfAppInstId(appWithId_9);
    ExpectNoFuncGroupStateChanges();

    appInstanceNotificator->AppInstStatusChanged(appWithId_7, AppInstStatus::TERMINATED, apl::IProcess::AppTermState::TERM_SUCCESS);

    VerifyAndClearAllExpectations();

    // Step 3 - Finalize state change

    appInstanceNotificator->AppInstStatusChanged(appWithId_9, AppInstStatus::RUNNING, apl::IProcess::AppTermState::TERM_SUCCESS);
}

/// @page FGM_SetState_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: SetState Boundary test for supported FuncGroups**
///
/// @endverbatim
/// @}
TEST_F(FGM_SetState_UT, BoundarySupportedFuncGroups)
{
    StdReturnType rv = StdReturnType::GENERAL_ERROR;
    uint32_t i;
    uint32_t noOfSupportedFuncGroups = fgm::config::noOfSupportedFunctionGroups;

    FunctionStateStaticData fsStatic_stateWithId_3(stateWithId_3, {appWithId_1});

    FunctionStateStaticData fsStatic_stateWithId_50(stateWithId_50, {appWithId_3});

    // Mock Setup
    for (i = 0u; i < noOfSupportedFuncGroups; i++)
    {
        FunctionGroupStaticData fgStatic_groupWithId(static_cast<FuncGroupId>(i + 1), {fsStatic_stateWithId_3});
        fgStaticDataList.push_back(fgStatic_groupWithId);
    }
    FunctionGroupStaticData fgStatic_groupWithId_TooMuch(static_cast<FuncGroupId>(i + 1), {fsStatic_stateWithId_50});
    fgStaticDataList.push_back(fgStatic_groupWithId_TooMuch);
    SetupFgMock();

    // Step 1 - Bring maximum supported number of funcGroups into a state
    ExpectStartOfAppInstId(appWithId_1);
    ExpectNoFatalError();

    rv = fgm.SetState(groupWithId_1, stateWithId_3, funcGroupNotificator);
    ASSERT_EQ(rv, StdReturnType::OK);

    appInstanceNotificator->AppInstStatusChanged(appWithId_1, AppInstStatus::RUNNING, apl::IProcess::AppTermState::TERM_SUCCESS);

    VerifyAndClearAllExpectations();

    for (i = 1u; i < noOfSupportedFuncGroups; i++)
    {
        rv = fgm.SetState(static_cast<FuncGroupId>(i + 1), stateWithId_3, funcGroupNotificator);
        ASSERT_EQ(rv, StdReturnType::OK);
        VerifyAndClearAllExpectations();
    }

    // Step 2 - Try to set the state of an additional funcGroup
    ExpectNoFuncGroupStateChanges();
    ExpectNoFatalError();

    rv = fgm.SetState(static_cast<FuncGroupId>(i + 1), stateWithId_50, funcGroupNotificator);
    ASSERT_NE(rv, StdReturnType::OK);
    VerifyAndClearAllExpectations();
}

/// @page FGM_SetState_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: SetState Transition from off to another state fails**
///
/// @endverbatim
/// @}
TEST_F(FGM_SetState_UT, SetStateFailsErrorFromApl)
{
    StdReturnType rv = StdReturnType::GENERAL_ERROR;

    // Mock Setup
    FunctionStateStaticData fsStatic_stateWithId_3(stateWithId_3, {appWithId_1, appWithId_3, appWithId_7});
    FunctionGroupStaticData fgStatic_groupWithId_1(groupWithId_1, {fsStatic_stateWithId_3});
    fgStaticDataList.push_back(fgStatic_groupWithId_1);
    SetupFgMock();

    // Pre - Set State
    ExpectStartOfAppInstId(appWithId_1);
    ExpectStartOfAppInstId(appWithId_3);
    ExpectStartOfAppInstId(appWithId_7);
    ExpectNoFuncGroupStateChanges();
    ExpectNoFatalError();

    rv = fgm.SetState(groupWithId_1, stateWithId_3, funcGroupNotificator);
    ASSERT_EQ(rv, StdReturnType::OK);

    // Step 1 - Notify FGM about application instance status changes to error
    ExpectNoFuncGroupStateChanges();

    appInstanceNotificator->AppInstStatusChanged(appWithId_1, AppInstStatus::RUNNING, apl::IProcess::AppTermState::TERM_SUCCESS);
    VerifyAndClearAllExpectations();

    appInstanceNotificator->AppInstStatusChanged(appWithId_3, AppInstStatus::ERROR, apl::IProcess::AppTermState::TERM_FAILURE);

    VerifyAndClearAllExpectations();

    // Step 2 - Recover from the error state by retry
    ExpectStartOfAppInstId(appWithId_3);
    ExpectNoFuncGroupStateChanges();
    ExpectNoFatalError();

    rv = fgm.SetState(groupWithId_1, stateWithId_3, funcGroupNotificator);
    ASSERT_EQ(rv, StdReturnType::OK);

    appInstanceNotificator->AppInstStatusChanged(appWithId_3, AppInstStatus::RUNNING, apl::IProcess::AppTermState::TERM_SUCCESS);

    VerifyAndClearAllExpectations();

    appInstanceNotificator->AppInstStatusChanged(appWithId_7, AppInstStatus::RUNNING, apl::IProcess::AppTermState::TERM_SUCCESS);
}

/// @page FGM_SetState_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: SetState Transition with successful SetAppPropertiesAccessor**
///
/// @endverbatim
/// @}
TEST_F(FGM_SetState_UT, Successful_SetAppPropertiesAccessor) // OK run
{
    StdReturnType rv = StdReturnType::GENERAL_ERROR;

    // Mock Setup
    FunctionStateStaticData fsStatic_stateWithId_3(stateWithId_3, {appWithId_1, appWithId_3, appWithId_7});
    FunctionGroupStaticData fgStatic_groupWithId_1(groupWithId_1, {fsStatic_stateWithId_3});
    fgStaticDataList.push_back(fgStatic_groupWithId_1);
    SetupFgMock();

    // Pre - Set State
    ExpectStartOfAppInstId(appWithId_1);
    ExpectStartOfAppInstId(appWithId_3);
    ExpectStartOfAppInstId(appWithId_7);
    ExpectNoFuncGroupStateChanges();
    ExpectNoFatalError();

    rv = fgm.SetAppPropertiesAccessor(appInstancePropertiesAccessor, groupWithId_1, translator);
    ASSERT_EQ(rv, StdReturnType::OK);

    rv = fgm.SetState(groupWithId_1, stateWithId_3, funcGroupNotificator);
    ASSERT_EQ(rv, StdReturnType::OK);
}

/// @page FGM_SetState_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: SetState Transition with failed SetAppPropertiesAccessor**
///
/// @endverbatim
/// @}
TEST_F(FGM_SetState_UT, SetAppPropertiesAccessor_Failed)
{

    // Mock Setup
    FunctionStateStaticData fsStatic_stateWithId_3(stateWithId_3, {appWithId_1, appWithId_3, appWithId_7});
    FunctionGroupStaticData fgStatic_groupWithId_1(groupWithId_1, {fsStatic_stateWithId_3});
    fgStaticDataList.push_back(fgStatic_groupWithId_1);
    SetupFgMock();

    FailLockingIn(1);

    EXPECT_ERR(fgm.SetAppPropertiesAccessor(appInstancePropertiesAccessor, groupWithId_1, translator));

    EXPECT_ERR(fgm.SetState(groupWithId_1, stateWithId_3, funcGroupNotificator));
}

/// @page FGM_SetState_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Successful SetAppPropertiesAccessor For InvalidID**
///
/// @endverbatim
/// @}
TEST_F(FGM_SetState_UT, SuccessfulForInvalidID_SetAppPropertiesAccessor)
{
    StdReturnType rv = StdReturnType::GENERAL_ERROR;

    EXPECT_CALL(translator, GetFuncGroup(::testing::_, ::testing::_))
            .Times(1)
            .WillOnce(::testing::Return(StdReturnType::INVALID_ARGUMENTS));
    rv = fgm.SetAppPropertiesAccessor(appInstancePropertiesAccessor, FuncGroupId::INVALID, translator);
    ASSERT_EQ(rv, StdReturnType::OK);
}

// TODO: Uncomment this test once fix is available for Problem WI 545520
//
// I can find no mention in Azure of WI 545520.
// Here is the state of the test if run in April 2023.
//
// [ RUN      ] FGM_SetState_UT.SetStateFailsErrorFromAplAndThenSetStateOff
// /_ws/tests/VRTE_UT/fgm_UT/FGM_SetState_UT.cpp:192: Failure
// Actual function call count doesn't match EXPECT_CALL(funcGroupNotificator, FuncGroupStateChanged(group, state))...
//          Expected: to be called once
//            Actual: never called - unsatisfied and active
// /_ws/tests/VRTE_UT/fgm_UT/FGM_SetState_UT.cpp:163: Failure
// Actual function call count doesn't match EXPECT_CALL(appInstanceLauncher, StopAppInst(appInstId, ::testing::NotNull()))...
//          Expected: to be called once
//            Actual: never called - unsatisfied and active
// /_ws/tests/VRTE_UT/fgm_UT/FGM_SetState_UT.cpp:163: Failure
// Actual function call count doesn't match EXPECT_CALL(appInstanceLauncher, StopAppInst(appInstId, ::testing::NotNull()))...
//          Expected: to be called once
//            Actual: never called - unsatisfied and active
// /_ws/tests/VRTE_UT/fgm_UT/FGM_SetState_UT.cpp:163: Failure
// Actual function call count doesn't match EXPECT_CALL(appInstanceLauncher, StopAppInst(appInstId, ::testing::NotNull()))...
//          Expected: to be called once
//            Actual: never called - unsatisfied and active
// [  FAILED  ] FGM_SetState_UT.SetStateFailsErrorFromAplAndThenSetStateOff (3 ms)

/// @page FGM_SetState_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: SetState Transition from off to another state**
///
/// @endverbatim
/// @}
// TEST_F(FGM_SetState_UT, SetStateFailsErrorFromAplAndThenSetStateOff)
// {
//     StdReturnType rv = StdReturnType::GENERAL_ERROR;

//     // Mock Setup
//     FunctionStateStaticData fsStatic_stateWithId_3(stateWithId_3, { appWithId_1, appWithId_3, appWithId_7 });
//     FunctionGroupStaticData fgStatic_groupWithId_1(groupWithId_1, { fsStatic_stateWithId_3 });
//     fgStaticDataList.push_back(fgStatic_groupWithId_1);
//     SetupFgMock();

//     // Step 1 - Notify FGM about application instance status changes to error
//     {
//         // Pre - Set State
//         ExpectStartOfAppInstId(appWithId_1);
//         ExpectStartOfAppInstId(appWithId_3);
//         ExpectStartOfAppInstId(appWithId_7);
//         ExpectNoFuncGroupStateChanges();
//         ExpectNoFatalError();

//         rv = fgm.SetState(groupWithId_1, stateWithId_3, funcGroupNotificator);
//         ASSERT_EQ(rv, StdReturnType::OK);

//         ExpectNoFuncGroupStateChanges();
//         appInstanceNotificator->AppInstStatusChanged(appWithId_1, AppInstStatus::RUNNING);
//         VerifyAndClearAllExpectations();

//         appInstanceNotificator->AppInstStatusChanged(appWithId_3, AppInstStatus::ERROR);
//         VerifyAndClearAllExpectations();

//         // Now we are in an undefined state
//         FuncGroupStateId state = FuncGroupStateId::FIRST_VALID_ID;
//         ASSERT_EQ(StdReturnType::OK, fgm.GetState(groupWithId_1, &state));
//         ASSERT_EQ(state, FuncGroupStateId::ERROR);
//     }

//     // Step 2 - Go to state Off
//     {
//         ExpectStopOfAppInstId(appWithId_1);
//         ExpectStopOfAppInstId(appWithId_3);
//         ExpectStopOfAppInstId(appWithId_7);
//         ExpectNoFatalError();

//         rv = fgm.SetState(groupWithId_1, FuncGroupStateId::OFF, funcGroupNotificator);
//         ASSERT_EQ(rv, StdReturnType::OK);

//         appInstanceNotificator->AppInstStatusChanged(appWithId_1, AppInstStatus::TERMINATED);
//         appInstanceNotificator->AppInstStatusChanged(appWithId_3, AppInstStatus::TERMINATED);
//         appInstanceNotificator->AppInstStatusChanged(appWithId_7, AppInstStatus::TERMINATED);
//         VerifyAndClearAllExpectations();
//     }
// }

} // namespace testing
} // namespace exm
