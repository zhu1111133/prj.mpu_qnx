#include "gtest/gtest.h"

#include <stdlib.h>
#include <unistd.h>

#include "FlagParser.hpp"

namespace ara
{
namespace crypto
{
namespace daemon
{
namespace ut
{

TEST(UtDaemonExeFlagParser, Help)
{
    FlagParser p;

    char exe[] = "dummy";
    char helpFlag[] = "-h";
    char* argv[] = {exe, helpFlag};

    ASSERT_FALSE(p.Parse(sizeof(argv) / sizeof(char*), argv));
}

TEST(UtDaemonExeFlagParser, UnknownOption)
{
    FlagParser p;

    char exe[] = "dummy";
    char unknownOption[] = "-z";
    char* argv[] = {exe, unknownOption};

    ASSERT_FALSE(p.Parse(sizeof(argv) / sizeof(char*), argv));
}

TEST(UtDaemonExeFlagParser, MissingArg)
{
    FlagParser p;

    char exe[] = "dummy";
    char k[] = "-k";
    char* argv[] = {exe, k};

    ASSERT_FALSE(p.Parse(sizeof(argv) / sizeof(char*), argv));
}

TEST(UtDaemonExeFlagParser, MissingK)
{
    FlagParser p;

    char exe[] = "dummy";
    char c[] = "-cdummy";
    char* argv[] = {exe, c};

    ASSERT_FALSE(p.Parse(sizeof(argv) / sizeof(char*), argv));
}

TEST(UtDaemonExeFlagParser, MissingC)
{
    FlagParser p;

    char exe[] = "dummy";
    char k[] = "-kseccfg";
    char* argv[] = {exe, k};

    ASSERT_TRUE(p.Parse(sizeof(argv) / sizeof(char*), argv));
}

TEST(UtDaemonExeFlagParser, Ok)
{
    FlagParser p;

    char exe[] = "dummy";
    char k[] = "-k";
    char kValue[] = "seccfg";
    char c[] = "-c";
    char cValue[] = "/some/path";
    char pr[] = "-p";
    char prValue[] = "/some/another/path";
    char* argv[] = {exe, k, kValue, c, cValue, pr, prValue};

    ASSERT_TRUE(p.Parse(sizeof(argv) / sizeof(char*), argv));

    ASSERT_TRUE(strcmp(p.KeyConfigParser().data(), kValue) == 0)
        << "expected = " << kValue << "\n"
        << "have     = " << p.KeyConfigParser();
    ASSERT_TRUE(strcmp(p.ConfigRootPath().data(), cValue) == 0)
        << "expected = " << cValue << "\n"
        << "have     = " << p.ConfigRootPath();
    ASSERT_TRUE(strcmp(p.ProvidersLibPath().data(), prValue) == 0)
        << "expected = " << prValue << "\n"
        << "have     = " << p.ProvidersLibPath();
}

} // namespace ut
} // namespace daemon
} // namespace crypto
} // namespace ara
