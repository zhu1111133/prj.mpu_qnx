#include "config/ConfigFactory.hpp"

#include "gmock/gmock.h"
#include <gtest/gtest.h>

using namespace svc::crypto::config;

TEST(ConfigFactory, Init)
{
    ASSERT_FALSE(Init("wrong parser name", ""));
    ASSERT_TRUE(Init("ecucfg", ""));
    ASSERT_TRUE(Init("seccfg", ""));
}

TEST(ConfigFactory, GetInstance_seccfg)
{
    ASSERT_TRUE(Init("seccfg", ""));
    GetInstance(); // What to check?
}

TEST(ConfigFactory, GetInstance_ecucfg)
{
    ASSERT_TRUE(Init("ecucfg", ""));
    GetInstance(); // What to check?
}

TEST(ConfigFactory, IsEcuCfgConfigSelected_pass)
{
    ASSERT_TRUE(Init("ecucfg", ""));
    ASSERT_TRUE(IsEcuCfgConfigSelected());
}

TEST(ConfigFactory, IsEcuCfgConfigSelected_fail)
{
    ASSERT_TRUE(Init("seccfg", ""));
    ASSERT_FALSE(IsEcuCfgConfigSelected());
}
