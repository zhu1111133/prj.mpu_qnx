
#include "gtest/gtest.h"
#define protected public
#define private public

#include <memory>
#include "ShadowLogServer.hpp"

class ShadowLogServer_UT :public ::testing::Test
{
protected:
    void SetUp()
    {
    }
    void TearDown()
    {

    }
};

TEST_F(ShadowLogServer_UT, Init){
    ara::com::InstanceIdentifier instanceId("1");
    rb::vrte::ShadowLogServer shadowLogServer(instanceId);
    shadowLogServer.Init();

    shadowLogServer.Run();
    sleep(1);
    shadowLogServer.Run();

    shadowLogServer.Shutdown();
    shadowLogServer.Shutdown();

    system("touch /tmp/EINC");
    shadowLogServer.getShadowLogInfo("140001");
    shadowLogServer.gatherLogs("/log/BSW");
    shadowLogServer.gatherLogs("/tmp");

    system("rm -rf ./log_ut");
    system("mkdir -p ./log_ut");
    system("touch ./log_ut/test1");
    shadowLogServer.gatherLogs("./log_ut/");
    system("touch ./log_ut/EINC");
    system("touch ./log_ut/ESM");
    system("touch ./log_ut/EvM");
    system("touch ./log_ut/LGSV");
    system("touch ./log_ut/MDIA");
    system("touch ./log_ut/PHM");
    system("touch ./log_ut/STM");
    system("touch ./log_ut/SecM");
    system("touch ./log_ut/THER");
    system("touch ./log_ut/TSYN");
    system("touch ./log_ut/VAR");
    system("touch ./log_ut/EINC2");
    system("touch ./log_ut/EINC3");
    system("touch ./log_ut/EXM");
    system("touch ./log_ut/HWMO");
    system("touch ./log_ut/FLA");
    system("touch ./log_ut/SDIA");
    system("touch ./log_ut/OTA");
    system("touch ./log_ut/PKG");
    system("touch ./log_ut/VPKG");
    system("touch ./log_ut/ASW_");
    system("touch ./log_ut/PRD");
    system("touch ./log_ut/SLOG");
    system("touch ./log_ut/FDBS");
    system("touch ./log_ut/APPM");
    system("touch ./log_ut/SWGD");
    shadowLogServer.gatherLogs("./log_ut/");
    system("rm -rf ./log_ut");
    system("rm -rf /tmp/EINC");
}


TEST_F(ShadowLogServer_UT, ThreadTx){
    ara::com::InstanceIdentifier instanceId("1");
    rb::vrte::ShadowLogServer shadowLogServer(instanceId);
    shadowLogServer.Init();

    shadowLogServer.Run();
    sleep(2);
    shadowLogServer.Shutdown();
}

TEST_F(ShadowLogServer_UT, addLast2LogstoTarget){
    std::vector<std::string> v1, v2;
    ara::com::InstanceIdentifier instanceId("1");
    rb::vrte::ShadowLogServer shadowLogServer(instanceId);
    shadowLogServer.addLast2LogstoTarget(v1, v2);
}

TEST_F(ShadowLogServer_UT, addLastNLogstoTarget){
    std::vector<std::string> v1{"1","2"}, v2{"3","4"};
    ara::com::InstanceIdentifier instanceId("1");
    rb::vrte::ShadowLogServer shadowLogServer(instanceId);
    shadowLogServer.addLastNLogstoTarget(v1, v2, 1);
}

TEST_F(ShadowLogServer_UT, addLastNLogstoTargetEmpty){
    std::vector<std::string> v1,v2;
    ara::com::InstanceIdentifier instanceId("1");
    rb::vrte::ShadowLogServer shadowLogServer(instanceId);
    shadowLogServer.addLastNLogstoTarget(v1, v2, 1);
}