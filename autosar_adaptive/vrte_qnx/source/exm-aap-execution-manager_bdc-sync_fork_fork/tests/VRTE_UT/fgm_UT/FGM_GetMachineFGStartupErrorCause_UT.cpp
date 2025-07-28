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
/// @file      FGM_GetMachineFGStartupErrorCause_UT.cpp
/// @brief     Unit tests for the FGM GetMachineFGStartupErrorCause method
/// @author    Yuki Yasui
//====================================================================================

#include "../../../deliverables/inc/bosch/vrte/exm/StateClientResult.hpp" // SPONGE

#include "fgm/FuncGroupManager.hpp"
#include "fgm/FuncGroupManagerConfig.hpp"
#include "gtest/gtest.h"
#include "TestMacros.hpp"

#include "utils/FuncGroupId.hpp"
#include "utils/FuncGroupStateId.hpp"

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
/*! FuncGroupStateId with an Id of 50 */
exm::FuncGroupStateId stateWithId_50 = static_cast<exm::FuncGroupStateId>(50);
} // namespace

namespace exm
{
namespace testing
{

/// @class FGM_GetMachineFGStartupErrorCause_UT
/// @brief Fixture for FGM GetMachineFGStartupErrorCause component testing
///
/// @page FGM_GetMachineFGStartupErrorCause_UnitTest
/// @{
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: FGM_GetMachineFGStartupErrorCause_UT
///      :id: TS_UT_FGM_GetMachineFGStartupErrorCause
///      :status: verified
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
///         This test is focusing on the functionality of Function Group Manager GetMachineFGStartupErrorCause.
///
///      **Test Design**
///
///         Google test with mocked interfaces for the FGM_GetMachineFGStartupErrorCause_UT class.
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
///      .. doxygenpage:: FGM_GetMachineFGStartupErrorCause_TestCases
///         :project: exm_aap_execution_manager
///
/// @endverbatim
/// @}
class FGM_GetMachineFGStartupErrorCause_UT : public ::testing::Test
{
public:
    /*! \brief FGM GetMachineFGStartupErrorCause Test Constructor
     *
     */
    FGM_GetMachineFGStartupErrorCause_UT()
            : staticDataAccessor(),
              appInstanceLauncher(),
              funcGroupNotificator(),
              fgm(staticDataAccessor, appInstanceLauncher, errorReporter),
              appInstanceNotificator(nullptr)
    {
    }

    /*! \brief FGM GetMachineFGStartupErrorCause Test Destructor
     *
     */
    virtual ~FGM_GetMachineFGStartupErrorCause_UT()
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

/// @page FGM_GetMachineFGStartupErrorCause_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: GetMachineFGStartupErrorCause with a function group which has no errors as parameter**
///
/// @endverbatim
/// @}
TEST_F(FGM_GetMachineFGStartupErrorCause_UT, SuccessfulRun)
{
    StdReturnType rv = StdReturnType::GENERAL_ERROR;
    ::bosch::vrte::exm::StateClientResult setCause = ::bosch::vrte::exm::StateClientResult::CANCELLED;
    ::bosch::vrte::exm::StateClientResult getCause = ::bosch::vrte::exm::StateClientResult::OK;

    // Mock Setup
    FunctionStateStaticData fsStatic_stateWithId_3(stateWithId_3, {appWithId_1, appWithId_3, appWithId_7});
    FunctionGroupStaticData fgStatic_groupWithId_1(groupWithId_1, {fsStatic_stateWithId_3});
    fgStaticDataList.push_back(fgStatic_groupWithId_1);
    SetupFgMock();

    // Pre - Bring a FuncGroup into a valid state
    rv = fgm.SetMachineFGStartupResult(groupWithId_1, setCause);
    ASSERT_EQ(rv, StdReturnType::OK);
    rv = fgm.GetMachineFGStartupErrorCause(groupWithId_1, getCause);
    ASSERT_EQ(rv, StdReturnType::OK);
    ASSERT_EQ(getCause, ::bosch::vrte::exm::StateClientResult::CANCELLED);
}

/// @page FGM_GetMachineFGStartupErrorCause_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: GetTransitionErrorCause with a function group which has an invalid state as parameter**
///
/// @endverbatim
/// @}
TEST_F(FGM_GetMachineFGStartupErrorCause_UT, InvalidArguments)
{
    StdReturnType rv = StdReturnType::GENERAL_ERROR;
    ::bosch::vrte::exm::StateClientResult cause = ::bosch::vrte::exm::StateClientResult::OK;
    // Mock Setup
    FunctionStateStaticData fsStatic_stateWithId_3(stateWithId_3, {appWithId_1, appWithId_3, appWithId_7});
    FunctionGroupStaticData fgStatic_groupWithId_1(groupWithId_1, {fsStatic_stateWithId_3});
    fgStaticDataList.push_back(fgStatic_groupWithId_1);
    SetupFgMock();

    rv = fgm.GetMachineFGStartupErrorCause(groupWithId_1, cause);
    ASSERT_EQ(rv, StdReturnType::INVALID_STATE);
    ASSERT_EQ(cause, ::bosch::vrte::exm::StateClientResult::OK);
}

/// @page FGM_GetMachineFGStartupErrorCause_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: GetMachineFGStartupErrorCause with a function group id which has an invalid**
///
/// @endverbatim
/// @}
TEST_F(FGM_GetMachineFGStartupErrorCause_UT, InvalidGroup)
{
    StdReturnType rv = StdReturnType::GENERAL_ERROR;
    ::bosch::vrte::exm::StateClientResult setCause = ::bosch::vrte::exm::StateClientResult::CANCELLED;
    ::bosch::vrte::exm::StateClientResult getCause = ::bosch::vrte::exm::StateClientResult::OK;
    // Mock Setup
    groupWithId_1 = FuncGroupId::INVALID;
    FunctionStateStaticData fsStatic_stateWithId_3(stateWithId_3, {appWithId_1, appWithId_3, appWithId_7});
    FunctionGroupStaticData fgStatic_groupWithId_1(groupWithId_1, {fsStatic_stateWithId_3});
    fgStaticDataList.push_back(fgStatic_groupWithId_1);
    SetupFgMock();

    rv = fgm.SetMachineFGStartupResult(groupWithId_1, setCause);
    ASSERT_EQ(rv, StdReturnType::INVALID_ARGUMENTS);
    rv = fgm.GetMachineFGStartupErrorCause(groupWithId_1, getCause);
    ASSERT_EQ(rv, StdReturnType::INVALID_ARGUMENTS);
    ASSERT_EQ(getCause, ::bosch::vrte::exm::StateClientResult::OK);
}

/// @page FGM_GetMachineFGStartupErrorCause_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: GetMachineFGStartupErrorCause Boundary test for supported FuncGroups**
///
/// @endverbatim
/// @}
TEST_F(FGM_GetMachineFGStartupErrorCause_UT, BoundarySupportedFuncGroups)
{
    StdReturnType rv = StdReturnType::GENERAL_ERROR;
    ::bosch::vrte::exm::StateClientResult setCause = ::bosch::vrte::exm::StateClientResult::CANCELLED;
    ::bosch::vrte::exm::StateClientResult getCause = ::bosch::vrte::exm::StateClientResult::OK;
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

    for (i = 0u; i < noOfSupportedFuncGroups; i++)
    {
        rv = fgm.SetMachineFGStartupResult(static_cast<FuncGroupId>(i + 1), setCause);

        rv = fgm.GetMachineFGStartupErrorCause(static_cast<FuncGroupId>(i + 1), getCause);
        ASSERT_EQ(rv, StdReturnType::OK);
        ASSERT_EQ(getCause, ::bosch::vrte::exm::StateClientResult::CANCELLED);
    }

    rv = fgm.SetMachineFGStartupResult(static_cast<FuncGroupId>(i + 1), setCause);
    ASSERT_EQ(rv, StdReturnType::INSUFFICIENT_RESOURCES);
    rv = fgm.GetMachineFGStartupErrorCause(static_cast<FuncGroupId>(i + 1), getCause);
    ASSERT_EQ(rv, StdReturnType::INSUFFICIENT_RESOURCES);
}
} // namespace testing
} // namespace exm
