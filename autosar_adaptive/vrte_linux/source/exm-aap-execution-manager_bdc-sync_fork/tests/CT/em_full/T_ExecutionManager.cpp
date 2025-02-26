//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2018 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

//!  \file        T_ExecutionManager.cpp
//!  \brief       test for ExecutionManager class
//!  \copyright   Robert Bosch GmbH 2018
//!  \author

#include "Test_Config.hpp"
#include "gtest/gtest.h"
#include "../../common/gmock_extra_action.hpp"
#include "ldr/Loader.hpp"
#include "test_support.hpp"
#include "ErrorMonitor.hpp"
// #include "ValidateVersionInfo.hpp"

#include "em/ExecutionManagerFull.hpp"
#include "VersionInfo_RbExmd.h"

#include "mocks/Mock_ITimeoutNotificator.hpp"
#include "mocks/Mock_ITimeoutServer.hpp"
#include "mocks/Mock_ITimeout.hpp"

namespace exm {
namespace testing {

/*! \class    ExecutionManager
 *  \brief    Fixture for component testing of the ExecutionManager
 */

    // Default arguments argv that are passed via the main function
    // "./exmd"     binary name of exmd
    // "-t 50000"   timeout for startup transition (in ms)
    const char* default_args[] = { "./exmd", "-t", "50000", NULL };

    /// @page EM_FULL_CompTest
    /// @{
    /// @verbatim embed:rst:leading-slashes
    ///  .. test_spec:: Execution Manager Full Component Test
    ///      :id: TS_COMPONENT_EM_FULL
    ///      :status: accepted
    ///      :tests: SC_EXM_EM_FULL
    /// 
    ///      **Test Scope**
    /// 
    ///          This component test is focusing on the Execution Manager.
    /// 
    ///      **Test Design**
    /// 
    ///          The following test was used without modification:
    ///             - Execution Manager
    ///
    /// 
    ///      **Test cases**
    /// 
    ///      .. doxygenpage:: EM_Testcases
    ///         :project: exm_aap_execution_manager
    /// 
    /// @endverbatim
    /// @}

    class T_ExecutionManager: public ::testing::Test
    {
        public:
            T_ExecutionManager():
                timeoutServer(),
                timeout_notif(nullptr),
                em(new em::ExecutionManagerFull(timeoutServer))
            {
            }

            ~T_ExecutionManager()
            {
                delete em;
            }


            /*! \brief SetUp Test Fixture
             *
             *  This is called for every test fixture (TEST_F) before the test body execution
             *
             *  \return void
             */
            virtual void SetUp()
            {
                // getopt() uses global variables, optind needs to be reset to "1" if getopt to be used more than once
                optind = 1;
                ON_CALL(timeout, Cancel())
                         .WillByDefault(::testing::Return(StdReturnType::OK));
                ON_CALL(timeout, Start(::testing::_, ::testing::_, ::testing::NotNull()))
                         .WillByDefault(::testing::Return(StdReturnType::OK));
                ON_CALL(timeoutServer, GetNew(::testing::NotNull()))
                         .WillByDefault(DoAll(::testing::SetArgPointee<0>(&timeout), ::testing::Return(StdReturnType::OK)));
                // The counter for critical errors shall be set to "0"
                criticalErrorCounter = 0;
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
///////////////////////  We are receiveing an error text when running the em component test at the moment,
///////////////////////  because we are calling cancel() and join() here and in the tear down function
                em->cancel();
                em->join();
//////////////////////////
            }



            ::testing::NiceMock<Mock_ITimeoutServer> timeoutServer;
            ::testing::NiceMock<Mock_ITimeout>       timeout;
            utils::ITimeoutNotificator*              timeout_notif;

            em::ExecutionManagerFull* em;

            void getSchedulerInformation (int &sch_policy, int &sch_priority)
            {
                sched_param sch_param;
                ASSERT_NE(-1, sched_getparam(0, &sch_param));
                sch_policy = sched_getscheduler(0);
                sch_priority = sch_param.sched_priority;
            }
    };


    // Test commented test to exclude rapidjson files from coverage
    // TEST_F(T_ExecutionManager, DoNothing)
    // {
    //     printf("sizeof(em)=%lu\n", sizeof(em::ExecutionManagerFull));

    //     const char* version = VersionInfo_RbExmd();
    //     ASSERT_NE(version, nullptr);
    //     printf("VersionInfo_RbExmd=%s\n", version);
    //     ValidateVersionInfo(VersionInfo_RbExmd());
    // }

	/// @page EM_Testcases
	/// @{
	/// @verbatim embed:rst:leading-slashes
	/// **Test case: Successful test**
	///                                                                                                           
	/// @endverbatim
	/// @}
	/// @test Successful test
    TEST_F(T_ExecutionManager, TestStartCancelJoinSucess)
    {
        char** argv = const_cast<char**>(default_args);
        Integer argc = sizeof(default_args)/sizeof(default_args[0]) - 1;

        MfeConfig = exm::testing::Config::BasicInstall;

        StdReturnType rv =  StdReturnType::GENERAL_ERROR;

        rv = em->ParseArguments(argc, argv);
        ASSERT_EQ(rv, StdReturnType::OK);
        rv = em->start(ldr::getLoaderControl());
        ASSERT_EQ(rv, StdReturnType::OK);

        // Wait 200ms after calling 'start' before calling 'cancel'
        usleep(200000);

        em->cancel();
        em->join();
    }

    /// @page EM_Testcases
	/// @{
	/// @verbatim embed:rst:leading-slashes
	/// **Test case: FuncGroup not configured**
	///                                                                                                           
	/// @endverbatim
	/// @}
	/// @test FuncGroup not configured
    TEST_F(T_ExecutionManager, FuncGroupMissing)
    {
        char** argv = const_cast<char**>(default_args);
        Integer argc = sizeof(default_args)/sizeof(default_args[0]) - 1;

        MfeConfig = exm::testing::Config::GroupNotAvailable;

        StdReturnType rv = em->ParseArguments(argc, argv);
        rv = em->start(ldr::getLoaderControl());
        ASSERT_NE(rv, StdReturnType::OK);
    }

    /// @page EM_Testcases
	/// @{
	/// @verbatim embed:rst:leading-slashes
	/// **Test case: FuncGroup state not configured**
	///                                                                                                           
	/// @endverbatim
	/// @}
	/// @test FuncGroup state not configured
    TEST_F(T_ExecutionManager, FuncGroupStateMissing)
    {
        char** argv = const_cast<char**>(default_args);
        Integer argc = sizeof(default_args)/sizeof(default_args[0]) - 1;


        MfeConfig = exm::testing::Config::StateNotAvailable;

        StdReturnType rv = em->ParseArguments(argc, argv);
        ASSERT_EQ(rv, StdReturnType::OK);
        rv = em->start(ldr::getLoaderControl());
        ASSERT_NE(rv, StdReturnType::OK);
    }

    /// @page EM_Testcases
	/// @{
	/// @verbatim embed:rst:leading-slashes
	/// **Test case: MachineState and Startup missing**
	///                                                                                                           
	/// @endverbatim
	/// @}
	/// @test MachineState and Startup missing
    TEST_F(T_ExecutionManager, NoFGConfig)
    {
        char** argv = const_cast<char**>(default_args);
        Integer argc = sizeof(default_args)/sizeof(default_args[0]) - 1;

        MfeConfig = exm::testing::Config::EmptyInstall;

        StdReturnType rv = em->ParseArguments(argc, argv);

        ASSERT_EQ(rv, StdReturnType::OK);
        rv = em->start(ldr::getLoaderControl());
        ASSERT_NE(rv, StdReturnType::OK);
    }

    /// @page EM_Testcases
	/// @{
	/// @verbatim embed:rst:leading-slashes
	/// **Test case: MachineState and Startup exist, but no StateManager configured.**
	///                                                                                                           
	/// @endverbatim
	/// @}
	/// @test MachineState and Startup exist, but no StateManager configured.
    TEST_F(T_ExecutionManager, NoStateManager)
    {
        char** argv = const_cast<char**>(default_args);
        Integer argc = sizeof(default_args)/sizeof(default_args[0]) - 1;

        MfeConfig = exm::testing::Config::NoStateManager;

        StdReturnType rv = em->ParseArguments(argc, argv);
        ASSERT_EQ(rv, StdReturnType::OK);
        rv = em->start(ldr::getLoaderControl());
        ASSERT_EQ(rv, StdReturnType::OK);

        // Wait 200ms after calling 'start' before calling 'cancel'
        usleep(200000);

        em->cancel();
        em->join();
    }

    /// @page EM_Testcases
	/// @{
	/// @verbatim embed:rst:leading-slashes
	/// **Test case: MachineState and Startup exist, but two StateManagers configured, which is currently not allowed.**
	///                                                                                                           
	/// @endverbatim
	/// @}
	/// @test MachineState and Startup exist, but two StateManagers configured, which is currently not allowed.
    TEST_F(T_ExecutionManager, TwoStateManagers)
    {
        char** argv = const_cast<char**>(default_args);
        Integer argc = sizeof(default_args)/sizeof(default_args[0]) - 1;

        MfeConfig = exm::testing::Config::TwoStateManagers;

        StdReturnType rv = em->ParseArguments(argc, argv);
        ASSERT_EQ(rv, StdReturnType::OK);
        rv = em->start(ldr::getLoaderControl());
        ASSERT_NE(rv, StdReturnType::OK);
    }

    /// @page EM_Testcases
	/// @{
	/// @verbatim embed:rst:leading-slashes
	/// **Test case: ARGV test: timeout parameter argument is NaN**
	///                                                                                                           
	/// @endverbatim
	/// @}
	/// @test ARGV test: timeout parameter argument is NaN
    TEST_F(T_ExecutionManager, TimeoutIsNaN)
    {
        const char* argv_test[] = { "./exmd", "-t", "20NaN", NULL };
        char** argv = const_cast<char**>(argv_test);
        Integer argc = sizeof(argv_test)/sizeof(argv_test[0]) - 1;

        MfeConfig = exm::testing::Config::NoStateManager;

        StdReturnType rv = em->ParseArguments(argc, argv);
        ASSERT_NE(rv, StdReturnType::OK);
    }

    /// @page EM_Testcases
	/// @{
	/// @verbatim embed:rst:leading-slashes
	/// **Test case: ARGV test: timeout parameter argument is too big**
	///                                                                                                           
	/// @endverbatim
	/// @}
	/// @test ARGV test: timeout parameter argument is too big
    TEST_F(T_ExecutionManager, TimeoutIsTooBig)
    {
        const char* argv_test[] = { "./exmd", "-t", "2147483647", NULL };
        char** argv = const_cast<char**>(argv_test);
        Integer argc = sizeof(argv_test)/sizeof(argv_test[0]) - 1;

        MfeConfig = exm::testing::Config::NoStateManager;

        StdReturnType rv = em->ParseArguments(argc, argv);
        ASSERT_NE(rv, StdReturnType::OK);
    }

    /// @page EM_Testcases
	/// @{
	/// @verbatim embed:rst:leading-slashes
	/// **Test case: ARGV test: no -t is included**
	///                                                                                                           
	/// @endverbatim
	/// @}
	/// @test ARGV test: no -t is included
    TEST_F(T_ExecutionManager, ArgvMissingT)
    {
        const char* argv_test[] = { "./exmd", "50000", NULL };
        char** argv = const_cast<char**>(argv_test);
        Integer argc = sizeof(argv_test)/sizeof(argv_test[0]) - 1;

        MfeConfig = exm::testing::Config::NoStateManager;

        StdReturnType rv = em->ParseArguments(argc, argv);
        ASSERT_NE(rv, StdReturnType::OK);
    }

    /// @page EM_Testcases
	/// @{
	/// @verbatim embed:rst:leading-slashes
	/// **Test case: ARGV test: -h is included**
	///                                                                                                           
	/// @endverbatim
	/// @}
	/// @test ARGV test: -h is included
    TEST_F(T_ExecutionManager, ArgvHisIncluded)
    {
        const char* argv_test[] = { "./exmd", "-t", "50000", "-h", NULL };
        char** argv = const_cast<char**>(argv_test);
        Integer argc = sizeof(argv_test)/sizeof(argv_test[0]) - 1;

        MfeConfig = exm::testing::Config::NoStateManager;

        StdReturnType rv = em->ParseArguments(argc, argv);
        ASSERT_NE(rv, StdReturnType::OK);
    }

    /// @page EM_Testcases
	/// @{
	/// @verbatim embed:rst:leading-slashes
	/// **Test case: ARGV test: ONLY -h is included**
	///                                                                                                           
	/// @endverbatim
	/// @}
	/// @test ARGV test: ONLY -h is included
    TEST_F(T_ExecutionManager, ArgvOnlyHisIncluded)
    {
        const char* argv_test[] = { "./exmd", "-h", NULL };
        char** argv = const_cast<char**>(argv_test);
        Integer argc = sizeof(argv_test)/sizeof(argv_test[0]) - 1;

        MfeConfig = exm::testing::Config::NoStateManager;

        StdReturnType rv = em->ParseArguments(argc, argv);
        ASSERT_NE(rv, StdReturnType::OK);
    }

    /// @page EM_Testcases
	/// @{
	/// @verbatim embed:rst:leading-slashes
	/// **Test case: ARGV test: ONLY -h and -t are included**
	///                                                                                                           
	/// @endverbatim
	/// @}
	/// @test ARGV test: ONLY -h and -t are included
    TEST_F(T_ExecutionManager, ArgvOnlyTandHareIncluded)
    {
        const char* argv_test[] = { "./exmd", "-t", "-h", NULL };
        char** argv = const_cast<char**>(argv_test);
        Integer argc = sizeof(argv_test)/sizeof(argv_test[0]) - 1;

        MfeConfig = exm::testing::Config::NoStateManager;

        StdReturnType rv = em->ParseArguments(argc, argv);
        ASSERT_NE(rv, StdReturnType::OK);
    }

    /// @page EM_Testcases
	/// @{
	/// @verbatim embed:rst:leading-slashes
	/// **Test case: ARGV test: Timeout value is missing**
	///                                                                                                           
	/// @endverbatim
	/// @}
	/// @test ARGV test: Timeout value is missing
    TEST_F(T_ExecutionManager, ArgvTimeoutValueMissing)
    {
        const char* argv_test[] = { "./exmd", "-t", NULL };
        char** argv = const_cast<char**>(argv_test);
        Integer argc = sizeof(argv_test)/sizeof(argv_test[0]) - 1;

        MfeConfig = exm::testing::Config::NoStateManager;

        StdReturnType rv = em->ParseArguments(argc, argv);
        ASSERT_NE(rv, StdReturnType::OK);
    }

    /// @page EM_Testcases
	/// @{
	/// @verbatim embed:rst:leading-slashes
	/// **Test case: ARGV test: negative timeout value**
	///                                                                                                           
	/// @endverbatim
	/// @}
	/// @test ARGV test: negative timeout value
    TEST_F(T_ExecutionManager, ArgvNegTimeoutValue)
    {
        const char* argv_test[] = { "./exmd", "-t", "-200", NULL };
        char** argv = const_cast<char**>(argv_test);
        Integer argc = sizeof(argv_test)/sizeof(argv_test[0]) - 1;

        MfeConfig = exm::testing::Config::NoStateManager;

        StdReturnType rv = em->ParseArguments(argc, argv);
        ASSERT_NE(rv, StdReturnType::OK);
    }

    /// @page EM_Testcases
	/// @{
	/// @verbatim embed:rst:leading-slashes
	/// **Test case: ARGV test: timeout value too large**
	///                                                                                                           
	/// @endverbatim
	/// @}
	/// @test ARGV test: timeout value too large
    TEST_F(T_ExecutionManager, ArgvTimeoutValueTooLarge)
    {
        const char* argv_test[] = { "./exmd", "-t", "123456789123456789123456789123456789123456789123456789123456789123456789", NULL };
        char** argv = const_cast<char**>(argv_test);
        Integer argc = sizeof(argv_test)/sizeof(argv_test[0]) - 1;

        MfeConfig = exm::testing::Config::NoStateManager;

        StdReturnType rv = em->ParseArguments(argc, argv);
        ASSERT_NE(rv, StdReturnType::OK);
    }

    /// @page EM_Testcases
	/// @{
	/// @verbatim embed:rst:leading-slashes
	/// **Test case: EM scheduling - negative value for scheduling policy**
	///                                                                                                           
	/// @endverbatim
	/// @}
	/// @test EM scheduling - negative value for scheduling policy
    TEST_F(T_ExecutionManager, SchedulingPolicyNegative)
    {
        char** argv = const_cast<char**>(default_args);
        Integer argc = sizeof(default_args)/sizeof(default_args[0]) - 1;

        MfeConfig = exm::testing::Config::SchedulingPolicyNegative;

        StdReturnType rv = em->ParseArguments(argc, argv);
        ASSERT_EQ(rv, StdReturnType::OK);
        rv = em->start(ldr::getLoaderControl());

        ASSERT_NE(rv, StdReturnType::OK);
    }

    /// @page EM_Testcases
	/// @{
	/// @verbatim embed:rst:leading-slashes
	/// **Test case: EM scheduling - value for scheduling policy too large**
	///                                                                                                           
	/// @endverbatim
	/// @}
	/// @test EM scheduling - value for scheduling policy too large
    TEST_F(T_ExecutionManager, SchedulingPolicyTooHigh)
    {
        char** argv = const_cast<char**>(default_args);
        Integer argc = sizeof(default_args)/sizeof(default_args[0]) - 1;

        MfeConfig = exm::testing::Config::SchedulingPolicyTooHigh;

        StdReturnType rv = em->ParseArguments(argc, argv);
        ASSERT_EQ(rv, StdReturnType::OK);
        rv = em->start(ldr::getLoaderControl());

        ASSERT_NE(rv, StdReturnType::OK);
    }

    /// @page EM_Testcases
	/// @{
	/// @verbatim embed:rst:leading-slashes
	/// **Test case: EM scheduling - Priority value for FIFO is negative**
	///                                                                                                           
	/// @endverbatim
	/// @}
	/// @test EM scheduling - Priority value for FIFO is negative
    TEST_F(T_ExecutionManager, SchedulingFIFO_PrioNegative)
    {
        char** argv = const_cast<char**>(default_args);
        Integer argc = sizeof(default_args)/sizeof(default_args[0]) - 1;

        MfeConfig = exm::testing::Config::SchedulingFIFO_PrioNegative;

        StdReturnType rv = em->ParseArguments(argc, argv);
        ASSERT_EQ(rv, StdReturnType::OK);
        rv = em->start(ldr::getLoaderControl());

        ASSERT_NE(rv, StdReturnType::OK);
    }
    
    /// @page EM_Testcases
	/// @{
	/// @verbatim embed:rst:leading-slashes
	/// **Test case: EM scheduling - Priority value for FIFO is too low**
	///                                                                                                           
	/// @endverbatim
	/// @}
	/// @test EM scheduling - Priority value for FIFO is too low
    TEST_F(T_ExecutionManager, SchedulingFIFO_PrioMinMINUSOne)
    {
        char** argv = const_cast<char**>(default_args);
        Integer argc = sizeof(default_args)/sizeof(default_args[0]) - 1;

        MfeConfig = exm::testing::Config::SchedulingFIFO_PrioMinMINUSOne;

        StdReturnType rv = em->ParseArguments(argc, argv);
        ASSERT_EQ(rv, StdReturnType::OK);
        rv = em->start(ldr::getLoaderControl());

        ASSERT_NE(rv, StdReturnType::OK);
    }
    
    /// @page EM_Testcases
	/// @{
	/// @verbatim embed:rst:leading-slashes
	/// **Test case: EM scheduling - Successfully set FIFO scheduling to minimum priority**
	///                                                                                                           
	/// @endverbatim
	/// @}
	/// @test EM scheduling - Successfully set FIFO scheduling to minimum priority
    TEST_F(T_ExecutionManager, SchedulingFIFO_PrioMin)
    {
        char** argv = const_cast<char**>(default_args);
        Integer argc = sizeof(default_args)/sizeof(default_args[0]) - 1;

        MfeConfig = exm::testing::Config::SchedulingFIFO_PrioMin;

        StdReturnType rv = em->ParseArguments(argc, argv);
        ASSERT_EQ(rv, StdReturnType::OK);
        rv = em->start(ldr::getLoaderControl());
        ASSERT_EQ(rv, StdReturnType::OK);

        int sch_policy;
        int sch_priority;
        getSchedulerInformation(sch_policy, sch_priority);

        ASSERT_EQ(sch_policy, exm::testing::SchedulingFIFO_PrioMin_p.sch_policy);
        ASSERT_EQ(sch_priority, exm::testing::SchedulingFIFO_PrioMin_p.sch_priority);


    }
    
    /// @page EM_Testcases
	/// @{
	/// @verbatim embed:rst:leading-slashes
	/// **Test case: EM scheduling - Successfully set FIFO scheduling to maximum priority**
	///                                                                                                           
	/// @endverbatim
	/// @}
	/// @test EM scheduling - Successfully set FIFO scheduling to maximum priority
    TEST_F(T_ExecutionManager, SchedulingFIFO_PrioMax)
    {
        char** argv = const_cast<char**>(default_args);
        Integer argc = sizeof(default_args)/sizeof(default_args[0]) - 1;

        MfeConfig = exm::testing::Config::SchedulingFIFO_PrioMax;

        StdReturnType rv = em->ParseArguments(argc, argv);
        ASSERT_EQ(rv, StdReturnType::OK);
        rv = em->start(ldr::getLoaderControl());

        int sch_policy;
        int sch_priority;
        getSchedulerInformation(sch_policy, sch_priority);

        ASSERT_EQ(sch_policy, exm::testing::SchedulingFIFO_PrioMax_p.sch_policy);
        ASSERT_EQ(sch_priority, exm::testing::SchedulingFIFO_PrioMax_p.sch_priority);

        ASSERT_EQ(rv, StdReturnType::OK);
    }
    
    /// @page EM_Testcases
	/// @{
	/// @verbatim embed:rst:leading-slashes
	/// **Test case: EM scheduling - Priority value for FIFO is too high**
	///                                                                                                           
	/// @endverbatim
	/// @}
	/// @test EM scheduling - Priority value for FIFO is too high
    TEST_F(T_ExecutionManager, SchedulingFIFO_PrioMaxPLUSone)
    {
        char** argv = const_cast<char**>(default_args);
        Integer argc = sizeof(default_args)/sizeof(default_args[0]) - 1;

        MfeConfig = exm::testing::Config::SchedulingFIFO_PrioMaxPLUSone;

        StdReturnType rv = em->ParseArguments(argc, argv);
        ASSERT_EQ(rv, StdReturnType::OK);
        rv = em->start(ldr::getLoaderControl());

        ASSERT_NE(rv, StdReturnType::OK);
    }
    
    /// @page EM_Testcases
    /// @{
    /// @verbatim embed:rst:leading-slashes
    /// **Test case: EM scheduling - Priority value for RR is negative**
    ///                                                                                                           
    /// @endverbatim
    /// @}
    /// @test EM scheduling - Priority value for RR is negative
    TEST_F(T_ExecutionManager, SchedulingRR_PrioNegative)
    {
        char** argv = const_cast<char**>(default_args);
        Integer argc = sizeof(default_args)/sizeof(default_args[0]) - 1;

        MfeConfig = exm::testing::Config::SchedulingRR_PrioNegative;

        StdReturnType rv = em->ParseArguments(argc, argv);
        ASSERT_EQ(rv, StdReturnType::OK);
        rv = em->start(ldr::getLoaderControl());

        ASSERT_NE(rv, StdReturnType::OK);
    }

   	/// @page EM_Testcases
	/// @{
	/// @verbatim embed:rst:leading-slashes
	/// **Test case: EM scheduling - Priority value for RR is too low**
	///                                                                                                           
	/// @endverbatim
	/// @}
	/// @test EM scheduling - Priority value for RR is too low
    TEST_F(T_ExecutionManager, SchedulingRR_PrioMinMINUSOne)
    {
        char** argv = const_cast<char**>(default_args);
        Integer argc = sizeof(default_args)/sizeof(default_args[0]) - 1;

        MfeConfig = exm::testing::Config::SchedulingRR_PrioMinMINUSOne;

        StdReturnType rv = em->ParseArguments(argc, argv);
        ASSERT_EQ(rv, StdReturnType::OK);
        rv = em->start(ldr::getLoaderControl());

        ASSERT_NE(rv, StdReturnType::OK);
    }

   	/// @page EM_Testcases
	/// @{
	/// @verbatim embed:rst:leading-slashes
	/// **Test case: EM scheduling - Successfully set RR scheduling to minimum priority**
	///                                                                                                           
	/// @endverbatim
	/// @}
	/// @test EM scheduling - Successfully set RR scheduling to minimum priority
    TEST_F(T_ExecutionManager, SchedulingRR_PrioMin)
    {
        char** argv = const_cast<char**>(default_args);
        Integer argc = sizeof(default_args)/sizeof(default_args[0]) - 1;

        MfeConfig = exm::testing::Config::SchedulingRR_PrioMin;

        StdReturnType rv = em->ParseArguments(argc, argv);
        ASSERT_EQ(rv, StdReturnType::OK);
        rv = em->start(ldr::getLoaderControl());

        int sch_policy;
        int sch_priority;
        getSchedulerInformation(sch_policy, sch_priority);

        ASSERT_EQ(sch_policy, exm::testing::SchedulingRR_PrioMin_p.sch_policy);
        ASSERT_EQ(sch_priority, exm::testing::SchedulingRR_PrioMin_p.sch_priority);

        ASSERT_EQ(rv, StdReturnType::OK);
    }

    /// @page EM_Testcases
    /// @{
    /// @verbatim embed:rst:leading-slashes
    /// **Test case: EM scheduling - Successfully set RR scheduling to maximum priority**
    ///                                                                                                           
    /// @endverbatim
    /// @}
    /// @test EM scheduling - Successfully set RR scheduling to maximum priority
    TEST_F(T_ExecutionManager, SchedulingRR_PrioMax)
    {
        char** argv = const_cast<char**>(default_args);
        Integer argc = sizeof(default_args)/sizeof(default_args[0]) - 1;

        MfeConfig = exm::testing::Config::SchedulingRR_PrioMax;

        StdReturnType rv = em->ParseArguments(argc, argv);
        ASSERT_EQ(rv, StdReturnType::OK);
        rv = em->start(ldr::getLoaderControl());

        int sch_policy;
        int sch_priority;
        getSchedulerInformation(sch_policy, sch_priority);

        ASSERT_EQ(sch_policy, exm::testing::SchedulingRR_PrioMax_p.sch_policy);
        ASSERT_EQ(sch_priority, exm::testing::SchedulingRR_PrioMax_p.sch_priority);

        ASSERT_EQ(rv, StdReturnType::OK);
    }

   	/// @page EM_Testcases
	/// @{
	/// @verbatim embed:rst:leading-slashes
	/// **Test case: EM scheduling - Priority value for RR is too high**
	///                                                                                                           
	/// @endverbatim
	/// @}
	/// @test EM scheduling - Priority value for RR is too high
    TEST_F(T_ExecutionManager, SchedulingRR_PrioMaxPLUSone)
    {
        char** argv = const_cast<char**>(default_args);
        Integer argc = sizeof(default_args)/sizeof(default_args[0]) - 1;

        MfeConfig = exm::testing::Config::SchedulingRR_PrioMaxPLUSone;

        StdReturnType rv = em->ParseArguments(argc, argv);
        ASSERT_EQ(rv, StdReturnType::OK);
        rv = em->start(ldr::getLoaderControl());

        ASSERT_NE(rv, StdReturnType::OK);
    }

   	/// @page EM_Testcases
	/// @{
	/// @verbatim embed:rst:leading-slashes
	/// **Test case: EM scheduling - Priority value for OTHER is negative**
	///                                                                                                           
	/// @endverbatim
	/// @}
	/// @test EM scheduling - Priority value for OTHER is negative
    TEST_F(T_ExecutionManager, SchedulingOTHER_PrioNegative)
    {
        char** argv = const_cast<char**>(default_args);
        Integer argc = sizeof(default_args)/sizeof(default_args[0]) - 1;

        MfeConfig = exm::testing::Config::SchedulingOTHER_PrioNegative;

        StdReturnType rv = em->ParseArguments(argc, argv);
        ASSERT_EQ(rv, StdReturnType::OK);
        rv = em->start(ldr::getLoaderControl());

        ASSERT_NE(rv, StdReturnType::OK);
    }

   	/// @page EM_Testcases
	/// @{
	/// @verbatim embed:rst:leading-slashes
	/// **Test case: EM scheduling - Priority value for OTHER is too low**
	///                                                                                                           
	/// @endverbatim
	/// @}
	/// @test EM scheduling - Priority value for OTHER is too low
    TEST_F(T_ExecutionManager, SchedulingOTHER_PrioMinMINUSOne)
    {
        char** argv = const_cast<char**>(default_args);
        Integer argc = sizeof(default_args)/sizeof(default_args[0]) - 1;

        MfeConfig = exm::testing::Config::SchedulingOTHER_PrioMinMINUSOne;

        StdReturnType rv = em->ParseArguments(argc, argv);
        ASSERT_EQ(rv, StdReturnType::OK);
        rv = em->start(ldr::getLoaderControl());

        ASSERT_NE(rv, StdReturnType::OK);
    }

   	/// @page EM_Testcases
	/// @{
	/// @verbatim embed:rst:leading-slashes
	/// **Test case: EM scheduling - Successfully set OTHER scheduling to minimum priority**
	///                                                                                                           
	/// @endverbatim
	/// @}
	/// @test EM scheduling - Successfully set OTHER scheduling to minimum priority
    TEST_F(T_ExecutionManager, SchedulingOTHER_PrioMin)
    {
        char** argv = const_cast<char**>(default_args);
        Integer argc = sizeof(default_args)/sizeof(default_args[0]) - 1;

        MfeConfig = exm::testing::Config::SchedulingOTHER_PrioMin;

        StdReturnType rv = em->ParseArguments(argc, argv);
        ASSERT_EQ(rv, StdReturnType::OK);
        rv = em->start(ldr::getLoaderControl());

        int sch_policy;
        int sch_priority;
        getSchedulerInformation(sch_policy, sch_priority);

        ASSERT_EQ(sch_policy, exm::testing::SchedulingOTHER_PrioMin_p.sch_policy);
        ASSERT_EQ(sch_priority, exm::testing::SchedulingOTHER_PrioMin_p.sch_priority);

        ASSERT_EQ(rv, StdReturnType::OK);
    }

   	/// @page EM_Testcases
	/// @{
	/// @verbatim embed:rst:leading-slashes
	/// **Test case: EM scheduling - Successfully set OTHER scheduling to maximum priority**
	///                                                                                                           
	/// @endverbatim
	/// @}
	/// @test EM scheduling - Successfully set OTHER scheduling to maximum priority
    TEST_F(T_ExecutionManager, SchedulingOTHER_PrioMax)
    {
        char** argv = const_cast<char**>(default_args);
        Integer argc = sizeof(default_args)/sizeof(default_args[0]) - 1;

        MfeConfig = exm::testing::Config::SchedulingOTHER_PrioMax;

        StdReturnType rv = em->ParseArguments(argc, argv);
        ASSERT_EQ(rv, StdReturnType::OK);
        rv = em->start(ldr::getLoaderControl());

        int sch_policy;
        int sch_priority;
        getSchedulerInformation(sch_policy, sch_priority);

        ASSERT_EQ(sch_policy, exm::testing::SchedulingOTHER_PrioMax_p.sch_policy);
        ASSERT_EQ(sch_priority, exm::testing::SchedulingOTHER_PrioMax_p.sch_priority);

        ASSERT_EQ(rv, StdReturnType::OK);
    }

   	/// @page EM_Testcases
	/// @{
	/// @verbatim embed:rst:leading-slashes
	/// **Test case: EM scheduling - Priority value for OTHER is too high**
	///                                                                                                           
	/// @endverbatim
	/// @}
	/// @test EM scheduling - Priority value for OTHER is too high
    TEST_F(T_ExecutionManager, SchedulingOTHER_PrioMaxPLUSone)
    {
        char** argv = const_cast<char**>(default_args);
        Integer argc = sizeof(default_args)/sizeof(default_args[0]) - 1;

        MfeConfig = exm::testing::Config::SchedulingOTHER_PrioMaxPLUSone;

        StdReturnType rv = em->ParseArguments(argc, argv);
        ASSERT_EQ(rv, StdReturnType::OK);
        rv = em->start(ldr::getLoaderControl());

        ASSERT_NE(rv, StdReturnType::OK);
    }

   	/// @page EM_Testcases
	/// @{
	/// @verbatim embed:rst:leading-slashes
	/// **Test case: EM scheduling - return value of get_em_sched() function is neither "OK" nor "NOT_APPLICABLE**
	///                                                                                                           
	/// @endverbatim
	/// @}
	/// @test EM scheduling - return value of get_em_sched() function is neither "OK" nor "NOT_APPLICABLE"
    TEST_F(T_ExecutionManager, SchedulingBADReturntype)
    {
        char** argv = const_cast<char**>(default_args);
        Integer argc = sizeof(default_args)/sizeof(default_args[0]) - 1;

        MfeConfig = exm::testing::Config::SchedulingBADReturntype;

        StdReturnType rv = em->ParseArguments(argc, argv);
        ASSERT_EQ(rv, StdReturnType::OK);
        rv = em->start(ldr::getLoaderControl());

        ASSERT_NE(rv, StdReturnType::OK);
    }

   	/// @page EM_Testcases
	/// @{
	/// @verbatim embed:rst:leading-slashes
	/// **Test case: EM scheduling - Don't change any setting of the exmd**
	///                                                                                                           
	/// @endverbatim
	/// @}
	/// @test EM scheduling - Don't change any setting of the exmd
    TEST_F(T_ExecutionManager, SchedulingNOTAPPLICABLE)
    {
        char** argv = const_cast<char**>(default_args);
        Integer argc = sizeof(default_args)/sizeof(default_args[0]) - 1;

        MfeConfig = exm::testing::Config::SchedulingNOTAPPLICABLE;

        int sch_policy_previous;
        int sch_priority_previous;
        getSchedulerInformation(sch_policy_previous, sch_priority_previous);

        StdReturnType rv = em->ParseArguments(argc, argv);
            ASSERT_EQ(rv, StdReturnType::OK);
            rv = em->start(ldr::getLoaderControl());

        int sch_policy;
        int sch_priority;
        getSchedulerInformation(sch_policy, sch_priority);

        ASSERT_EQ(sch_policy, sch_policy_previous);
        ASSERT_EQ(sch_priority, sch_priority_previous);

        ASSERT_EQ(rv, StdReturnType::OK);
    }

   	/// @page EM_Testcases
	/// @{
	/// @verbatim embed:rst:leading-slashes
	/// **Test case: GetNew fails**
	///                                                                                                           
	/// @endverbatim
	/// @}
	/// @test GetNew fails
    TEST_F(T_ExecutionManager, StartupTimeout_ErrorOnGetNew)
    {
        char** argv = const_cast<char**>(default_args);
        Integer argc = sizeof(default_args)/sizeof(default_args[0]) - 1;

        MfeConfig = exm::testing::Config::BasicInstall;

        StdReturnType rv =  StdReturnType::GENERAL_ERROR;

        rv = em->ParseArguments(argc, argv);
        ASSERT_EQ(rv, StdReturnType::OK);

        ON_CALL(timeoutServer, GetNew(::testing::_))
                .WillByDefault(DoAll(::testing::SetArgPointee<0>(&timeout), ::testing::Return(StdReturnType::GENERAL_ERROR)));

        rv = em->start(ldr::getLoaderControl());
        ASSERT_NE(rv, StdReturnType::OK);

    }

   	/// @page EM_Testcases
	/// @{
	/// @verbatim embed:rst:leading-slashes
	/// **Test case: GetNew succeeds, timeout "Start" fails**
	///                                                                                                           
	/// @endverbatim
	/// @}
	/// @test GetNew succeeds, timeout "Start" fails
    TEST_F(T_ExecutionManager, StartupTimeout_StartTimeoutFails)
    {
        char** argv = const_cast<char**>(default_args);
        Integer argc = sizeof(default_args)/sizeof(default_args[0]) - 1;

        MfeConfig = exm::testing::Config::BasicInstall;

        StdReturnType rv =  StdReturnType::GENERAL_ERROR;

        rv = em->ParseArguments(argc, argv);
        ASSERT_EQ(rv, StdReturnType::OK);

        ON_CALL(timeout, Start(::testing::_, ::testing::_, ::testing::_))
                                    .WillByDefault(::testing::Return(StdReturnType::GENERAL_ERROR));

        rv = em->start(ldr::getLoaderControl());
        ASSERT_NE(rv, StdReturnType::OK);
    }

   	/// @page EM_Testcases
	/// @{
	/// @verbatim embed:rst:leading-slashes
	/// **Test case: GetNew succeeds, timeout fires**
	///                                                                                                           
	/// @endverbatim
	/// @}
	/// @test GetNew succeeds, timeout fires
    TEST_F(T_ExecutionManager, StartupTimeout_Timeout)
    {
        char** argv = const_cast<char**>(default_args);
        Integer argc = sizeof(default_args)/sizeof(default_args[0]) - 1;
        timeout_notif = nullptr;
        void* app_inst = nullptr;

        MfeConfig = exm::testing::Config::BasicInstall;

        StdReturnType rv = StdReturnType::GENERAL_ERROR;

        rv = em->ParseArguments(argc, argv);
        ASSERT_EQ(rv, StdReturnType::OK);

        EXPECT_CALL(timeout, Start(::testing::_, ::testing::_, ::testing::_))
                    .Times(1)
                    .WillRepeatedly(DoAll(::testing::SaveRefPointee<1>(&timeout_notif),
                            ::testing::SaveArg<2>(&app_inst),
                            ::testing::Return(StdReturnType::OK)));

        rv = em->start(ldr::getLoaderControl());
        ASSERT_EQ(rv, StdReturnType::OK);

        // Check the global variable if we got a critical error of type TIMEOUT (gets set in the ErrorHook)
        ASSERT_EQ(criticalErrorCounter, 0);
        timeout_notif->TimeoutNotification(app_inst);
        ASSERT_NE(criticalErrorCounter, 0);
    }
}
} /* all namespaces */
