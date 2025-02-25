
#include "gtest/gtest.h"
#define protected public
#define private public

#include <memory>
#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include "LogManagementServer.hpp"
#include "Process.hpp"
#include "mock_pipe.hpp"
#include "ara/core/string.h"
#include "stub.h"
#include "archive.hpp"



using ::testing::_;
using ::testing::DoAll;
using ::testing::Return;
using ::testing::SaveArg;
using ::testing::SetArgPointee;
using ::testing::SetArgReferee;

int mock_zip_open = 0;

class LogManagementServer_UT :public ::testing::Test
{
protected:
    void SetUp()
    {

    }
    void TearDown()
    {

    }
};

TEST_F(LogManagementServer_UT, Init){
    ara::com::InstanceIdentifier instanceId_logM("2");
    rb::vrte::LogManagementServer logMServer(instanceId_logM);
    logMServer.Init();
    logMServer.Run();
    sleep(2);
    logMServer.Run();
    logMServer.Shutdown();
    logMServer.Shutdown();
    logMServer.clearLog();

    logMServer.getClearLogResult();
    logMServer.getGatherLogResult();
    orinInfo input = orinInfo::E_MASTER;
    logMServer.gatherLog(input);
    input = orinInfo::E_SLAVE;
    logMServer.gatherLog(input);
    input = orinInfo::E_ERROR;
    logMServer.gatherLog(input);
    input = orinInfo::E_SLAVE;
    logMServer.gatherLog(input);
    sleep(2);
    mock_zip_open = 1;
    logMServer.gatherLog(input);
    sleep(2);
}
TEST_F(LogManagementServer_UT, ThreadTx){
    ara::com::InstanceIdentifier instanceId_logM("2");
    rb::vrte::LogManagementServer logMServer(instanceId_logM);
    system("rm -rf logM_ut");
    system("mkdir logM_ut");
    system("echo 111 > logM_ut/file1");
    mock_zip_open = 2;
    logMServer.m_logfile = "logM_ut";
    printf(":%s:%d, mock_zip_open:%d,%s\n", __func__, __LINE__, mock_zip_open,logMServer.m_logfile.c_str());
    logMServer.ThreadPackLog();


    logMServer.m_logfile = "logM_ut/file1";
    logMServer.ThreadPackLog();
}
TEST_F(LogManagementServer_UT, areFilesEqual){
    system("mkdir logM_ut");
    system("echo 111 > logM_ut/file1");
    system("echo 111 > logM_ut/file2");
    system("echo 333 > logM_ut/file3");//content not same
    system("echo 444444 > logM_ut/file4");//size not same
    ara::com::InstanceIdentifier instanceId_logM("2");
    rb::vrte::LogManagementServer logMServer(instanceId_logM);
    logMServer.areFilesEqual("logM_ut/file1", "logM_ut/file2");
    logMServer.areFilesEqual("logM_ut/file1", "logM_ut/file3");
    logMServer.areFilesEqual("logM_ut/file1", "logM_ut/file4");
    system("rm -rf logM_ut");
}

TEST_F(LogManagementServer_UT, copyfile){
    system("mkdir logM_ut_cp");
    system("echo 111 > logM_ut_cp/file1");
    ara::com::InstanceIdentifier instanceId_logM("2");
    rb::vrte::LogManagementServer logMServer(instanceId_logM);
    logMServer.copyfile("logM_ut_cp/file1", "logM_ut_cp/file2");
    system("rm -rf logM_ut_cp");
}

TEST_F(LogManagementServer_UT, Init_fileEuql){
    system("echo 111 > /tmp/dlt_logstorage1.conf");
    system("echo 111 > /tmp/dlt_logstorage2.conf");
    ara::com::InstanceIdentifier instanceId_logM("2");
    rb::vrte::LogManagementServer logMServer(instanceId_logM);
    logMServer.Init();
    system("rm -rf /tmp/dlt_logstorage1.conf /tmp/dlt_logstorage2.conf");
}

TEST_F(LogManagementServer_UT, Shutdown){
    ara::com::InstanceIdentifier instanceId_logM("2");
    rb::vrte::LogManagementServer logMServer(instanceId_logM);
    logMServer.Shutdown();
}

TEST_F(LogManagementServer_UT, manual_log){
    ara::com::InstanceIdentifier instanceId_logM("2");
    rb::vrte::LogManagementServer logMServer(instanceId_logM);
    FILE pipeFile;
    MockPipe& mockPipe = MockPipe::GetDelegatee();

    EXPECT_CALL(mockPipe, popen(_, _)).Times(2)
        .WillOnce(Return(&pipeFile))
        .WillOnce(nullptr);

    orinInfo input = orinInfo::E_MASTER;
    logMServer.gatherLog(input);
    logMServer.getGatherLogResult();
    logMServer.clearLog();
}



TEST_F(LogManagementServer_UT, manual_log_2){
    ara::com::InstanceIdentifier instanceId_logM("2");
    rb::vrte::LogManagementServer logMServer(instanceId_logM);

    MockPipe& mockPipe = MockPipe::GetDelegatee();
    EXPECT_CALL(mockPipe, popen(_, _)).WillOnce(Return(nullptr));
    logMServer.clearLog();

    FILE pipeFile;
    EXPECT_CALL(mockPipe, popen(_, _)).Times(2)
        .WillOnce(Return(&pipeFile))
        .WillOnce(Return(&pipeFile));
    
    logMServer.clearLog();

}