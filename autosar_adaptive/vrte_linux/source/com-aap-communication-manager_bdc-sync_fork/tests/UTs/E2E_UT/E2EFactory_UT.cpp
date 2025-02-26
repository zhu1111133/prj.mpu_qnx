/// @copyright : 2023 Robert Bosch GmbH. All rights reserved.

// Unit under Test
#define protected public
#include "E2EFactory.cpp"
#undef protected

#include "Common.hpp"

#include "gtest/gtest.h"

namespace com
{
namespace e2e
{
namespace testing
{

TEST(E2EFactory_UT, Profile04)
{
    using namespace profile04::testing;

    // Checker Valid
    {
        std::unique_ptr<IE2EChecker> checker{getE2EChecker(cfgValid)};
        EXPECT_NE(checker->getE2EHeaderLength(), 0);
    }

    // Checker Invalid
    {
        auto cfgInvalid = cfgValid;
        cfgInvalid.offset = 1U;
        std::unique_ptr<IE2EChecker> checker{getE2EChecker(cfgInvalid)};
        EXPECT_EQ(checker->getE2EHeaderLength(), 0);
    }

    // Protector Valid
    {
        std::unique_ptr<IE2EProtector> protector{getE2EProtector(cfgValid)};
        EXPECT_NE(protector->getE2EHeaderLength(), 0);
    }

    // Protector Invalid
    {
        auto cfgInvalid = cfgValid;
        cfgInvalid.offset = 1U;
        std::unique_ptr<IE2EProtector> protector{getE2EProtector(cfgInvalid)};
        EXPECT_EQ(protector->getE2EHeaderLength(), 0);
    }
}

TEST(E2EFactory_UT, Profile04m)
{
    using namespace profile04m::testing;

    // Checker Valid
    {
        std::unique_ptr<IE2EChecker> checker{getE2EChecker(cfgValid)};
        EXPECT_NE(checker->getE2EHeaderLength(), 0);
    }

    // Checker Invalid
    {
        auto cfgInvalid = cfgValid;
        cfgInvalid.offset = 1U;
        std::unique_ptr<IE2EChecker> checker{getE2EChecker(cfgInvalid)};
        EXPECT_EQ(checker->getE2EHeaderLength(), 0);
    }

    // Protector Valid
    {
        std::unique_ptr<IE2EProtector> protector{getE2EProtector(cfgValid)};
        EXPECT_NE(protector->getE2EHeaderLength(), 0);
    }

    // Protector Invalid
    {
        auto cfgInvalid = cfgValid;
        cfgInvalid.offset = 1U;
        std::unique_ptr<IE2EProtector> protector{getE2EProtector(cfgInvalid)};
        EXPECT_EQ(protector->getE2EHeaderLength(), 0);
    }
}

TEST(E2EFactory_UT, Profile05)
{
    using namespace profile05::testing;

    // Checker Valid
    {
        std::unique_ptr<IE2EChecker> checker{getE2EChecker(cfgValid)};
        EXPECT_NE(checker->getE2EHeaderLength(), 0);
    }

    // Checker Invalid
    {
        auto cfgInvalid = cfgValid;
        cfgInvalid.offset = 1U;
        std::unique_ptr<IE2EChecker> checker{getE2EChecker(cfgInvalid)};
        EXPECT_EQ(checker->getE2EHeaderLength(), 0);
    }

    // Protector Valid
    {
        std::unique_ptr<IE2EProtector> protector{getE2EProtector(cfgValid)};
        EXPECT_NE(protector->getE2EHeaderLength(), 0);
    }

    // Protector Invalid
    {
        auto cfgInvalid = cfgValid;
        cfgInvalid.offset = 1U;
        std::unique_ptr<IE2EProtector> protector{getE2EProtector(cfgInvalid)};
        EXPECT_EQ(protector->getE2EHeaderLength(), 0);
    }
}

TEST(E2EFactory_UT, Profile06)
{
    using namespace profile06::testing;

    // Checker Valid
    {
        std::unique_ptr<IE2EChecker> checker{getE2EChecker(cfgValid)};
        EXPECT_NE(checker->getE2EHeaderLength(), 0);
    }

    // Checker Invalid
    {
        auto cfgInvalid = cfgValid;
        cfgInvalid.offset = 1U;
        std::unique_ptr<IE2EChecker> checker{getE2EChecker(cfgInvalid)};
        EXPECT_EQ(checker->getE2EHeaderLength(), 0);
    }

    // Protector Valid
    {
        std::unique_ptr<IE2EProtector> protector{getE2EProtector(cfgValid)};
        EXPECT_NE(protector->getE2EHeaderLength(), 0);
    }

    // Protector Invalid
    {
        auto cfgInvalid = cfgValid;
        cfgInvalid.offset = 1U;
        std::unique_ptr<IE2EProtector> protector{getE2EProtector(cfgInvalid)};
        EXPECT_EQ(protector->getE2EHeaderLength(), 0);
    }
}

TEST(E2EFactory_UT, Profile07)
{
    using namespace profile07::testing;

    // Checker Valid
    {
        std::unique_ptr<IE2EChecker> checker{getE2EChecker(cfgValid)};
        EXPECT_NE(checker->getE2EHeaderLength(), 0);
    }

    // Checker Invalid
    {
        auto cfgInvalid = cfgValid;
        cfgInvalid.offset = 1U;
        std::unique_ptr<IE2EChecker> checker{getE2EChecker(cfgInvalid)};
        EXPECT_EQ(checker->getE2EHeaderLength(), 0);
    }

    // Protector Valid
    {
        std::unique_ptr<IE2EProtector> protector{getE2EProtector(cfgValid)};
        EXPECT_NE(protector->getE2EHeaderLength(), 0);
    }

    // Protector Invalid
    {
        auto cfgInvalid = cfgValid;
        cfgInvalid.offset = 1U;
        std::unique_ptr<IE2EProtector> protector{getE2EProtector(cfgInvalid)};
        EXPECT_EQ(protector->getE2EHeaderLength(), 0);
    }
}

TEST(E2EFactory_UT, Profile11)
{
    using namespace profile11::testing;

    // Checker Valid
    {
        std::unique_ptr<IE2EChecker> checker{getE2EChecker(cfgValid)};
        EXPECT_NE(checker->getE2EHeaderLength(), 0);
    }

    // Checker Invalid
    {
        auto cfgInvalid = cfgValid;
        cfgInvalid.crcOffset = 1U;
        std::unique_ptr<IE2EChecker> checker{getE2EChecker(cfgInvalid)};
        EXPECT_EQ(checker->getE2EHeaderLength(), 0);
    }

    // Protector Valid
    {
        std::unique_ptr<IE2EProtector> protector{getE2EProtector(cfgValid)};
        EXPECT_NE(protector->getE2EHeaderLength(), 0);
    }

    // Protector Invalid
    {
        auto cfgInvalid = cfgValid;
        cfgInvalid.crcOffset = 1U;
        std::unique_ptr<IE2EProtector> protector{getE2EProtector(cfgInvalid)};
        EXPECT_EQ(protector->getE2EHeaderLength(), 0);
    }
}

TEST(E2EFactory_UT, ProfileDisabled)
{
    using namespace profile_disabled::testing;

    // Checker
    {
        std::unique_ptr<IE2EChecker> checker{getE2EChecker(profileDisabledConfig)};
        EXPECT_EQ(checker->getE2EHeaderLength(), 0);
    }

    // Protector
    {
        std::unique_ptr<IE2EProtector> protector{getE2EProtector(profileDisabledConfig)};
        EXPECT_EQ(protector->getE2EHeaderLength(), 0);
    }
}

TEST(E2EFactory_UT, ProfileConfig)
{
    using namespace profile_disabled::testing;

    // Checker invalid sm
    {
        ProfileConfig dummyConfig(ProfileType::PROFILE_04, smConfigInvalid);
        std::unique_ptr<IE2EChecker> checker{getE2EChecker(dummyConfig)};
        EXPECT_EQ(checker->getE2EHeaderLength(), 0);
    }

    // Checker invalid ProfileType
    {
        ProfileConfig dummyConfig(static_cast<ProfileType>(123U), smConfigValid);
        std::unique_ptr<IE2EChecker> checker{getE2EChecker(dummyConfig)};
        EXPECT_EQ(checker->getE2EHeaderLength(), 0);
    }

    // Protector invalid ProfileType
    {
        ProfileConfig dummyConfig(static_cast<ProfileType>(123U), smConfigValid);
        std::unique_ptr<IE2EProtector> protector{getE2EProtector(dummyConfig)};
        EXPECT_EQ(protector->getE2EHeaderLength(), 0);
    }
}

} // namespace testing
} // namespace e2e
} // namespace com
