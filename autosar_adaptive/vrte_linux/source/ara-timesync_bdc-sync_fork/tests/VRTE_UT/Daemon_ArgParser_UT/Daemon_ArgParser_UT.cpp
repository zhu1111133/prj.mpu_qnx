// =============================================================================
//  C O P Y R I G H T
// -----------------------------------------------------------------------------
//  Copyright (c) 2021-2022 by Robert Bosch GmbH. All rights reserved.
//
//  This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
//  distribution is an offensive act against international law and may be
//  prosecuted under federal law. Its content is company confidential.
// =============================================================================

#include <gtest/gtest.h>
#define private public
#include "ArgParserDaemon.h"
#undef private

using namespace ara::tsync;

namespace testing {
namespace daemon_argparser_ut {

TEST(Daemon_ArgParser, ArgParserDaemon_WithEmptyArgs_IsCorrectlyInitialized) {
    int argc = 2;
    const char* const argv[] = {"", ""};

    ArgParserDaemon argParser(argc, argv);

    EXPECT_EQ(argParser._argc, argc);
    EXPECT_EQ(argParser._argv, argv);
}

TEST(Daemon_ArgParser, IsDebugEnabled_WithEmptyArgs_ReportsCorrectFlagState) {
    int argc = 2;
    const char* const argv[] = {"", ""};

    ArgParserDaemon argParser(argc, argv);
    EXPECT_FALSE(argParser.IsDebugEnabled());
}

TEST(Daemon_ArgParser, IsHelpRequested_WithEmptyArgs_ReportsCorrectFlagState) {
    int argc = 2;
    const char* const argv[] = {"", ""};

    ArgParserDaemon argParser(argc, argv);
    EXPECT_FALSE(argParser.IsHelpRequested());
}

TEST(Daemon_ArgParser, IsHelpRequested_WithHelpArg_ReportsCorrectFlagState) {
    int argc = 2;
    const char* const argv[] = {"", "-h"};
    ArgParserDaemon argParser(argc, argv);
    EXPECT_TRUE(argParser.IsHelpRequested());
}

TEST(Daemon_ArgParser, IsDebugEnabled_WithDebugArg_ReportsCorrectFlagState) {
    int argc = 2;
    const char* const argv[] = {"", "-d"};
    ArgParserDaemon argParser(argc, argv);
    EXPECT_TRUE(argParser.IsDebugEnabled());
}

TEST(Daemon_ArgParser, GetConfigPath_WithConfigPathArg_ReportsCorrectPath) {
    int argc = 3;
    const char* const argv[] = {"", "-c", "/etc/testjsoncfg.json"};
    ara::core::StringView sv(argv[2]);

    ArgParserDaemon argParser(argc, argv);
    EXPECT_EQ(argParser.GetConfigPath(), sv);
}

TEST(Daemon_ArgParser, GetConfigPath_WithEmptyArgs_ReportsEmptyPath) {
    int argc = 3;
    const char* const argv[] = {"", ""};

    ArgParserDaemon argParser(argc, argv);
    EXPECT_EQ(argParser.GetConfigPath(), "");
}

TEST(Daemon_ArgParser, PrintHelp_Succeeds) {
    ArgParserDaemon::PrintHelp();
}

}  // namespace daemon_argparser_ut
}  // namespace testing
