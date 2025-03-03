//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2018 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/*! \file      T_PRD_FDS.cpp
 *  \brief     PRD+FDS Test Cases
 *  \copyright Robert Bosch GmbH  2018
 *  \author    Arnaud Riess
 */

#include "gtest/gtest.h"
#include "ExpectationsWrapper.hpp"

#include "fds/FileDescriptorServer.hpp"       // component under test
#include "fds/FileDescriptorServerConfig.hpp" // component under test

#include "mocks/Mock_ICriticalError.hpp"
#include "mocks/Mock_IProcess.hpp"
#include "mocks/Mock_IExecInstanceStaticDataAccessor.hpp"
#include "mocks/Mock_IResoureGroupStaticDataAccessor.hpp"

#include <pthread.h>
#include <fcntl.h>
#include <unistd.h>
#include <limits.h>
#include <errno.h>
#include <string.h>
#include "prd/ProcessDriver.hpp"              // component under test
static constexpr uint8_t DIRSIZE = 100U;
namespace exm
{
namespace testing
{

/// @brief  Fixture for PRD component testing
class T_PRD_FDS: public ::testing::Test
{
public:
    /*! \brief APL Test Constructor
     *
     */
    T_PRD_FDS():
            criticalError(),
            iprocess(),
            statDataAccessor(),
            fdServer(),
            prd(criticalError, fdServer, fdServer, statDataAccessor, iresGrpstat)
    {

    }

    /*! \brief APL Set State Test Destructor
     *
     */
    virtual ~T_PRD_FDS()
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
        ExpectResourceGroupMocks();
        StdReturnType ret;
        EXPECT_CALL(iresGrpstat, GetWindowSize()).Times(1).WillOnce(::testing::Return(100));

        ret = prd.start(&iprocess, nullptr);
        ASSERT_EQ(ret, StdReturnType::OK);
    }

    /*! \brief TearDown Test Fixture
     *
     *  This is called for every test fixture (TEST_F) after the test body execution
     *
     *  \return void
     */
    virtual void TearDown()
    {
        StdReturnType ret;

        ret = prd.cancel();
        ASSERT_EQ(ret, StdReturnType::OK);

        ret = prd.join();
        ASSERT_EQ(ret, StdReturnType::OK);
    }

    void ExpectNoCriticalErrorReporting()
    {
        EXPECT_CALL(criticalError, report(::testing::_))
            .Times(0);
    }

    void ExpectNoReporting()
    {
        EXPECT_CALL(iprocess, running(::testing::_))
            .Times(0);
        EXPECT_CALL(iprocess, terminating(::testing::_))
            .Times(0);
        EXPECT_CALL(iprocess, terminated(::testing::_, ::testing::_, ::testing::_))
            .Times(0);
    }

    void ExpectReportRunning(AppInstId appId)
    {
        EXPECT_CALL(iprocess, running(::testing::Eq(appId)))
            .Times(1)
            .WillRepeatedly(::testing::InvokeWithoutArgs(&expectationWaiter, &ExpectationsWrapper::SignalOneCall));
        expectationWaiter.IncrementExpectationsBy(1);
    }

    void ExpectReportTerminating(AppInstId appId)
    {
        EXPECT_CALL(iprocess, terminating(::testing::Eq(appId)))
            .Times(1)
            .WillRepeatedly(::testing::InvokeWithoutArgs(&expectationWaiter, &ExpectationsWrapper::SignalOneCall));
        expectationWaiter.IncrementExpectationsBy(1);
    }

    void ExpectReportTerminated(AppInstId appId)
    {
        EXPECT_CALL(iprocess, terminated(::testing::Eq(appId), ::testing::Eq(apl::IProcess::AppTermState::TERM_SUCCESS), ::testing::_))
            .Times(1)
            .WillRepeatedly(::testing::InvokeWithoutArgs(&expectationWaiter, &ExpectationsWrapper::SignalOneCall));
        expectationWaiter.IncrementExpectationsBy(1);
    }

    void ExpectResourceGroupMocks()
    {
        machine_rgroup_mock.SetResourceGroupName("MachineResourceGroup");
        machine_rgroup_mock.SetResourceGroupId(ResourceGroupId::MACHINE_RESOURCEGROUP_ID);
        machine_rgroup_mock.SetRuntimeId(ResourceGroupDynId::MACHINE_RESOURCEGROUP_DYN_ID);

        EXPECT_CALL(iresGrpstat,GetResourceGroup(0U,::testing::_)).WillRepeatedly(::testing::DoAll(::testing::SetArgReferee<1>(machine_rgroup_mock), ::testing::Return(StdReturnType::OK)));
        EXPECT_CALL(iresGrpstat,GetNumberOfResourceGroups()).WillRepeatedly(::testing::Return(1));
    }

    /*! \brief Verify and clear all mock expectations
     *
     *  \return void
     */
    void VerifyAndClearAllExpectations()
    {
        ::testing::Mock::VerifyAndClearExpectations(&criticalError);
        ::testing::Mock::VerifyAndClearExpectations(&statDataAccessor);
        ::testing::Mock::VerifyAndClearExpectations(&iprocess);
        ::testing::Mock::VerifyAndClearExpectations(&iresGrpstat);
    }


    /*! \brief REP Interface Mock */
    Mock_ICriticalError criticalError;

    /*! \brief APL Interface Mock */
    Mock_IProcess iprocess;
    Mock_IExecInstanceStaticDataAccessor statDataAccessor;
    Mock_IResourceGroupStaticDataAccessor iresGrpstat;
    prd::ResourceGroupDyn machine_rgroup_mock;

    /*! \brief Component Under Test */
    fds::FileDescriptorServer fdServer;
    prd::ProcessDriver prd;
    utils::ExecInstanceAttr execInstanceAttr;

    const AppInstId AppId50 = static_cast<AppInstId>(50);
    const AppInstId AppId51 = static_cast<AppInstId>(51);

    ExpectationsWrapper expectationWaiter;

    void msleep(uint32_t ms)
    {
        usleep(1000*ms);
    }
    
    std::string EXECUTABLE_PATH_50 = "./dummy_app_prd_reporter";
    std::string EXECUTABLE_NAME_50 = "dummy_app_prd_reporter";
    std::string EXECUTABLE_PATH_51 = "./dummy_app_not_reporting";
    std::string EXECUTABLE_NAME_51 = "dummy_app_not_reporting";

    std::string WD_DEFAULT = "./";
    
   
private:

};


/*! \test DoNothing */
TEST_F(T_PRD_FDS, DoNothing)
{
    ExpectNoCriticalErrorReporting();
    ExpectNoReporting();

    // Do nothing, only constructor/start/cancel/join/destructor will be called.
}


/*! \test Spawn one process and wait for its report */
TEST_F(T_PRD_FDS, SpawnOneProcess)
{
    for(int i=0; i<10; i++)
    {
        StdReturnType ret;
        
        ExpectNoCriticalErrorReporting();
        ExpectNoReporting();
        
        utils::ApplicationInfo appinfo;
        const char* argv[]  = {"./dummy_app_prd_reporter"};
        const char* env[] = {"def"};

        EXPECT_CALL( statDataAccessor, GetProcessStaticAttributes(::testing::_, ::testing::_, ::testing::Gt(0U), ::testing::Gt(0U), ::testing::_))
            .WillOnce(
            ::testing::Invoke([&](AppInstId, size_t , uint8_t , uint8_t, utils::ProcessStaticAttributes& attr)
    
        {
       
            attr.execPath.TrySetNonEmptyStr(EXECUTABLE_PATH_50.c_str());
            attr.execName.TrySetNonEmptyStr(EXECUTABLE_NAME_50.c_str());
            
  
            attr.execCwd.TrySetNonEmptyStr(WD_DEFAULT.c_str());

            attr.argvCount = 1;

            attr.envCount = 1;

            attr.execArgv = const_cast<char**>(argv);
   
            attr.execEnvVars = const_cast<char**>(env);

            attr.appId = AppId50;

            return StdReturnType::OK;
        } ) );
        appinfo.isReporting = true;
        EXPECT_CALL( statDataAccessor, GetAppInfo(AppId50, ::testing::_) )
                .Times(1)
                .WillOnce( ::testing::DoAll(
                                ::testing::SetArgReferee<1>(appinfo),
                                ::testing::Return(StdReturnType::OK)
                            ) );
        

        ExpectReportRunning(AppId50);
        ExpectReportTerminating(AppId50);
        ExpectReportTerminated(AppId50);
        ExpectResourceGroupMocks();

        ret = prd.spawn(AppId50, true);
        ASSERT_EQ(ret, StdReturnType::OK);
        
        expectationWaiter.StartWaiting(60000);
        VerifyAndClearAllExpectations();
    }
}


/*! \test Spawn one process and wait for its report */
TEST_F(T_PRD_FDS, SpawnOneProcessNotReporting)
{
    for(int i=0; i<10; i++)
    {
        StdReturnType ret;
        
        ExpectNoCriticalErrorReporting();
        utils::ApplicationInfo appinfo;
        const char* argv[]  = {"./dummy_app_not_reporting"};
        const char* env[] = {"def"};

        EXPECT_CALL( statDataAccessor, GetProcessStaticAttributes(::testing::_, ::testing::_, ::testing::Gt(0U), ::testing::Gt(0U), ::testing::_))
            .WillOnce(
            ::testing::Invoke([&](AppInstId, size_t , uint8_t , uint8_t, utils::ProcessStaticAttributes& attr)
    
       {
       
            attr.execPath.TrySetNonEmptyStr(EXECUTABLE_PATH_51.c_str());
            attr.execName.TrySetNonEmptyStr(EXECUTABLE_NAME_51.c_str());
            

            attr.execCwd.TrySetNonEmptyStr(WD_DEFAULT.c_str());

            attr.argvCount = 1;

            attr.envCount = 1;

            attr.execArgv = const_cast<char**>(argv);
        
            attr.execEnvVars = const_cast<char**>(env);

            attr.appId = AppId51;

        return StdReturnType::OK;
        } ) );
        appinfo.isReporting = false;
                EXPECT_CALL( statDataAccessor, GetAppInfo(AppId51, ::testing::_) )
                .Times(1)
                .WillOnce( ::testing::DoAll(
                                ::testing::SetArgReferee<1>(appinfo),
                                ::testing::Return(StdReturnType::OK)
                            ) );
        

        ExpectReportRunning(AppId51);
        ExpectReportTerminating(AppId51);
        ExpectReportTerminated(AppId51);
        ExpectResourceGroupMocks();

        ret = prd.spawn(AppId51, false);
        ASSERT_EQ(ret, StdReturnType::OK);
        
        expectationWaiter.StartWaiting(60000);
        VerifyAndClearAllExpectations();
    }
}

}
}
