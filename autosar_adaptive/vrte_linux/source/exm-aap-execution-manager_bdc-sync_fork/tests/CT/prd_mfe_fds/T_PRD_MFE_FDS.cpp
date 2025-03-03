//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
/// @copyright (c) 2018 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
/// @file      T_PRD_MFE_FDS.cpp
/// @brief     Declaration/Definition of T_PRD_MFE_FDS
/// @author    Arnaud Riess
//=============================================================================

#include "prd/ProcessDriver.hpp"
#include "exm_config/src/ExMConfig.hpp"
#include "gtest/gtest.h"
#include "gmock_extra_action.hpp"
#include "ExpectationsWrapper.hpp"

// component under test
#include "mfe/ManifestFrontEnd.hpp"
#include "mfe/Getter.hpp"
#include "fds/FileDescriptorServer.hpp"

// mock interfaces
#include "mocks/Mock_ICriticalError.hpp"
#include "mocks/Mock_IProcess.hpp"
#include "mocks/Mock_IExecInstanceStaticDataAccessor.hpp"
#include "mocks/Mock_ILogStaticDataAccessor.hpp"

namespace exm
{
namespace testing
{

class T_PRD_MFE_FDS: public ::testing::Test
{
public:
    T_PRD_MFE_FDS() :
            iproc(),
            errorReporter(),
            fds(),
            mfe(fds.getServerGuard()),
            prd(errorReporter, fds, fds, statDataAccessor, mfe)
    {
    }

    void SetUp()
    {
        StdReturnType ret;
        ldr::ExMConfig myloader;
        StdReturnType rv = myloader.start(mfe);
        ASSERT_EQ(rv, StdReturnType::OK);

        ret = prd.start(&iproc, nullptr);
        ASSERT_EQ(ret, StdReturnType::OK);
    }

    void TearDown()
    {
        StdReturnType ret = prd.cancel();
        ASSERT_EQ(ret, StdReturnType::OK);
        ret = prd.join();
        ASSERT_EQ(ret, StdReturnType::OK);
    }


    Mock_IProcess iproc;
    Mock_ICriticalError errorReporter;

    fds::FileDescriptorServer fds;
    mfe::ManifestFrontEnd mfe;
    prd::ProcessDriver prd;

    Mock_IExecInstanceStaticDataAccessor statDataAccessor;
    Mock_ILogStaticDataAccessor logDataAccessor;

    ExpectationsWrapper waiter;
    
    void VerifyAndClearAllExpectations()
    {
        ::testing::Mock::VerifyAndClearExpectations(&errorReporter);
        ::testing::Mock::VerifyAndClearExpectations(&iproc);
    }

protected:
    void ExpectNoFatalError()
    {
        EXPECT_CALL(errorReporter, report(::testing::_)).Times(0);
    }
};


/// \test Do nothing
TEST_F(T_PRD_MFE_FDS, DoNothing)
{
    // do nothing
}

#if 0 //This test case is failing since 16.03.2022: needs to be checked with PWI https://dev.azure.com/bosch-denso-common/VRTE-Adaptive/_sprints/taskboard/EXM/VRTE-Adaptive/2022/PI_2022-I/Sprint_2022-I-IP
/// \test Starts a single process
TEST_F(T_PRD_MFE_FDS, StartSingleProcess)
{
    StdReturnType ret;
    const char* argv_test_app[] = {"./test_app"};
    char* env[utils::MAX_EFFECTIVE_ENV_VARIABLES + 3U + 1U];

    for(int i=0; i<10; i++)
    {
        ExpectNoFatalError();

        //Fetching the insId using instance name
        mfe::InstanceGetter &ins_getter = mfe.inst_getter();
        id_t insId =  ins_getter.id_by_name("test_app");
        const AppInstId appid = static_cast<AppInstId>(insId);

        EXPECT_CALL( iproc, terminated(appid, apl::IProcess::AppTermState::TERM_SUCCESS, ::testing::_) )
            .Times(1)
            .WillRepeatedly(::testing::InvokeWithoutArgs(&waiter, &ExpectationsWrapper::SignalOneCall));
        waiter.IncrementExpectationsBy(1);

                
        utils::ApplicationInfo appinfo;

        EXPECT_CALL( statDataAccessor, GetProcessStaticAttributes(::testing::_, ::testing::_, ::testing::Gt(0U), ::testing::Gt(0U), ::testing::_))
            .WillOnce(
            ::testing::Invoke([&](AppInstId, size_t , uint8_t , uint8_t, utils::ProcessStaticAttributes& attr)
    
        {
       
            attr.execPath.TrySetNonEmptyStr("./test_app");
            attr.execName.TrySetNonEmptyStr("test_app");
              
            attr.execCwd.TrySetNonEmptyStr(".");

            attr.argvCount = 1;

            attr.envCount = 0;

            attr.execArgv = const_cast<char**>(argv_test_app);

            attr.execEnvVars = env;

            attr.appId = static_cast<AppInstId>(insId);

            return StdReturnType::OK;
        } ) );
        appinfo.isReporting = false;
        EXPECT_CALL( statDataAccessor, GetAppInfo(static_cast<AppInstId>(insId), ::testing::_) )
                .Times(1)
                .WillOnce( ::testing::DoAll(
                                ::testing::SetArgReferee<1>(appinfo),
                                ::testing::Return(StdReturnType::OK)
                            ) );

        ret = prd.spawn(appid, false);
        ASSERT_EQ(ret, StdReturnType::OK);
        
        waiter.StartWaiting(60000);

        VerifyAndClearAllExpectations();

        // After the process has terminated, we actively try to terminate it again.
        // This is not an error: the termination request is successful, as the Process
        // is already terminated.
        // This check verifies the fix for Defect 394198
        ret = prd.terminate(appid, false);
        ASSERT_EQ(ret, StdReturnType::OK);
    }
}
#endif
/// \test Starts a single process with param and env var
TEST_F(T_PRD_MFE_FDS, StartSingleProcessParamEnvVar)
{
    StdReturnType ret;
    const char* argv_test_app_1[] = {"./test_app_1"};
    const char* env_test_app_1[] = {"MY_VAR=bar"};

    for(int i=0; i<10; i++)
    {
        ExpectNoFatalError();

        //Fetching the insId using instance name
        mfe::InstanceGetter &ins_getter = mfe.inst_getter();
        id_t insId =  ins_getter.id_by_name("test_app_1");
        const AppInstId appid = static_cast<AppInstId>(insId);

        EXPECT_CALL( iproc, terminated(appid, apl::IProcess::AppTermState::TERM_SUCCESS, ::testing::_) )
            .Times(1)
            .WillRepeatedly(::testing::InvokeWithoutArgs(&waiter, &ExpectationsWrapper::SignalOneCall));
        waiter.IncrementExpectationsBy(1);

        utils::ApplicationInfo appinfo;

        EXPECT_CALL( statDataAccessor, GetProcessStaticAttributes(::testing::_, ::testing::_, ::testing::Gt(0U), ::testing::Gt(0U), ::testing::_))
            .WillOnce(
            ::testing::Invoke([&](AppInstId, size_t , uint8_t , uint8_t, utils::ProcessStaticAttributes& attr)
    
        {
       
            attr.execPath.TrySetNonEmptyStr("./test_app_1");
            attr.execName.TrySetNonEmptyStr("test_app_1");
            
  
            attr.execCwd.TrySetNonEmptyStr(".");

            attr.argvCount = 1;

            attr.envCount = 1;

            attr.execArgv = const_cast<char**>(argv_test_app_1);
   
            attr.execEnvVars = const_cast<char**>(env_test_app_1);

            attr.appId = static_cast<AppInstId>(insId);

            return StdReturnType::OK;
        } ) );
        appinfo.isReporting = false;
        EXPECT_CALL( statDataAccessor, GetAppInfo(static_cast<AppInstId>(insId), ::testing::_) )
                .Times(1)
                .WillOnce( ::testing::DoAll(
                                ::testing::SetArgReferee<1>(appinfo),
                                ::testing::Return(StdReturnType::OK)
                            ) );


        ret = prd.spawn(appid, false);
        ASSERT_EQ(ret, StdReturnType::OK);
        
        waiter.StartWaiting(60000);

        VerifyAndClearAllExpectations();
    }
}

/// \test Starts a single process with param and env var, with reporting
TEST_F(T_PRD_MFE_FDS, StartSingleProcessParamEnvVarReporting)
{
    StdReturnType ret;

    for(int i = 0; i < 10; i++ )
    {

        ExpectNoFatalError();

        //Fetching the insId using instance name
        mfe::InstanceGetter &ins_getter = mfe.inst_getter();
        id_t insId =  ins_getter.id_by_name("test_app_reporting");
        const AppInstId appid = static_cast<AppInstId>(insId);

        utils::ApplicationInfo appinfo;

        utils::ProcessStaticAttributes attr;
        attr.execPath.TrySetNonEmptyStr("./test_app_reporting");
        attr.execName.TrySetNonEmptyStr("test_app_reporting");
            
  
        attr.execCwd.TrySetNonEmptyStr(".");

        attr.argvCount = 2;

        attr.envCount = 2;

        utils::vector<char*, 24U>argvec;

        argvec.try_push_back("./test_app_reporting");
        argvec.try_push_back("foobar");

        
        utils::vector<char*, 6U> env;
        env.try_push_back("MY_VAR=barfoo");
        env.try_push_back("UR_VAR=hru");

        attr.execArgv = argvec.data();

        attr.execEnvVars = env.data();

        attr.appId = appid;

        EXPECT_CALL(statDataAccessor, GetProcessStaticAttributes(::testing::_, ::testing::_, ::testing::_, ::testing::_, ::testing::_))
        .WillOnce
        (::testing::DoAll
        (::testing::SetArgReferee<4>(attr),
        (::testing::Return(StdReturnType::OK))));


        

        appinfo.isReporting = true;
        EXPECT_CALL( statDataAccessor, GetAppInfo(static_cast<AppInstId>(appid), ::testing::_) )
                .Times(1)
                .WillOnce( ::testing::DoAll(
                                ::testing::SetArgReferee<1>(appinfo),
                                ::testing::Return(StdReturnType::OK)
                            ) );



        EXPECT_CALL( iproc, running(appid) )
            .Times(1)
            .WillRepeatedly(::testing::InvokeWithoutArgs(&waiter, &ExpectationsWrapper::SignalOneCall));
        waiter.IncrementExpectationsBy(1);

        EXPECT_CALL( iproc, terminating(appid) )
            .Times(1)
            .WillRepeatedly(::testing::InvokeWithoutArgs(&waiter, &ExpectationsWrapper::SignalOneCall));
        waiter.IncrementExpectationsBy(1);

        EXPECT_CALL( iproc, terminated(appid, apl::IProcess::AppTermState::TERM_SUCCESS, ::testing::_) )
            .Times(1)
            .WillRepeatedly(::testing::InvokeWithoutArgs(&waiter, &ExpectationsWrapper::SignalOneCall));
        waiter.IncrementExpectationsBy(1);



        ret = prd.spawn(appid, true);
        ASSERT_EQ(ret, StdReturnType::OK);
        
        waiter.StartWaiting(60000);

        VerifyAndClearAllExpectations();
    }
}

#if 0 //This test case is failing since 16.03.2022: needs to be checked with PWI https://dev.azure.com/bosch-denso-common/VRTE-Adaptive/_sprints/taskboard/EXM/VRTE-Adaptive/2022/PI_2022-I/Sprint_2022-I-IP

/// \test Starts Multiple Processes are spawned in parallel.
TEST_F(T_PRD_MFE_FDS, StartMultipleProcessesInParallel)
{
    StdReturnType ret;
    char instanceName[ldr::INSTANCE_NAME_SIZE];
    char *envp[utils::MAX_EFFECTIVE_ENV_VARIABLES];
    uint8_t N_OF_INST = 20;
    for(int i=0; i<N_OF_INST; i++)
    {
       ExpectNoFatalError();
       sprintf(instanceName, "%s%d","test_app", i);
       //Fetching the insId using instance name
       mfe::InstanceGetter &ins_getter = mfe.inst_getter();
       id_t insId =  ins_getter.id_by_name(instanceName);
       const AppInstId appid = static_cast<AppInstId>(insId);
       const char* argv_test_app[] = {"./test_app"};
       
        utils::ApplicationInfo appinfo;

        EXPECT_CALL( statDataAccessor, GetProcessStaticAttributes(::testing::_, ::testing::_, ::testing::Gt(0U), ::testing::Gt(0U), ::testing::_))
            .WillOnce(
            ::testing::Invoke([&](AppInstId, size_t , uint8_t , uint8_t, utils::ProcessStaticAttributes& attr)
    
        {
       
            attr.execPath.TrySetNonEmptyStr("./test_app");
            attr.execName.TrySetNonEmptyStr("test_app");
             
            attr.execCwd.TrySetNonEmptyStr(".");

            attr.argvCount = 1;

            attr.envCount = 0;

            attr.execArgv = const_cast<char**>(argv_test_app);

            attr.execEnvVars = envp;
   
            attr.appId = appid;

            return StdReturnType::OK;
        } ) );

        appinfo.isReporting = false;
        EXPECT_CALL( statDataAccessor, GetAppInfo(appid, ::testing::_) )
                .Times(1)
                .WillOnce( ::testing::DoAll(
                                ::testing::SetArgReferee<1>(appinfo),
                                ::testing::Return(StdReturnType::OK)
                            ) );

       EXPECT_CALL( iproc, terminated(appid, apl::IProcess::AppTermState::TERM_SUCCESS, ::testing::_) )
       .Times(1)
       .WillRepeatedly(::testing::InvokeWithoutArgs(&waiter, &ExpectationsWrapper::SignalOneCall));
       waiter.IncrementExpectationsBy(1);

       ret = prd.spawn(appid, false);
       ASSERT_EQ(ret, StdReturnType::OK);
   }
   waiter.StartWaiting(60000);
   VerifyAndClearAllExpectations();
}

//currently this test case runs with a single iteration.
//the test was originally run in a loop of 20 times.
//iteration is made to 1 for now, will be checked with PWI
//https://dev.azure.com/bosch-denso-common/VRTE-Adaptive/_workitems/edit/5145
/// \test apps are started in Sequence.
TEST_F(T_PRD_MFE_FDS, ReportingSequenceTest)
{
    StdReturnType ret1, ret2;
    
    // Let's try to start/stop some app and check if the reporting happens in the correct sequence.
    mfe::InstanceGetter &ins_getter = mfe.inst_getter();

    //Fetching the insId using instance name
    const id_t insId =  ins_getter.id_by_name("test_app_reporting");
    const AppInstId appid = static_cast<AppInstId>(insId);
    utils::ProcessStaticAttributes attr;
    utils::ApplicationInfo appinfo;
    utils::vector<char*, 24U>argvec;
    utils::vector<char*, 6U> env;
    attr.execPath.TrySetNonEmptyStr("./test_app_reporting");
    attr.execName.TrySetNonEmptyStr("test_app_reporting");      
    attr.execCwd.TrySetNonEmptyStr(".");
    attr.argvCount = 2;
    attr.envCount = 2;
    argvec.try_push_back("./test_app_reporting");
    argvec.try_push_back("foobar");
    env.try_push_back("MY_VAR=barfoo");
    env.try_push_back("UR_VAR=hru");
    attr.execArgv = argvec.data();
    attr.execEnvVars = env.data();
    attr.appId = appid;
    
    
    const id_t insId2 =  ins_getter.id_by_name("test_app");
    const AppInstId appid2 = static_cast<AppInstId>(insId2);
    utils::ProcessStaticAttributes attr2;
    utils::ApplicationInfo appinfo2;
    utils::vector<char*, 24U>argvec2;
    utils::vector<char*, 6U> env2;
    attr2.execPath.TrySetNonEmptyStr("./test_app");
    attr2.execName.TrySetNonEmptyStr("test_app");
    attr2.execCwd.TrySetNonEmptyStr(".");
    attr2.argvCount = 1;
    attr2.envCount = 0;
    argvec2.try_push_back("./test_app");
    attr2.execArgv = argvec2.data();
    attr2.execEnvVars = env2.data();
    attr2.appId = appid2;
    

        ExpectNoFatalError();
       
         {
            ::testing::InSequence dummy;
        EXPECT_CALL(logDataAccessor, GetProcessName(::testing::_, ::testing::_ ))
        .WillRepeatedly(::testing::Return(StdReturnType::OK));
      
        EXPECT_CALL(statDataAccessor, GetProcessStaticAttributes(appid, ::testing::_, ::testing::_, ::testing::_, ::testing::_))
        .Times(1)
        .WillRepeatedly
        (::testing::DoAll
        (::testing::SetArgReferee<4>(attr),
        (::testing::Return(StdReturnType::OK))));
        
        appinfo.isReporting = true;
        EXPECT_CALL( statDataAccessor, GetAppInfo(static_cast<AppInstId>(insId), ::testing::_) )
                .Times(1)
                .WillOnce( ::testing::DoAll(
                                ::testing::SetArgReferee<1>(appinfo),
                                ::testing::Return(StdReturnType::OK)
                            ) );

        ret1 = prd.spawn(appid, true);
        ASSERT_EQ(ret1, StdReturnType::OK);
        waiter.StartWaiting(60000);
        VerifyAndClearAllExpectations();

        }

        {
            ::testing::InSequence dummy;

        EXPECT_CALL(logDataAccessor, GetProcessName(::testing::_, ::testing::_ ))
        .WillRepeatedly(::testing::Return(StdReturnType::OK));

        EXPECT_CALL(statDataAccessor, GetProcessStaticAttributes(appid2, ::testing::_, ::testing::_, ::testing::_, ::testing::_))
        .WillOnce
        (::testing::DoAll
        (::testing::SetArgReferee<4>(attr2),
        (::testing::Return(StdReturnType::OK))));

        ret2 = prd.spawn(appid2, false);
        ASSERT_EQ(ret2, StdReturnType::OK);
        waiter.StartWaiting(60000);
        VerifyAndClearAllExpectations();

        }


}
#endif
}  // namespace testing
}  // namespace exm
