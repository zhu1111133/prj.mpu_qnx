//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2019 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/*! \file
 *  \brief
 *  \copyright Robert Bosch GmbH  2019
 *  \author
 *  \version
 *  \remarks   to be changed by user: no <BR>
 *             platform dependent:    no
 */

#include "gtest/gtest.h"
#include "TestMacros.hpp"

#include "mocks/Mock_IAppInstanceWorker.hpp"
#include "mocks/Mock_IFuncGroupStaticDataAccessor.hpp"
#include "mocks/Mock_IFuncGroupNotificator.hpp"
#include "mocks/Mock_ICriticalError.hpp"

#include "function_replacement/Mutex.hpp"

#define private public
#include "fgm/FuncGroupContainer.hpp"
#undef private

#include "fgm/AppInstanceController.hpp"
#include "fgm/FuncGroup.hpp"


namespace exm
{
namespace testing
{

/// @brief Fixture for unit testing of the FGM_FuncGroupContainer_UT class.
///
/// @page FGM_FuncGroupContainer_UnitTest
/// @{
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: FGM_FuncGroupContainer_UT
///      :id: TS_UT_FGM_FuncGroupContainer
///      :status: accepted
///      :tests: SC_EXM_FGM
///
///      **Test Scope**
///
///          This unit test case is to verify the  functionalities of FGM_FuncGroupContainer_UT class.
///
///      **Test Design**
///
///          Google test with mocked interfaces for FGM_FuncGroupContainer_UT class.
///
///      **Test cases**
///
///      .. doxygenpage:: FGM_FuncGroupContainer_TestCases
///         :project: exm_aap_execution_manager
///
/// @endverbatim
/// @}
/// @class    FGM_FuncGroupContainer_UT
class FGM_FuncGroupContainer_UT : public ::testing::Test
{
    public:

    FGM_FuncGroupContainer_UT():
        funcGroupContainer(appInstCtrl,staticDataAccssr,reporter),
        appInstCtrl(appInstanceWorker,staticDataAccssr,funcGroupContainer,reporter)
    {}

    virtual void SetUp() override
    {

    }

    virtual void TearDown() override
    {

    }

    Mock_IAppInstanceWorker appInstanceWorker;
    Mock_IFuncGroupStaticDataAccessor staticDataAccssr;
    Mock_IFuncGroupNotificator funcGroupNotif;
    fgm::FuncGroupContainer funcGroupContainer;
    ::testing::NiceMock<Mock_ICriticalError> reporter;
    fgm::AppInstanceController appInstCtrl;
};

/// @page FGM_FuncGroupContainer_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: AppInstanceController_UT: StartAppInst with failing mutex lock**
///
/// @endverbatim
/// @}
TEST_F(FGM_FuncGroupContainer_UT, GetFuncGroupInstanceMutexFails)
{
   FailLockingIn(1);
   fgm::FuncGroup funcGroup;
   fgm::FuncGroup* pfuncGroup = &funcGroup;
   funcGroupContainer.GetFuncGroupInstance(FuncGroupId::FIRST_VALID_ID,&pfuncGroup);
}

} // testing
} // exm
