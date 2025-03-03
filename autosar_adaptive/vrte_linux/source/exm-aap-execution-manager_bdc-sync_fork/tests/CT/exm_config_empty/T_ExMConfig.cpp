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
 *  \brief     Tests the empty ExMConfig - this library is needed for compilation and is left empty
 *  \copyright Robert Bosch GmbH  2019
 *  \author    
 *  \version
 *  \remarks   to be changed by user: no <BR>
 *             platform dependent:    no
 */


#include "gtest/gtest.h"

#include "ExMConfig.hpp"
#include "ldr/Loader.hpp"
#include "mfe/ManifestFrontEnd.hpp"
#include "rep/ICriticalError.hpp"
#include "rep/IApplicationError.hpp"

#include "mocks/Mock_IMutex.hpp"

#ifdef __QNX__
    #include "SecurityPolicy.hpp"
#endif 

namespace exm
{
namespace testing
{




/*! \class    exm_config_empty
 *  \brief    Fixture for component testing of the exm_config_empty
 */

/// @page EXM_CONFIG_EMPTY_CompTest
/// @{
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: Fixture for component testing of the exm_config_empty
///      :id: TS_COMPONENT_EXM_CONFIG_EMPTY
///      :status: accepted
///      :tests: SC_EXM_EM_FULL
/// 
///      **Test Scope**
/// 
///          This component test is focusing on the Execution Manager Config Empty.
/// 
///      **Test Design**
/// 
///          The following test was used without modification:
///             - Execution Manager
///
/// 
///      **Test cases**
/// 
///      .. doxygenpage:: EXM_CONFIG_EMPTY_Testcases
///         :project: exm_aap_execution_manager
/// 
/// @endverbatim
/// @}
class T_ExMConfigempty: public ::testing::Test
{
public:

    T_ExMConfigempty():
        reg(lock)
    {

    }
    virtual ~T_ExMConfigempty()
    {
    }

    /*! \brief SetUp Test Fixture
     *
     *  This is called for every test fixture (TEST_F) before the test body execution
     *
     *  \return void
     */
    virtual void SetUp()
    {
    }
    /*! \brief TearDown Test Fixture
     *
     *  This is called for every test fixture (TEST_F) after the test body execution
     *
     *  \return void
     *
     */
    virtual void TearDown()
    {
    }

    Mock_IMutex lock;
    ldr::ExMConfig ExMConfig_empty;
    mfe::ManifestFrontEnd reg;

};

/// @page EXM_CONFIG_EMPTY_Testcases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: getLoaderControl**
///                                                                                                           
/// @endverbatim
/// @}
/// @test getLoaderControl
TEST_F(T_ExMConfigempty, ExMConfig_getLoaderControl)
{
    ldr::ILoaderControl& ldrctrl = ldr::getLoaderControl();
    ASSERT_NE(&ldrctrl, nullptr);
}

/// @page EXM_CONFIG_EMPTY_Testcases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: start - is empty, returns GENERAL_ERROR**
///                                                                                                           
/// @endverbatim
/// @}
/// @test start - is empty, returns GENERAL_ERROR
TEST_F(T_ExMConfigempty, ExMConfig_start)
{
    ASSERT_EQ(ExMConfig_empty.start(reg), StdReturnType::GENERAL_ERROR);
}

/// @page EXM_CONFIG_EMPTY_Testcases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: join - is empty, returns GENERAL_ERROR**
///                                                                                                           
/// @endverbatim
/// @}
/// @test join - is empty, returns GENERAL_ERROR
TEST_F(T_ExMConfigempty, ExMConfig_join)
{
    ASSERT_EQ(ExMConfig_empty.join(), StdReturnType::GENERAL_ERROR);
}

/// @page EXM_CONFIG_EMPTY_Testcases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: cancel - is empty, returns GENERAL_ERROR**
///                                                                                                           
/// @endverbatim
/// @}
/// @test cancel - is empty, returns GENERAL_ERROR
TEST_F(T_ExMConfigempty, ExMConfig_cancel)
{
    ASSERT_EQ(ExMConfig_empty.cancel(), StdReturnType::GENERAL_ERROR);
}

/// @page EXM_CONFIG_EMPTY_Testcases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: get_em_sched - is empty, returns GENERAL_ERROR**
///                                                                                                           
/// @endverbatim
/// @}
/// @test get_em_sched - is empty, returns GENERAL_ERROR
TEST_F(T_ExMConfigempty, ExMConfig_getemsched)
{
    Integer sch_policy;
    sched_param sch_param;
    ASSERT_EQ(ExMConfig_empty.get_em_sched(sch_policy, sch_param), StdReturnType::GENERAL_ERROR);
}

/// @page EXM_CONFIG_EMPTY_Testcases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: ErrorHook functions - empty implementations, nothing to expect**
///                                                                                                           
/// @endverbatim
/// @}
/// @test ErrorHook functions - empty implementations, nothing to expect
TEST_F(T_ExMConfigempty, ExMConfig_ErrorHook)
{
    rep::IApplicationError::ApplicationError errortype_app = rep::IApplicationError::ApplicationError::GENERAL_ERROR;
    AppInstId appid = AppInstId::FIRST_VALID_ID;
    const void* const errordata = nullptr;
    rep::ICriticalError::CriticalError errortype_crit = rep::ICriticalError::CriticalError::GENERAL_ERROR;

    rep::ErrorApp(errortype_app, appid, errordata, lock);
    rep::ErrorCritical(errortype_crit, lock);
}

#ifdef __QNX__
/// @page EXM_CONFIG_EMPTY_Testcases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: getISecurityPolicy - is empty, returns nullptr**
///                                                                                                           
/// @endverbatim
/// @}
/// @test getISecurityPolicy - is empty, returns nullptr
    TEST_F(T_ExMConfigempty, ExMConfig_getISecurityPolicy)
    {
        ASSERT_EQ(ExMConfig_empty.getISecurityPolicy(), nullptr);
    }
#endif

}   // testing
}   // exm
