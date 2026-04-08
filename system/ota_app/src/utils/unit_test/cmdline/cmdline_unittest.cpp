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

TEST(CmdLineTest, ArgvConstructorParsesAllOptions)
{
    optind = 1;
    opterr = 0;

    char arg0[] = "test";
    char arg1[] = "-c";
    char arg2[] = "cfg.json";
    char arg3[] = "-n";
    char arg4[] = "App";
    char arg5[] = "-i";
    char arg6[] = "ID1";
    char arg7[] = "-d";
    char arg8[] = "3";
    char* argv[] = {arg0, arg1, arg2, arg3, arg4, arg5, arg6, arg7, arg8, nullptr};
    int argc = 9;

    CmdLine cmd(argc, argv);
    EXPECT_EQ(cmd.getCfgfile(), "cfg.json");
    EXPECT_EQ(cmd.getName(), "App");
    EXPECT_EQ(cmd.getInstanceId(), "ID1");
    EXPECT_EQ(cmd.getUcmNumber(), 3U);
}

TEST(CmdLineTest, HelpOptionThrowsException)
{
    optind = 1;
    opterr = 0;

    char arg0[] = "test";
    char arg1[] = "-h";
    char* argv[] = {arg0, arg1, nullptr};
    int argc = 2;

    EXPECT_THROW(CmdLine cmd(argc, argv), std::runtime_error);
}

TEST(CmdLineTest, UnrecognizedOptionThrowsException)
{
    optind = 1;
    opterr = 0;

    char arg0[] = "test";
    char arg1[] = "-z";
    char* argv[] = {arg0, arg1, nullptr};
    int argc = 2;

    EXPECT_THROW(CmdLine cmd(argc, argv), std::runtime_error);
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
