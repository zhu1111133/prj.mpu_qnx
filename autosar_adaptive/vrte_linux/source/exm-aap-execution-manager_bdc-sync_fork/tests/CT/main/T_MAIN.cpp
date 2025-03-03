//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2018 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/*! \file
 *  \brief     main entry point component tests
 *  \copyright Robert Bosch GmbH  2018
 *  \author    Anjana Devi Narayanan
 *  \version
 *  \remarks   to be changed by user: no <BR>
 *             platform dependent:    no
 *
 *  <B>Description</B>
 *  -
 */

#include "gtest/gtest.h"
#include "test_support.hpp"
#include "FileSync.hpp"
#include <stdlib.h>
#include "utils/StdReturnType.hpp"

namespace exm
{
namespace testing
{
/*! \class    main empty definition
 *  \brief    Fixture for component testing of main
 */

/// @page MAIN_CompTest
/// @{
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: Fixture for component testing of main
///      :id: TS_COMPONENT_MAIN
///      :status: accepted
/// 
///      **Test Scope**
/// 
///          This component test is focusing on the main functionality.
/// 
///      **Test Design**
/// 
///          The following test was used without modification:
///             - Main
///
/// 
///      **Test cases**
/// 
///      .. doxygenpage:: Main_Testcases
///         :project: exm_aap_execution_manager
/// 
/// @endverbatim
/// @}
class T_main: public ::testing::Test
{
    public:

    T_main()
    {
    }
    
    virtual ~T_main()
    {
    }
        /*! \brief SetUp Test Fixture
     *
     *  This is called for every test fixture (TEST) before the test body execution
     *
     *  \return void
     */

    virtual void SetUp()
    {
    }
        /*! \brief TearDown Test Fixture
     *
     *  This is called for every test fixture (TEST) after the test body execution
     *
     *  \return void
     *
     */

    virtual void TearDown()
    {
    }

};
//All the test cases below are involving system() calls to the exm daemon. exm daemon detaches from the current shell, hence the return value fo system() call is checked against 0 
//TODO:detailed analysis on where else this would have effect to be done.
//test HelpMessage  
/// @page Main_Testcases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: test HelpMessage**
///                                                                                                           
/// @endverbatim
/// @}
TEST(T_Main, HelpMessage)
{
    int ret = system("./exm_main -h");
    ASSERT_EQ(ret, 0);
}
//@test NoCommandLineArguments
/// @page Main_Testcases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: NoCommandLineArguments**
///                                                                                                           
/// @endverbatim
/// @}
TEST(T_Main, NoCmdLineArgs)
{
    int ret = system("./exm_main");
    ASSERT_EQ(ret, 0);
}

//@test Faultyparameters
/// @page Main_Testcases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Faultyparameters**
///                                                                                                           
/// @endverbatim
/// @}
TEST(T_Main, FaultyParameters)
{
    int ret = system("./exm_main -t") ;
    ASSERT_EQ(ret, 0);
}

//@test FaultyConfiguration
/// @page Main_Testcases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: FaultyConfiguration**
///                                                                                                           
/// @endverbatim
/// @}
TEST(T_Main, FaultyConfig)
{
    int ret = system("./exm_main -t 3000") ;
    ASSERT_EQ(ret, 0);
}


}
}

extern "C" void __gcov_flush();

int main(int argc, char* argv[])
{
    ::testing::InitGoogleTest(&argc, argv);

    TEST_START("gtest_main");

    int result = RUN_ALL_TESTS();
    ASSERT_EQUAL(0, result, "One or more test cases failed.");

    TEST_PASSED();

#ifdef COVERAGE
    __gcov_flush();
#endif
    FileSync::LockIfPossible("test_finished.log");

    return 0;
}
