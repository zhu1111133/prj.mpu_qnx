#include "gtest/gtest.h"
#include "cmdline.hpp"
#include <unistd.h>

using namespace bosch::bsw::swupdate::option;

TEST(CmdLineTest, FieldsConstructorStoresValues)
{
    CmdLine::Fields f;
    f.loglevel = 3;
    f.cfgfile = "/etc/ota.json";
    f.instanceId = "UCM_01";
    f.num = 5;
    f.name = "myApp";

    CmdLine cmd(std::move(f));

    EXPECT_EQ(cmd.getLoglevel(), 3U);
    EXPECT_EQ(cmd.getCfgfile(), "/etc/ota.json");
    EXPECT_EQ(cmd.getInstanceId(), "UCM_01");
    EXPECT_EQ(cmd.getUcmNumber(), 5U);
    EXPECT_EQ(cmd.getName(), "myApp");
}

TEST(CmdLineTest, UpdateOverwritesFields)
{
    CmdLine::Fields f1;
    f1.loglevel = 1;
    f1.cfgfile = "old.json";
    f1.instanceId = "OLD";
    f1.name = "oldApp";
    CmdLine cmd(std::move(f1));

    CmdLine::Fields f2;
    f2.loglevel = 9;
    f2.cfgfile = "new.json";
    f2.instanceId = "NEW";
    f2.name = "newApp";
    CmdLine newCmd(std::move(f2));

    cmd.update(std::move(newCmd));

    EXPECT_EQ(cmd.getLoglevel(), 9U);
    EXPECT_EQ(cmd.getCfgfile(), "new.json");
    EXPECT_EQ(cmd.getInstanceId(), "NEW");
    EXPECT_EQ(cmd.getName(), "newApp");
}
