//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// @copyright (c) 2023-2024 Robert Bosch GmbH/ETAS GmbH. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

// Unit under Test
#define protected public
#include "Common.hpp"
#include "E2EFactory.cpp"
#undef protected

#include "gtest/gtest.h"

namespace com
{
namespace e2e
{
namespace testing
{
/// @defgroup E2EFactory_UT_Tests
/// @verbatim embed:rst:leading-slashes
/// .. test_spec:: E2EFactory_UT
///     :id: TS_UT_E2EFACTORY
///     :status: accepted
///     :tests: SC_COM_E2E
///     :tags: test_equi_class
///
///      **Test Scope**
///
///          These unit test cases verify the functionalities of the
///          getE2EProtector() and getE2EChecker() functions.
///
///      **Test Design**
///
///          Call the functions with various inputs.
///
///          .. doxygengroup:: E2EFactory_UT_Test_Cases
///              :project: VRTE
/// @endverbatim

// clang-format off
class E2EFactory_UT : public ::testing::Test
{
public:
    E2EFactory_UT()
    {
        commonExpects();
    }

    void checkFactory(bool isValid = true)
    {
        // IPC event / method always returns Profile disabled
        {
            // Event Protector
            {
                auto res = getEventE2EProtector(instance, ipcEvent);
                EXPECT_EQ(res->getE2EHeaderLength(), 0);
            }

            // Event Checker
            {
                auto res = getEventE2EChecker(instance, ipcEvent);
                EXPECT_EQ(res->getE2EHeaderLength(), 0);
            }

            // Method Protector
            {
                auto res = getMethodE2EProtector(instance, ipcMethod);
                EXPECT_EQ(res->getE2EHeaderLength(), 0);
            }

            // Method Checker
            {
                auto res = getMethodE2EChecker(instance, ipcMethod);
                EXPECT_EQ(res->getE2EHeaderLength(), 0);
            }
        }

        // SOMEIP event / method
        {
            // Event Protector
            {
                auto res         = getEventE2EProtector(instance, someipEvent);
                bool notDisabled = res->getE2EHeaderLength() != 0;
                EXPECT_EQ(notDisabled, isValid);
            }

            // Event Checker
            {
                auto res         = getEventE2EChecker(instance, someipEvent);
                bool notDisabled = res->getE2EHeaderLength() != 0;
                EXPECT_EQ(notDisabled, isValid);
            }

            // Method Protector
            {
                auto res         = getMethodE2EProtector(instance, someipMethod);
                bool notDisabled = res->getE2EHeaderLength() != 0;
                EXPECT_EQ(notDisabled, isValid);
            }

            // Method Checker
            {
                auto res         = getMethodE2EChecker(instance, someipMethod);
                bool notDisabled = res->getE2EHeaderLength() != 0;
                EXPECT_EQ(notDisabled, isValid);
            }
        }
    }
};

/// @addtogroup E2EFactory_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// ========= ========================================================================================================= ========================================================================================
/// Case      Test Case                                                                                                 Expected result
/// ========= ========================================================================================================= ========================================================================================
///     1     Call getE2EChecker() and getE2EProtector() with a valid and multiple invalid profile04 configurations.    getE2EHeaderLength() of the checker returns != 0 for valid and 0 for invalid configurations.
///     2     Call getE2EChecker() and getE2EProtector() with a valid and multiple invalid profile04m configurations.   getE2EHeaderLength() of the checker returns != 0 for valid and 0 for invalid configurations.
///     3     Call getE2EChecker() and getE2EProtector() with a valid and multiple invalid profile05 configurations.    getE2EHeaderLength() of the checker returns != 0 for valid and 0 for invalid configurations.
///     4     Call getE2EChecker() and getE2EProtector() with a valid and multiple invalid profile06 configurations.    getE2EHeaderLength() of the checker returns != 0 for valid and 0 for invalid configurations.
///     5     Call getE2EChecker() and getE2EProtector() with a valid and an invalid profile07 configuration.           getE2EHeaderLength() of the checker returns != 0 for valid and 0 for invalid configurations.
///     6     Call getE2EChecker() and getE2EProtector() with a valid and multiple invalid profile11 configurations.    getE2EHeaderLength() of the checker returns != 0 for valid and 0 for invalid configurations.
///     7     Call getE2EChecker() and getE2EProtector() with a disabled profile configuration.                         getE2EHeaderLength() of the checker returns 0.
///     8     Call getE2EChecker() and getE2EProtector() with an invalid sm and an invalid profile type.                getE2EHeaderLength() of the checker returns 0.
/// ========= ========================================================================================================= ========================================================================================
///
/// @endverbatim
// clang-format on

namespace getE2ECheckerAndProtector
{
TEST_F(E2EFactory_UT, Profile04)
{
    using namespace profile04::testing;
    cfgExpects();

    checkFactory();

    // Configuration where the value of minDataLength is smaller than the lower limit(96)
    EXPECT_CALL(*protectionProps, minDataLength).Times(AnyNumber()).WillRepeatedly(Return(1));
    checkFactory(false);

    cfgExpects();

    // Configuration where the value of minDataLength exceeds 16 bits
    EXPECT_CALL(*protectionProps, minDataLength)
        .Times(AnyNumber())
        .WillRepeatedly(Return(std::numeric_limits<uint16_t>::max() + 1));
    checkFactory(false);

    cfgExpects();

    // Configuration where the value of maxDataLength exceeds 16 bits
    EXPECT_CALL(*protectionProps, maxDataLength)
        .Times(AnyNumber())
        .WillRepeatedly(Return(std::numeric_limits<uint16_t>::max() + 1));
    checkFactory(false);

    cfgExpects();

    // Configuration where the value of maxDeltaCounter exceeds 16 bits
    EXPECT_CALL(profileConfig, maxDeltaCounter)
        .Times(AnyNumber())
        .WillRepeatedly(Return(std::numeric_limits<uint16_t>::max() + 1));
    checkFactory(false);
}

TEST_F(E2EFactory_UT, Profile04m)
{
    using namespace profile04m::testing;
    cfgExpects();

    checkFactory();

    // Configuration where the value of minDataLength is smaller than the lower limit(112)
    EXPECT_CALL(*protectionProps, minDataLength).Times(AnyNumber()).WillRepeatedly(Return(1));
    checkFactory(false);

    cfgExpects();

    // Configuration where the value of minDataLength exceeds 16 bits
    EXPECT_CALL(*protectionProps, minDataLength)
        .Times(AnyNumber())
        .WillRepeatedly(Return(std::numeric_limits<uint16_t>::max() + 1));
    checkFactory(false);

    cfgExpects();

    // Configuration where the value of maxDataLength exceeds 16 bits
    EXPECT_CALL(*protectionProps, maxDataLength)
        .Times(AnyNumber())
        .WillRepeatedly(Return(std::numeric_limits<uint16_t>::max() + 1));
    checkFactory(false);

    cfgExpects();

    // Configuration where the value of maxDeltaCounter exceeds 16 bits
    EXPECT_CALL(profileConfig, maxDeltaCounter)
        .Times(AnyNumber())
        .WillRepeatedly(Return(std::numeric_limits<uint16_t>::max() + 1));
    checkFactory(false);
}

TEST_F(E2EFactory_UT, Profile05)
{
    using namespace profile05::testing;
    cfgExpects();

    checkFactory();

    // Configuration where the value of dataLength is smaller than the lower limit(24)
    EXPECT_CALL(*protectionProps, dataLength).Times(AnyNumber()).WillRepeatedly(Return(1));
    checkFactory(false);

    cfgExpects();

    // Configuration where the value of dataId exceeds 16 bits
    EXPECT_CALL(*protectionProps, dataId)
        .Times(AnyNumber())
        .WillRepeatedly(Return(std::numeric_limits<uint16_t>::max() + 1));
    checkFactory(false);

    cfgExpects();

    // Configuration where the value of dataLength exceeds 16 bits
    EXPECT_CALL(*protectionProps, dataLength)
        .Times(AnyNumber())
        .WillRepeatedly(Return(std::numeric_limits<uint16_t>::max() + 1));
    checkFactory(false);

    cfgExpects();

    // Configuration where the value of maxDeltaCounter exceeds 8 bits
    EXPECT_CALL(profileConfig, maxDeltaCounter)
        .Times(AnyNumber())
        .WillRepeatedly(Return(std::numeric_limits<uint8_t>::max() + 1));
    checkFactory(false);
}

TEST_F(E2EFactory_UT, Profile06)
{
    using namespace profile06::testing;
    cfgExpects();

    checkFactory();

    // Configuration where the value of minDataLength is smaller than the lower limit(96)
    EXPECT_CALL(*protectionProps, minDataLength).Times(AnyNumber()).WillRepeatedly(Return(1));
    checkFactory(false);

    cfgExpects();

    // Configuration where the value of dataId exceeds 16 bits
    EXPECT_CALL(*protectionProps, dataId)
        .Times(AnyNumber())
        .WillRepeatedly(Return(std::numeric_limits<uint16_t>::max() + 1));
    checkFactory(false);

    cfgExpects();

    // Configuration where the value of minDataLength exceeds 16 bits
    EXPECT_CALL(*protectionProps, minDataLength)
        .Times(AnyNumber())
        .WillRepeatedly(Return(std::numeric_limits<uint16_t>::max() + 1));
    checkFactory(false);

    cfgExpects();

    // Configuration where the value of maxDataLength exceeds 16 bits
    EXPECT_CALL(*protectionProps, maxDataLength)
        .Times(AnyNumber())
        .WillRepeatedly(Return(std::numeric_limits<uint16_t>::max() + 1));
    checkFactory(false);

    cfgExpects();

    // Configuration where the value of maxDeltaCounter exceeds 16 bits
    EXPECT_CALL(profileConfig, maxDeltaCounter)
        .Times(AnyNumber())
        .WillRepeatedly(Return(std::numeric_limits<uint16_t>::max() + 1));
    checkFactory(false);
}

TEST_F(E2EFactory_UT, Profile07)
{
    using namespace profile07::testing;
    cfgExpects();

    checkFactory();

    EXPECT_CALL(*protectionProps, minDataLength).Times(AnyNumber()).WillRepeatedly(Return(1));
    checkFactory(false);
}

TEST_F(E2EFactory_UT, Profile11)
{
    using namespace profile11::testing;
    cfgExpects();

    checkFactory();

    // Configuration where the value of dataLength is not a multiple of 8
    EXPECT_CALL(*protectionProps, dataLength).Times(AnyNumber()).WillRepeatedly(Return(1));
    checkFactory(false);

    cfgExpects();

    // Configuration where the value of dataId exceeds 16 bits
    EXPECT_CALL(*protectionProps, dataId)
        .Times(AnyNumber())
        .WillRepeatedly(Return(std::numeric_limits<uint16_t>::max() + 1));
    checkFactory(false);

    cfgExpects();

    // Configuration where the value of dataLength exceeds 16 bits
    EXPECT_CALL(*protectionProps, dataLength)
        .Times(AnyNumber())
        .WillRepeatedly(Return(std::numeric_limits<uint16_t>::max() + 1));
    checkFactory(false);

    cfgExpects();

    // Configuration where the value of maxDeltaCounter exceeds 8 bits
    EXPECT_CALL(profileConfig, maxDeltaCounter)
        .Times(AnyNumber())
        .WillRepeatedly(Return(std::numeric_limits<uint8_t>::max() + 1));
    checkFactory(false);
}

TEST_F(E2EFactory_UT, ProfileDisabled)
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

TEST_F(E2EFactory_UT, ProfileConfig)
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

    // Invalid profile name
    {
        checkFactory(false);
    }

    // Different component id
    {
        EXPECT_CALL(*protectionProps, componentId).Times(AnyNumber()).WillRepeatedly(Return(1338));
        checkFactory(false);
    }

    // Null protection props
    {
        EXPECT_CALL(instance, eventProtectionProps).Times(AnyNumber()).WillRepeatedly(Return(nullptr));
        EXPECT_CALL(instance, methodProtectionProps).Times(AnyNumber()).WillRepeatedly(Return(nullptr));
        checkFactory(false);
    }
}
} // namespace getE2ECheckerAndProtector

// clang-format off
} // namespace testing
} // namespace e2e
} // namespace com
// clang-format on
