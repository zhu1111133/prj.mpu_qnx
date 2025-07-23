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

#include "../../common/gmock_extra_action.hpp"

// Early includes of classes, for which we need to access private members
#define private public
#define protected public
#include "utils/Expectations.hpp"
#undef private
#undef protected


#include "ErrorMonitor.hpp"
#include "Test_Config.hpp"
#define private public
#define protected public
#include "em/ExecutionManagerFull.hpp"
#undef private
#undef protected

#include "ldr/Loader.hpp"
#include "test_support.hpp"
#include "gtest/gtest.h"
#include "TestMacros.hpp"

#include "VersionInfo_RbExmd.h"

#include "mocks/Mock_IEarlyAppAccessor.hpp"
#include "mocks/Mock_ILoaderControl.hpp"
#include "mocks/Mock_ITimeout.hpp"
#include "mocks/Mock_ITimeoutNotificator.hpp"
#include "mocks/Mock_ITimeoutServer.hpp"

#include "function_replacement/CondVar.hpp"
#include "function_replacement/Mutex.hpp"
#include "function_replacement/Pipe.hpp"
#include "function_replacement/Stdio.hpp"
#include "function_replacement/Thread.hpp"


namespace exm
{
namespace testing
{

/*! \class    ExecutionManager
 *  \brief    Fixture for component testing of the ExecutionManager
 */

class T_ExecutionManagerMocked : public ::testing::Test
{
public:
    T_ExecutionManagerMocked()
        : timeoutServer(), timeout_notif(nullptr), em(new em::ExecutionManagerFull(timeoutServer))
    {
    }

    ~T_ExecutionManagerMocked() { delete em; }

    /*! \brief SetUp Test Fixture
     *
     *  This is called for every test fixture (TEST_F) before the test body execution
     *
     *  \return void
     */
    virtual void SetUp()
    {
        // getopt() uses global variables, optind needs to be reset to "1" if getopt to be used more
        // than once
        optind = 1;
        ON_CALL(timeout, Cancel()).WillByDefault(::testing::Return(StdReturnType::OK));
        ON_CALL(timeout, Start(::testing::_, ::testing::_, ::testing::NotNull()))
            .WillByDefault(::testing::Return(StdReturnType::OK));
        ON_CALL(timeoutServer, GetNew(::testing::NotNull()))
            .WillByDefault(
                DoAll(::testing::SetArgPointee<0>(&timeout), ::testing::Return(StdReturnType::OK)));
        // The counter for critical errors shall be set to "0"
        criticalErrorCounter = 0;

        ON_CALL(loader, get_em_sched(::testing::_, ::testing::_))
            .WillByDefault(::testing::Invoke(
                [](Integer&, sched_param&) { return StdReturnType::NOT_APPLICABLE; }));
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
        ///////////////////////  We are receiveing an error text when running the em component test
        /// at the moment,
        ///////////////////////  because we are calling cancel() and join() here and in the tear
        /// down function
        em->cancel();
        em->join();
        //////////////////////////
    }

    ::testing::NiceMock<Mock_ITimeoutServer> timeoutServer;
    ::testing::NiceMock<Mock_ITimeout> timeout;
    ::testing::NiceMock<Mock_ILoaderControl> loader;
    utils::ITimeoutNotificator* timeout_notif;

    em::ExecutionManagerFull* em;
};

TEST_F(T_ExecutionManagerMocked, Empty) {}

/// @page EM_Testcases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Too many SM**
///                                                                                                           
/// @endverbatim
/// @}
TEST_F(T_ExecutionManagerMocked, TooManySM)
{
    int argc = 3;
    char argv0[] = "exmd";
    char argv1[] = "-t";
    char argv2[] = "50000";
    char* const argv[] = { argv0, argv1, argv2, nullptr };
    auto rv = em->ParseArguments(argc, argv);
    ASSERT_EQ(rv, StdReturnType::OK);

    ON_CALL(loader, start(::testing::_))
        .WillByDefault(::testing::Invoke([](ldr::ILoaderRegistrar& reg) {
            auto fgid = reg.FuncGroup_GetOrCreate("MachineFG");
            auto fgsid = reg.FuncGroupState_GetOrCreate("Startup", fgid);

            auto sm = reg.getNewInstance();
            sm->init("sm", "/some/path");
            sm->setRoleAsSM();
            sm->AddToFunctionGroupState(fgid, fgsid);
            reg.registerInstance(sm);

            auto sm2 = reg.getNewInstance();
            sm2->init("sm2", "/some/path");
            sm2->setRoleAsSM();
            sm2->AddToFunctionGroupState(fgid, fgsid);
            reg.registerInstance(sm2);

            return StdReturnType::OK;
        }));

    rv = em->start(loader);
    ASSERT_NE(rv, StdReturnType::OK);
}

/// @page EM_Testcases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Start without parse arguments**
///                                                                                                           
/// @endverbatim
/// @}
TEST_F(T_ExecutionManagerMocked, StartWithoutParseArg)
{
    ON_CALL(loader, start(::testing::_))
        .WillByDefault(::testing::Invoke([](ldr::ILoaderRegistrar&) { return StdReturnType::OK; }));

    auto rv = em->start(loader);
    ASSERT_NE(rv, StdReturnType::OK);
}

/// @page EM_Testcases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Cancel without start**
///                                                                                                           
/// @endverbatim
/// @}
TEST_F(T_ExecutionManagerMocked, CancelWithoutStart)
{
    int argc = 3;
    char argv0[] = "exmd";
    char argv1[] = "-t";
    char argv2[] = "50000";
    char* const argv[] = { argv0, argv1, argv2, nullptr };
    auto rv = em->ParseArguments(argc, argv);
    ASSERT_EQ(rv, StdReturnType::OK);

    ON_CALL(loader, start(::testing::_))
        .WillByDefault(::testing::Invoke([](ldr::ILoaderRegistrar&) { return StdReturnType::OK; }));

    em->cancel();
}

/// @page EM_Testcases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Wrong option in arguments**
///                                                                                                           
/// @endverbatim
/// @}
TEST_F(T_ExecutionManagerMocked, wrongOption)
{
    int argc = 3;
    char argv0[] = "exmd";
    char argv1[] = "-x";
    char argv2[] = "-z";
    char* const argv[] = { argv0, argv1, argv2, nullptr };
    auto rv = em->ParseArguments(argc, argv);
    ASSERT_NE(rv, StdReturnType::OK);
}

/// @page EM_Testcases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Make all thread fail**
///                                                                                                           
/// @endverbatim
/// @}
TEST_F(T_ExecutionManagerMocked, makeAllThreadFail)
{
    ON_CALL(loader, start(::testing::_))
        .WillByDefault(::testing::Invoke([](ldr::ILoaderRegistrar& reg) {
            auto fgid = reg.FuncGroup_GetOrCreate("MachineFG");
            auto fgsid = reg.FuncGroupState_GetOrCreate("Startup", fgid);

            auto sm2 = reg.getNewInstance();
            sm2->init("sm2", "/some/path");
            sm2->setRoleAsSM();
            sm2->AddToFunctionGroupState(fgid, fgsid);
            reg.registerInstance(sm2);

            return StdReturnType::OK;
        }));

    for (int i = 1; i < 6; i++)
    {
        FailThreadCreateIn(i);
        optind = 1;
        em->cancel();
        em->join();
        delete em;
        em = new em::ExecutionManagerFull(timeoutServer);

        int argc = 4;
        char argv0[] = "exmd";
        char argv1[] = "-t";
        char argv2[] = "50000";
        char* const argv[] = { argv0, argv1, argv2, nullptr };
        auto rv = em->ParseArguments(argc, argv);
        ASSERT_EQ(rv, StdReturnType::OK);

        rv = em->start(loader);
        ASSERT_NE(rv, StdReturnType::OK);
    }
}

/// @page EM_Testcases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Make all pipes to fail**
///                                                                                                           
/// @endverbatim
/// @}
TEST_F(T_ExecutionManagerMocked, makeAllPipeFail)
{
    ON_CALL(loader, start(::testing::_))
        .WillByDefault(::testing::Invoke([](ldr::ILoaderRegistrar& reg) {
            auto fgid = reg.FuncGroup_GetOrCreate("MachineFG");
            auto fgsid = reg.FuncGroupState_GetOrCreate("Startup", fgid);

            auto sm2 = reg.getNewInstance();
            sm2->init("sm2", "/some/path");
            sm2->setRoleAsSM();
            sm2->AddToFunctionGroupState(fgid, fgsid);
            reg.registerInstance(sm2);

            auto ecu = reg.getNewInstance();
            ecu->init("ecu", "/some/path");
            ecu->setRoleAsECUCFG();
            ecu->AddToFunctionGroupState(fgid, fgsid);
            reg.registerInstance(ecu);

            return StdReturnType::OK;
        }));

    for (int i = 1; i < 6; i++)
    {
        FailPipeIn(i);
        optind = 1;
        em->cancel();
        em->join();
        delete em;
        em = new em::ExecutionManagerFull(timeoutServer);

        int argc = 3;
        char argv0[] = "exmd";
        char argv1[] = "-t";
        char argv2[] = "50000";
        char* const argv[] = { argv0, argv1, argv2, nullptr };
        auto rv = em->ParseArguments(argc, argv);
        ASSERT_EQ(rv, StdReturnType::OK);

        rv = em->start(loader);
        ASSERT_NE(rv, StdReturnType::OK);
    }
}

/// @test Fail PipesForRole in subfunction GetListOfAppByRole
/// @page EM_Testcases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Fail PipesForRole in subfunction GetListOfAppByRole**
///                                                                                                           
/// @endverbatim
/// @}
TEST_F(T_ExecutionManagerMocked, PipesForRole_Fail_GetListOfAppByRole)
{
    Mock_IEarlyAppAccessor mockEarlyAppAccessor;
    exm::fds::FileDescriptorServer fds;
    utils::AppRole appRole;
    utils::Pipe rxPipe;
    const char* rxPipeName = "rxPipe";
    utils::Pipe txPipe;
    const char* txPipeName = "txPipe";

    EXPECT_CALL(mockEarlyAppAccessor, GetListOfAppByRole(::testing::_, ::testing::_))
        .WillOnce(::testing::Return(StdReturnType::GENERAL_ERROR));

    ASSERT_ERR(em::ExecutionManagerFull::PipesForRole(
        mockEarlyAppAccessor,
        fds,
        appRole,
        rxPipe,
        rxPipeName,
        txPipe,
        txPipeName
    ));
}

/// @test Fail StartEMUserMode due to circular process dependency
/// @page EM_Testcases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Fail StartEMUserMode due to circular process dependency**
///                                                                                                           
/// @endverbatim
/// @}
TEST_F(T_ExecutionManagerMocked, StartEMUserMode_Fail_Verifier)
{
    em->timeoutValue = 1;

    ldr::InstanceIf* A = em->mfeObject.getNewInstance("A", "A");
    ASSERT_NE(A, nullptr);

    ldr::InstanceIf* B = em->mfeObject.getNewInstance("B", "B");
    ASSERT_NE(B, nullptr);

    ASSERT_EQ(A->add_dependency(B, ldr::Dependency::Type::RUNNING), 0);
    ASSERT_EQ(B->add_dependency(A, ldr::Dependency::Type::RUNNING), 0);

    ASSERT_EQ(em->mfeObject.registerInstance(A), 0);
    ASSERT_EQ(em->mfeObject.registerInstance(B), 0);

    ASSERT_ERR(em->StartEMUserMode());
}

/// @test Fail StartServices in subfunction IncrementExpectationsBy due to invalidated Expectations object
/// @page EM_Testcases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Fail StartServices in subfunction IncrementExpectationsBy due to invalidated Expectations object**
///                                                                                                           
/// @endverbatim
/// @}
TEST_F(T_ExecutionManagerMocked, StartServices_Fail_IncrementExpectations)
{
    utils::Pipe rxPipe;
    utils::Pipe txPipe;
    utils::Pipe internalPipe;
    bool skipFgCtrl = false;

    em->waitForStartup.wasCreated = false;

    ASSERT_ERR(em->StartServices(
        rxPipe,
        txPipe,
        internalPipe,
        skipFgCtrl
    ));
}


/// @page EM_Testcases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Fail StartServices in StartWaiting**
///                                                                                                           
/// @endverbatim
/// @}
TEST_F(T_ExecutionManagerMocked, StartServices_Fail_StartWaiting)
{
    utils::Pipe rxPipe;
    utils::Pipe txPipe;
    utils::Pipe internalPipe;
    bool skipFgCtrl = false;

    auto fgid = em->mfeObject.FuncGroup_GetOrCreate("MachineFG");
    auto fgsid = em->mfeObject.FuncGroupState_GetOrCreate("Startup", fgid);
    (void)fgsid;
    ASSERT_OK(em->waitForStartup.IncrementExpectationsBy(1));

    FailCondTimedWaitIn(1);

    ASSERT_ERR(em->StartServices(
        rxPipe,
        txPipe,
        internalPipe,
        skipFgCtrl
    ));
}

}
} /* all namespaces */
