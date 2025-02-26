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
/// @file      FGM_GetState_UT.cpp
/// @brief     Unit tests for the FGM GetState method class
/// @author    Christopher Schwager
//====================================================================================

#include "gtest/gtest.h"
#include "TestMacros.hpp"

#include "fgm/FuncGroupManager.hpp"
#include "helper/FunctionGroupStaticData.hpp"
#include "helper/FunctionStateStaticData.hpp"
#include "utils/FuncGroupId.hpp"
#include "utils/FuncGroupStateId.hpp"
#include <pthread.h>
#include <vector>

#include "mocks/Mock_IAppInstanceWorker.hpp"
#include "mocks/Mock_ICriticalError.hpp"
#include "mocks/Mock_IFuncGroupNotificator.hpp"
#include "mocks/Mock_IFuncGroupStaticDataAccessor.hpp"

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
/*! FuncGroupId with an Id of 1 */
exm::FuncGroupId groupWithId_1 = static_cast<exm::FuncGroupId>(1);
/*! FuncGroupStateId with an Id of 3 */
exm::FuncGroupStateId stateWithId_3 = static_cast<exm::FuncGroupStateId>(3);
} // namespace

namespace exm
{
namespace testing
{

/// @class    FGM_GetState_UT
/// @brief Fixture for Functional Group Manager GetState component testing
///
/// @page FGM_GetState_UnitTest
/// @{
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: FGM_GetState_UT
///      :id: TS_UT_FGM_GetState
///      :status: accepted
///      :tests:
///         SC_EXM_FGM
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
///         This test is focusing on Function Group Manager GetState functionality.
///
///      **Test Design**
///
///         Google test with mocked interfaces for FGM_GetState_UT and FuncGroupManager_SetState class.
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
///      .. doxygenpage:: FGM_GetState_TestCases
///         :project: exm_aap_execution_manager
///
/// @endverbatim
/// @}
class FGM_GetState_UT : public ::testing::Test
{
public:
    /*! \brief FGM Get State Test Constructor
     *
     */
    FGM_GetState_UT()
            : staticDataAccessor(),
              appInstanceLauncher(),
              funcGroupNotificator(),
              fgm(staticDataAccessor, appInstanceLauncher, errorReporter),
              appInstanceNotificator(nullptr)
    {
    }

    /*! \brief FGM Get State Test Destructor
     *
     */
    virtual ~FGM_GetState_UT()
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

    /*! \brief Verify and clear all mock expectations
     *
     *  \return void
     */
    void VerifyAndClearAllExpectations()
    {
        ::testing::Mock::VerifyAndClearExpectations(&staticDataAccessor);
        ::testing::Mock::VerifyAndClearExpectations(&appInstanceLauncher);
        ::testing::Mock::VerifyAndClearExpectations(&funcGroupNotificator);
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

        ON_CALL(appInstanceLauncher, StartAppInst(::testing::_, ::testing::NotNull()))
                .WillByDefault(::testing::DoAll(::testing::SaveArg<1>(&appInstanceNotificator), ::testing::Return(StdReturnType::OK)));

        ON_CALL(appInstanceLauncher, StopAppInst(::testing::_, ::testing::NotNull()))
                .WillByDefault(::testing::DoAll(::testing::SaveArg<1>(&appInstanceNotificator), ::testing::Return(StdReturnType::OK)));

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
    // todo remove me Mock_IFuncGroupStaticDataAccessor staticDataAccessor;
    /*! \brief SCL Interface Mock */
    ::testing::NiceMock<Mock_IAppInstanceWorker> appInstanceLauncher;
    /*! \brief FGC Interface Mock */
    ::testing::NiceMock<Mock_IFuncGroupNotificator> funcGroupNotificator;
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

/// @page FGM_GetState_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: GetState during transition from off to another state**
///
/// @endverbatim
/// @}
TEST_F(FGM_GetState_UT, OffToAnotherState)
{
    StdReturnType rv = StdReturnType::GENERAL_ERROR;
    FuncGroupStateId rvFgState = FuncGroupStateId::ERROR;

    // Mock Setup
    FunctionStateStaticData fsStatic_stateWithId_3(stateWithId_3, {appWithId_1, appWithId_3, appWithId_7});
    FunctionGroupStaticData fgStatic_groupWithId_1(groupWithId_1, {fsStatic_stateWithId_3});
    fgStaticDataList.push_back(fgStatic_groupWithId_1);
    SetupFgMock();

    // Step 1 - Retrieve current state of func group

    rv = fgm.GetState(groupWithId_1, &rvFgState);
    ASSERT_EQ(rv, StdReturnType::OK);
    ASSERT_EQ(rvFgState, FuncGroupStateId::OFF);

    // Step 2 - Set a new state of the fg and retrieve the state again

    rv = fgm.SetState(groupWithId_1, stateWithId_3, funcGroupNotificator);
    ASSERT_EQ(rv, StdReturnType::OK);

    rv = fgm.GetState(groupWithId_1, &rvFgState);
    ASSERT_EQ(rv, StdReturnType::OK);
    ASSERT_EQ(rvFgState, FuncGroupStateId::INTRANSITION);

    // Step 2 - Notify FGM about application instance status changes and retrieve state again

    appInstanceNotificator->AppInstStatusChanged(appWithId_1, AppInstStatus::RUNNING, apl::IProcess::AppTermState::TERM_SUCCESS);
    appInstanceNotificator->AppInstStatusChanged(appWithId_3, AppInstStatus::RUNNING, apl::IProcess::AppTermState::TERM_SUCCESS);
    appInstanceNotificator->AppInstStatusChanged(appWithId_7, AppInstStatus::RUNNING, apl::IProcess::AppTermState::TERM_SUCCESS);

    rv = fgm.GetState(groupWithId_1, &rvFgState);
    ASSERT_EQ(rv, StdReturnType::OK);
    ASSERT_EQ(rvFgState, stateWithId_3);
}

/// @page FGM_GetState_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: GetState with invalid input parameters**
///
/// @endverbatim
/// @}
TEST_F(FGM_GetState_UT, InvalidInputParams)
{
    StdReturnType rv = StdReturnType::GENERAL_ERROR;
    FuncGroupStateId rvFgState = FuncGroupStateId::OFF;

    // Mock Setup
    SetupFgMock();

    // Step 1 - Retrieve current state of invalid func group

    rv = fgm.GetState(groupWithId_1, &rvFgState);
    ASSERT_NE(rv, StdReturnType::OK);
    ASSERT_EQ(rvFgState, FuncGroupStateId::INVALID);

    rvFgState = FuncGroupStateId::OFF;
    rv = fgm.GetState(FuncGroupId::INVALID, &rvFgState);
    ASSERT_NE(rv, StdReturnType::OK);
    ASSERT_EQ(rvFgState, FuncGroupStateId::INVALID);

    // Step 2 - FuncGroupStateId is a nullptr

    rv = fgm.GetState(groupWithId_1, nullptr);
    ASSERT_NE(rv, StdReturnType::OK);
}

/// @page FGM_GetState_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: GetState when in error state**
///
/// @endverbatim
/// @}
TEST_F(FGM_GetState_UT, ErrorState)
{
    StdReturnType rv = StdReturnType::GENERAL_ERROR;
    FuncGroupStateId rvFgState = FuncGroupStateId::OFF;

    // Mock Setup
    FunctionStateStaticData fsStatic_stateWithId_3(stateWithId_3, {appWithId_1, appWithId_3, appWithId_7});
    FunctionGroupStaticData fgStatic_groupWithId_1(groupWithId_1, {fsStatic_stateWithId_3});
    fgStaticDataList.push_back(fgStatic_groupWithId_1);
    SetupFgMock();

    // Pre - Bring a FuncGroup into an error state
    rv = fgm.SetState(groupWithId_1, stateWithId_3, funcGroupNotificator);
    ASSERT_EQ(rv, StdReturnType::OK);

    // Step 1 - Retrieve the FuncGroupStateId
    appInstanceNotificator->AppInstStatusChanged(appWithId_3, AppInstStatus::ERROR, apl::IProcess::AppTermState::TERM_SUCCESS);

    rv = fgm.GetState(groupWithId_1, &rvFgState);
    ASSERT_EQ(rv, StdReturnType::OK);
    ASSERT_EQ(rvFgState, FuncGroupStateId::ERROR);
}

} // namespace testing
} // namespace exm
