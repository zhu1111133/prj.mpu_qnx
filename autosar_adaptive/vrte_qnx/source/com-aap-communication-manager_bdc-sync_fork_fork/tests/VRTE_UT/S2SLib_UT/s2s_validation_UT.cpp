//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// @copyright (c) 2023-2024 Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

// flatcfg stub
#include "stubs/COMClientFlatBuffer/comclient_flatcfg_generated.h"

// Unit under test
#include "s2s_validation.cpp"

#include "gtest/gtest.h"

using namespace ::testing;

namespace com
{
namespace s2s
{
namespace testing
{
using namespace COMCLIENTFlatBuffer;

/// @defgroup UT_S2SValidation_Tests S2S validation unit tests
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: S2SValidation_UT
///     :id: TS_UT_S2SValidation
///     :status: accepted
///     :tests: SC_COM_S2S
///     :tags: test_equi_class
///
///     **Test Scope**
///
///       Test that the validation works correctly
///
///     **Test Design**
///
///         Check various functions of the s2s_validation.
///
///         .. doxygengroup:: UT_S2SValidation_Test_Cases
///             :project: VRTE
///
/// @endverbatim
class ValidateS2SConfigTest : public ::testing::Test
{
public:
    ValidateS2SConfigTest()
    {
        // Current setup: 1 event mapped to 7 signals which are mapped to same pdu config
        // SIG1 Length 7 Start Pos 7 MSB
        // SIG2 Length 3 Start Pos 0 MSB
        // SIG3 Length 4 Start Pos 10 LSB
        // SIG5 Length 2 Start Pos 9 MSB
        // SIG5 Length 8 Start Pos 19 LSB
        // SIG6 Length 8 Start Pos 18 MSB
        // SIG7 Lenght 8 Start Pos 32 opaque

        clearAndCreateAllMappings();
    }

    // Helper structs for readability
    struct ISignalConfig
    {
        flatbuffers::String name;
        uint32_t length;
        ISignalTypeEnum type;
    };

    struct ISignalIPduMappingConfig
    {
        ByteOrderEnum packingByteOrder{ByteOrderEnum::MostSignificantByteFirst};
        uint32_t startPosition{0};
    };

    struct ISignalIPduConfig
    {
        uint32_t length{0};
        uint8_t unusedBitPattern{0};
        bool createMoreThanOne{false};
    };

    void clearAndCreateAllMappings()
    {
        triggerToEventMappings.clear();
        iSignalTriggerings.clear();
        iSignals.clear();
        iSignalIPduMappings.clear();
        iPdus.clear();

        ASSERT_EQ(iSignalConfigs.size(), iSignalIPduMappingConfigs.size());
        for (auto i = 0UL; i < iSignalConfigs.size(); ++i)
        {
            createTriggerToEventMapping(defaultEventName, iSignalConfigs[i], iSignalIPduMappingConfigs[i], {5, 0, 0});
        }
    }

    void createTriggerToEventMapping(
        flatbuffers::String& eventName,
        ISignalConfig& iSignalConfig,
        ISignalIPduMappingConfig iSignalIPduMappingConfig = {ByteOrderEnum::MostSignificantByteFirst, 0},
        ISignalIPduConfig iSignalIPduConfig               = {0, 0, false})
    {
        // iPdu config
        // Currently no mapping should map to more than one pdu
        if (iPdus.size() == 0 || iSignalIPduConfig.createMoreThanOne)
        {
            iPdus.push_back({});
            auto& iPdu = *iPdus.back();
            EXPECT_CALL(iPdu, length).Times(AnyNumber()).WillRepeatedly(Return(iSignalIPduConfig.length));
            EXPECT_CALL(iPdu, unusedBitPattern)
                .Times(AnyNumber())
                .WillRepeatedly(Return(iSignalIPduConfig.unusedBitPattern));
        }

        // Map iPduMapping to iPdu
        iSignalIPduMappings.push_back({});
        auto& iSignalIPduMapping = *iSignalIPduMappings.back();
        EXPECT_CALL(iSignalIPduMapping, packingByteOrder)
            .Times(AnyNumber())
            .WillRepeatedly(Return(iSignalIPduMappingConfig.packingByteOrder));
        EXPECT_CALL(iSignalIPduMapping, startPosition)
            .Times(AnyNumber())
            .WillRepeatedly(Return(iSignalIPduMappingConfig.startPosition));
        EXPECT_CALL(iSignalIPduMapping, iSignalIPdu).Times(AnyNumber()).WillRepeatedly(Return(&*iPdus.back()));

        // Map iSignal to iSignalIPduMapping
        iSignals.push_back({});
        auto& iSignal = *iSignals.back();
        EXPECT_CALL(iSignal, name).Times(AnyNumber()).WillRepeatedly(Return(&iSignalConfig.name));
        EXPECT_CALL(iSignal, type).Times(AnyNumber()).WillRepeatedly(Return(iSignalConfig.type));
        EXPECT_CALL(iSignal, length).Times(AnyNumber()).WillRepeatedly(Return(iSignalConfig.length));
        EXPECT_CALL(iSignal, iSignalIPduMapping).Times(AnyNumber()).WillRepeatedly(Return(&iSignalIPduMapping));

        // Map iSignalTriggering to iSignal
        iSignalTriggerings.push_back({});
        auto& iSignalTriggering = *iSignalTriggerings.back();
        EXPECT_CALL(iSignalTriggering, iSignal).Times(AnyNumber()).WillRepeatedly(Return(&iSignal));
        EXPECT_CALL(iSignalTriggering, iSignalGroup).Times(AnyNumber()).WillRepeatedly(Return(nullptr));

        // Map signalTriggeringToEventMap to iSignalTriggering
        triggerToEventMappings.push_back({});
        auto& triggerToEventMapping = *triggerToEventMappings.back();
        EXPECT_CALL(triggerToEventMapping, iSignalTrigerring)
            .Times(AnyNumber())
            .WillRepeatedly(Return(&iSignalTriggering));
        EXPECT_CALL(triggerToEventMapping, eventName).Times(AnyNumber()).WillRepeatedly(Return(&eventName));
    }

    flatbuffers::String defaultEventName = "originalName";
    flatbuffers::Vector<flatbuffers::Offset<SignalTriggeringToEventMap>> triggerToEventMappings;
    flatbuffers::Vector<flatbuffers::Offset<ISignalTriggering>> iSignalTriggerings;
    flatbuffers::Vector<flatbuffers::Offset<ISignal>> iSignals;
    flatbuffers::Vector<flatbuffers::Offset<ISignalIPduMapping>> iSignalIPduMappings;
    flatbuffers::Vector<flatbuffers::Offset<ISignalIPdu>> iPdus;

    // Config values
    std::vector<ISignalIPduMappingConfig> iSignalIPduMappingConfigs{{ByteOrderEnum::MostSignificantByteFirst, 7},
                                                                    {ByteOrderEnum::MostSignificantByteFirst, 0},
                                                                    {ByteOrderEnum::MostSignificantByteLast, 10},
                                                                    {ByteOrderEnum::MostSignificantByteFirst, 9},
                                                                    {ByteOrderEnum::MostSignificantByteLast, 19},
                                                                    {ByteOrderEnum::MostSignificantByteFirst, 18},
                                                                    {ByteOrderEnum::Opaque, 32}};
    std::vector<ISignalConfig> iSignalConfigs{{"SIG1", 7, ISignalTypeEnum::Primitive},
                                              {"SIG2", 3, ISignalTypeEnum::Primitive},
                                              {"SIG3", 4, ISignalTypeEnum::Primitive},
                                              {"SIG4", 2, ISignalTypeEnum::Primitive},
                                              {"SIG5", 8, ISignalTypeEnum::Primitive},
                                              {"SIG6", 8, ISignalTypeEnum::Primitive},
                                              {"SIG7", 8, ISignalTypeEnum::Primitive}};
};

/// @addtogroup UT_S2SValidation_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check signals from getAndValidateEventConfig**
///
/// **Test Steps**
///  1. Call getAndValidateEventConfig.
///  2. Verify each signal.
///
/// **Expected Result**
///  1. Returned eventConfig has valid configuration.
///  2. startPosition, packingByteOrder, length and iSignalType are correct for each signal.
///
/// @endverbatim
TEST_F(ValidateS2SConfigTest, TestValidConfiguration)
{
    S2SEventConfig eventConfig = getAndValidateEventConfig(triggerToEventMappings, defaultEventName);
    EXPECT_TRUE(eventConfig.isConfigurationValid);

    EXPECT_EQ(eventConfig.pduLength, 5);
    EXPECT_EQ(eventConfig.iSignalConfigs.size(), 7);

    // Verify each signal from the structure
    for (auto& signalConfig : eventConfig.iSignalConfigs)
    {
        auto it = std::find_if(iSignalConfigs.begin(), iSignalConfigs.end(), [&](auto signal) {
            return signal.name == signalConfig.iSignalName;
        });
        ASSERT_NE(it, iSignalConfigs.end());

        auto j = it - iSignalConfigs.begin();
        EXPECT_EQ(signalConfig.startPosition, iSignalIPduMappingConfigs[j].startPosition);
        EXPECT_EQ(signalConfig.packingByteOrder, iSignalIPduMappingConfigs[j].packingByteOrder);
        EXPECT_EQ(signalConfig.length, iSignalConfigs[j].length);
        EXPECT_EQ(signalConfig.iSignalType, iSignalConfigs[j].type);
    }
}

// clang-format off
/// @addtogroup UT_S2SValidation_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// ========= ========================================================================= ================================================
/// Case      Test Case                                                                 Expected result
/// ========= ========================================================================= ================================================
///     1     Check getAndValidateEventConfig with inexistent event.                    Returned eventConfig has invalid configuration.
///
///     2     Check getAndValidateEventConfig without mapping to signal.                Returned eventConfig has invalid configuration.
///
///     3     Check getAndValidateEventConfig with mix of pdu mappings.                 Returned eventConfig has invalid configuration.
///
///     4     Check getAndValidateEventConfig with duplicate signal mapping.            Returned eventConfig has invalid configuration.
///
///     5     Check getAndValidateEventConfig with incorrect PDU length.                Returned eventConfig has invalid configuration.
///
///     6     Check getAndValidateEventConfig with incorrect signal length.             Returned eventConfig has invalid configuration.
/// ========= ========================================================================= ================================================
///
/// **Test Steps**
///     1. Call getAndValidateEventConfig.
///
/// @endverbatim
// clang-format on
namespace ValidationInvalidConfig
{
TEST_F(ValidateS2SConfigTest, InexistentEvent)
{
    flatbuffers::String name   = "notSoOriginalName";
    S2SEventConfig eventConfig = getAndValidateEventConfig(triggerToEventMappings, name);
    EXPECT_FALSE(eventConfig.isConfigurationValid);
}

TEST_F(ValidateS2SConfigTest, NoMappingToSignals)
{
    for (auto i = 0; i < 7; ++i)
    {
        auto& iSignalTriggering = *iSignalTriggerings[i];
        EXPECT_CALL(iSignalTriggering, iSignal).Times(AnyNumber()).WillRepeatedly(Return(nullptr));
    }

    S2SEventConfig eventConfig = getAndValidateEventConfig(triggerToEventMappings, defaultEventName);
    EXPECT_FALSE(eventConfig.isConfigurationValid);
}

TEST_F(ValidateS2SConfigTest, MixPduMappings)
{
    ISignalConfig iSignalConfig{"SIG8", 6, ISignalTypeEnum::Primitive};
    ISignalIPduMappingConfig iSignalIPduMappingConfig;
    ISignalIPduConfig iSignalIPduConfig;
    iSignalIPduConfig.createMoreThanOne = true;

    createTriggerToEventMapping(defaultEventName, iSignalConfig, iSignalIPduMappingConfig, iSignalIPduConfig);

    S2SEventConfig eventConfig = getAndValidateEventConfig(triggerToEventMappings, defaultEventName);
    EXPECT_FALSE(eventConfig.isConfigurationValid);
}

TEST_F(ValidateS2SConfigTest, DuplicateSignalMapping)
{
    ISignalConfig iSignalConfig{"SIG1", 6, ISignalTypeEnum::Primitive};
    createTriggerToEventMapping(defaultEventName, iSignalConfig);

    S2SEventConfig eventConfig = getAndValidateEventConfig(triggerToEventMappings, defaultEventName);
    EXPECT_FALSE(eventConfig.isConfigurationValid);
}

TEST_F(ValidateS2SConfigTest, IncorrectPduLength)
{
    auto& iPdu = *iPdus[0];
    EXPECT_CALL(iPdu, length).Times(AnyNumber()).WillRepeatedly(Return(0));

    S2SEventConfig eventConfig = getAndValidateEventConfig(triggerToEventMappings, defaultEventName);
    EXPECT_FALSE(eventConfig.isConfigurationValid);
}

TEST_F(ValidateS2SConfigTest, IncorrectSignalLength)
{
    auto& iSignal = *iSignals[0];
    EXPECT_CALL(iSignal, length).Times(AnyNumber()).WillRepeatedly(Return(0));

    S2SEventConfig eventConfig = getAndValidateEventConfig(triggerToEventMappings, defaultEventName);
    EXPECT_FALSE(eventConfig.isConfigurationValid);
}
} // namespace ValidationInvalidConfig

/// @addtogroup UT_S2SValidation_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check signal order from getAndValidateEventConfig**
///
/// **Test Steps**
///  1. Call getAndValidateEventConfig.
///  2. Check the order of the signals.
///
/// **Expected Result**
///  1. Returned eventConfig has valid configuration.
///  2. Signal order is correct.
///
/// @endverbatim
TEST_F(ValidateS2SConfigTest, SignalSorting)
{
    // Shuffle signals
    std::swap(iSignalIPduMappingConfigs[2], iSignalIPduMappingConfigs[3]);
    std::swap(iSignalConfigs[2], iSignalConfigs[3]);

    std::swap(iSignalIPduMappingConfigs[1], iSignalIPduMappingConfigs[4]);
    std::swap(iSignalConfigs[1], iSignalConfigs[4]);

    clearAndCreateAllMappings();

    S2SEventConfig eventConfig = getAndValidateEventConfig(triggerToEventMappings, defaultEventName);
    EXPECT_TRUE(eventConfig.isConfigurationValid);

    ASSERT_EQ(eventConfig.iSignalConfigs.size(), 7);

    for (auto i = 0; i < 7; ++i)
    {
        std::string name = "SIG" + std::to_string(i + 1);
        EXPECT_EQ(eventConfig.iSignalConfigs[i].iSignalName, name);
    }
}

/// @addtogroup UT_S2SValidation_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check getAndValidateEventConfig with no more signals then the current MSB signal**
///
/// **Test Steps**
///  1. Call getAndValidateEventConfig.
///
/// **Expected Result**
///  Returned eventConfig has valid configuration, the current MSB signal can go until the end of the PDU.
///
/// @endverbatim
TEST_F(ValidateS2SConfigTest, MSBLargerThanPDU)
{
    // SIG1 Length 8 Start Pos 7 MSB
    // SIG2 Length 33 Start Pos 15 MSB
    iSignalIPduMappingConfigs = {{ByteOrderEnum::MostSignificantByteFirst, 7},
                                 {ByteOrderEnum::MostSignificantByteFirst, 15}};
    // clang-format off
    iSignalConfigs            = {{"SIG1", 8, ISignalTypeEnum::Primitive},
                                 {"SIG2", 33, ISignalTypeEnum::Primitive}};
    // clang-format on
    clearAndCreateAllMappings();

    // Invalid configuration
    S2SEventConfig eventConfig = getAndValidateEventConfig(triggerToEventMappings, defaultEventName);
    EXPECT_FALSE(eventConfig.isConfigurationValid);

    // Valid configuration
    iSignalConfigs[1].length = 32;
    clearAndCreateAllMappings();

    eventConfig = getAndValidateEventConfig(triggerToEventMappings, defaultEventName);
    EXPECT_TRUE(eventConfig.isConfigurationValid);
}

/// @addtogroup UT_S2SValidation_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check getAndValidateEventConfig when next signal is MSB**
///
/// **Test Steps**
///  1. Call getAndValidateEventConfig.
///
/// **Expected Result**
///  Returned eventConfig has valid configuration, the current MSB signal can go up to the start position of the next one.
///
/// @endverbatim
TEST_F(ValidateS2SConfigTest, MSBIntersectsMSB)
{
    // SIG1 Length 9 Start Pos 7 MSB
    // SIG2 Length 3 Start Pos 15 MSB
    iSignalIPduMappingConfigs = {{ByteOrderEnum::MostSignificantByteFirst, 7},
                                 {ByteOrderEnum::MostSignificantByteFirst, 15}};
    // clang-format off
    iSignalConfigs            = {{"SIG1", 9, ISignalTypeEnum::Primitive},
                                 {"SIG2", 3, ISignalTypeEnum::Primitive}};
    // clang-format on
    clearAndCreateAllMappings();

    // Invalid configuration
    S2SEventConfig eventConfig = getAndValidateEventConfig(triggerToEventMappings, defaultEventName);
    EXPECT_FALSE(eventConfig.isConfigurationValid);

    // Valid configuration
    iSignalConfigs[0].length = 8;
    clearAndCreateAllMappings();

    eventConfig = getAndValidateEventConfig(triggerToEventMappings, defaultEventName);
    EXPECT_TRUE(eventConfig.isConfigurationValid);
}

/// @addtogroup UT_S2SValidation_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check getAndValidateEventConfig when next signal is LSB and does not extend on multiple bytes**
///
/// **Test Steps**
///  1. Call getAndValidateEventConfig.
///
/// **Expected Result**
///  Returned eventConfig has valid configuration, the current MSB signal can go up to the end position of the next one.
///
/// @endverbatim
TEST_F(ValidateS2SConfigTest, MSBOverlapsLSB1)
{
    // SIG1 Length 11 Start Pos 7 MSB
    // SIG2 Length 3 Start Pos 11 LSB
    iSignalIPduMappingConfigs = {{ByteOrderEnum::MostSignificantByteFirst, 7},
                                 {ByteOrderEnum::MostSignificantByteLast, 11}};
    // clang-format off
    iSignalConfigs            = {{"SIG1", 11, ISignalTypeEnum::Primitive},
                                 {"SIG2", 3, ISignalTypeEnum::Primitive}};
    // clang-format on
    clearAndCreateAllMappings();

    // Invalid configuration
    S2SEventConfig eventConfig = getAndValidateEventConfig(triggerToEventMappings, defaultEventName);
    EXPECT_FALSE(eventConfig.isConfigurationValid);

    // Valid configuration
    iSignalConfigs[1].length = 2;
    clearAndCreateAllMappings();

    eventConfig = getAndValidateEventConfig(triggerToEventMappings, defaultEventName);
    EXPECT_TRUE(eventConfig.isConfigurationValid);
}

/// @addtogroup UT_S2SValidation_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check getAndValidateEventConfig when next signal is LSB, does extend on multiple bytes and the start
/// position byte of the current MSB signal is equal to the start position byte of the next signal**
///
/// **Test Steps**
///  1. Call getAndValidateEventConfig.
///
/// **Expected Result**
///  The next signal overlaps with the current one and the configuration is invalid.
///
/// @endverbatim
TEST_F(ValidateS2SConfigTest, MSBOverlapsLSB2)
{
    // SIG1 Length 7 Start Pos 7 MSB
    // SIG2 Length 13 Start Pos 0 LSB
    iSignalIPduMappingConfigs = {{ByteOrderEnum::MostSignificantByteFirst, 7},
                                 {ByteOrderEnum::MostSignificantByteLast, 0}};
    // clang-format off
    iSignalConfigs            = {{"SIG1", 7, ISignalTypeEnum::Primitive},
                                 {"SIG2", 13, ISignalTypeEnum::Primitive}};
    // clang-format on
    clearAndCreateAllMappings();

    // Invalid configuration
    S2SEventConfig eventConfig = getAndValidateEventConfig(triggerToEventMappings, defaultEventName);
    EXPECT_FALSE(eventConfig.isConfigurationValid);

    // Valid configuration
    iSignalConfigs[1].length = 1;
    clearAndCreateAllMappings();

    eventConfig = getAndValidateEventConfig(triggerToEventMappings, defaultEventName);
    EXPECT_TRUE(eventConfig.isConfigurationValid);
}

/// @addtogroup UT_S2SValidation_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check getAndValidateEventConfig when next signal is LSB, does extend on multiple bytes and the start
/// position byte of the current MSB signal is not equal to the start position byte of the next signal**
///
/// **Test Steps**
///  1. Call getAndValidateEventConfig.
///
/// **Expected Result**
///  Returned eventConfig has valid configuration, the current MSB signal can go up to start byte of the next signal.
///
/// @endverbatim
TEST_F(ValidateS2SConfigTest, MSBOverlapsLSB3)
{
    // SIG1 Length 9 Start Pos 7 MSB
    // SIG2 Length 13 Start Pos 14 LSB
    iSignalIPduMappingConfigs = {{ByteOrderEnum::MostSignificantByteFirst, 7},
                                 {ByteOrderEnum::MostSignificantByteLast, 14}};
    // clang-format off
    iSignalConfigs            = {{"SIG1", 9, ISignalTypeEnum::Primitive},
                                 {"SIG2", 13, ISignalTypeEnum::Primitive}};
    // clang-format on
    clearAndCreateAllMappings();

    // Invalid configuration
    S2SEventConfig eventConfig = getAndValidateEventConfig(triggerToEventMappings, defaultEventName);
    EXPECT_FALSE(eventConfig.isConfigurationValid);

    // Valid configuration
    iSignalConfigs[0].length = 8;
    clearAndCreateAllMappings();

    eventConfig = getAndValidateEventConfig(triggerToEventMappings, defaultEventName);
    EXPECT_TRUE(eventConfig.isConfigurationValid);
}

/// @addtogroup UT_S2SValidation_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check getAndValidateEventConfig when the byte order of the current signal is Opaque and
/// length is multiple of 1 byte**
///
/// **Test Steps**
///  1. Call getAndValidateEventConfig.
///
/// **Expected Result**
///  Returned eventConfig has valid configuration, the length should always start on bit 0.
///
/// @endverbatim
TEST_F(ValidateS2SConfigTest, ByteOrderEnum_OpaqueNotMultipleOfOneByte)
{
    // SIG1 Length 8 Start Pos 0 LSB
    // SIG2 Length 7 Start Pos 8 Opaque
    iSignalIPduMappingConfigs = {{ByteOrderEnum::MostSignificantByteLast, 0}, {ByteOrderEnum::Opaque, 8}};
    // clang-format off
    iSignalConfigs            = {{"SIG1", 8, ISignalTypeEnum::Primitive},
                                 {"SIG2", 7, ISignalTypeEnum::Primitive}};
    // clang-format on
    clearAndCreateAllMappings();

    // Invalid configuration
    S2SEventConfig eventConfig = getAndValidateEventConfig(triggerToEventMappings, defaultEventName);
    EXPECT_FALSE(eventConfig.isConfigurationValid);

    // Valid configuration
    iSignalConfigs[1].length = 8;
    clearAndCreateAllMappings();

    eventConfig = getAndValidateEventConfig(triggerToEventMappings, defaultEventName);
    EXPECT_TRUE(eventConfig.isConfigurationValid);
}

/// @addtogroup UT_S2SValidation_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check getAndValidateEventConfig when the byte order of the current signal is Opaque and
/// startPosition is multiple of 1 byte**
///
/// **Test Steps**
///  1. Call getAndValidateEventConfig.
///
/// **Expected Result**
///  Returned eventConfig has valid configuration, the length should always start on bit 0.
///
/// @endverbatim
TEST_F(ValidateS2SConfigTest, ByteOrderEnum_OpaqueInvalidStartPosition)
{
    // SIG1 Length 8 Start Pos 0 LSB
    // SIG2 Length 8 Start Pos 9 Opaque
    iSignalIPduMappingConfigs = {{ByteOrderEnum::MostSignificantByteLast, 0}, {ByteOrderEnum::Opaque, 9}};
    // clang-format off
    iSignalConfigs            = {{"SIG1", 8, ISignalTypeEnum::Primitive},
                                 {"SIG2", 8, ISignalTypeEnum::Primitive}};
    // clang-format on
    clearAndCreateAllMappings();

    // Invalid configuration
    S2SEventConfig eventConfig = getAndValidateEventConfig(triggerToEventMappings, defaultEventName);
    EXPECT_FALSE(eventConfig.isConfigurationValid);

    // Valid configuration
    iSignalIPduMappingConfigs[1].startPosition = 8;
    clearAndCreateAllMappings();

    eventConfig = getAndValidateEventConfig(triggerToEventMappings, defaultEventName);
    EXPECT_TRUE(eventConfig.isConfigurationValid);
}

/// @addtogroup UT_S2SValidation_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check getAndValidateEventConfig when the next signal is LSB, has the same start byte as the current LSB
/// signal and overextends on multiple bytes**
///
/// **Test Steps**
///  1. Call getAndValidateEventConfig.
///
/// **Expected Result**
///  Returned eventConfig has valid configuration, the next signal should not overextend on multiple bytes. If it does
///  not overextend, it should not have an end bit larger or equal to the start bit of the current LSB signal.
///
/// @endverbatim
TEST_F(ValidateS2SConfigTest, LSBOverlapsLSB1)
{
    // SIG1 Length 10 Start Pos 4 LSB
    // SIG2 Length 16 Start Pos 0 LSB
    iSignalIPduMappingConfigs = {{ByteOrderEnum::MostSignificantByteLast, 4},
                                 {ByteOrderEnum::MostSignificantByteLast, 0}};
    // clang-format off
    iSignalConfigs            = {{"SIG1", 10, ISignalTypeEnum::Primitive},
                                 {"SIG2", 16, ISignalTypeEnum::Primitive}};
    // clang-format on
    clearAndCreateAllMappings();

    // Invalid configuration
    S2SEventConfig eventConfig = getAndValidateEventConfig(triggerToEventMappings, defaultEventName);
    EXPECT_FALSE(eventConfig.isConfigurationValid);

    // Invalid configuration
    iSignalConfigs[1].length = 5;
    clearAndCreateAllMappings();

    eventConfig = getAndValidateEventConfig(triggerToEventMappings, defaultEventName);
    EXPECT_FALSE(eventConfig.isConfigurationValid);

    // Valid configuration
    iSignalConfigs[1].length = 4;
    clearAndCreateAllMappings();

    eventConfig = getAndValidateEventConfig(triggerToEventMappings, defaultEventName);
    EXPECT_TRUE(eventConfig.isConfigurationValid);
}

/// @addtogroup UT_S2SValidation_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check getAndValidateEventConfig when the next signal is LSB, has the same start byte and a larger end
/// bit as the current LSB signal**
///
/// **Test Steps**
///  1. Call getAndValidateEventConfig.
///
/// **Expected Result**
///  Returned eventConfig has valid configuration, the next signal should not overextend on multiple bytes. If it does
///  not overextend, it should not have an end bit larger or equal to the start bit of the current LSB signal.
///
/// @endverbatim
TEST_F(ValidateS2SConfigTest, LSBOverlapsLSB2)
{
    // SIG1 Length 10 Start Pos 4 LSB
    // SIG2 Length 6 Start Pos 0 LSB
    iSignalIPduMappingConfigs = {{ByteOrderEnum::MostSignificantByteLast, 4},
                                 {ByteOrderEnum::MostSignificantByteLast, 0}};
    // clang-format off
    iSignalConfigs            = {{"SIG1", 10, ISignalTypeEnum::Primitive},
                                 {"SIG2", 6, ISignalTypeEnum::Primitive}};
    // clang-format on
    clearAndCreateAllMappings();

    // Invalid configuration
    S2SEventConfig eventConfig = getAndValidateEventConfig(triggerToEventMappings, defaultEventName);
    EXPECT_FALSE(eventConfig.isConfigurationValid);

    // Valid configuration
    iSignalConfigs[1].length = 4;
    clearAndCreateAllMappings();

    eventConfig = getAndValidateEventConfig(triggerToEventMappings, defaultEventName);
    EXPECT_TRUE(eventConfig.isConfigurationValid);
}

/// @addtogroup UT_S2SValidation_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check getAndValidateEventConfig when the next right most signal is MSB, it starts on the same byte as
/// the current LSB signal and the end position of the next signal is on the same byte**
///
/// **Test Steps**
///  1. Call getAndValidateEventConfig.
///
/// **Expected Result**
///  Returned eventConfig has valid configuration, the current LSB signal can go up to the end of PDU.
///
/// @endverbatim
TEST_F(ValidateS2SConfigTest, LSBLargerThanPdu1)
{
    // SIG1 Length 35 Start Pos 6 LSB
    // SIG2 Length 6 Start Pos 5 MSB
    iSignalIPduMappingConfigs = {{ByteOrderEnum::MostSignificantByteLast, 6},
                                 {ByteOrderEnum::MostSignificantByteFirst, 5}};
    // clang-format off
    iSignalConfigs            = {{"SIG1", 35, ISignalTypeEnum::Primitive},
                                 {"SIG2", 6, ISignalTypeEnum::Primitive}};
    // clang-format on
    clearAndCreateAllMappings();

    // Invalid configuration
    S2SEventConfig eventConfig = getAndValidateEventConfig(triggerToEventMappings, defaultEventName);
    EXPECT_FALSE(eventConfig.isConfigurationValid);

    // Valid configuration
    iSignalConfigs[0].length = 34;
    clearAndCreateAllMappings();

    eventConfig = getAndValidateEventConfig(triggerToEventMappings, defaultEventName);
    EXPECT_TRUE(eventConfig.isConfigurationValid);
}

/// @addtogroup UT_S2SValidation_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check getAndValidateEventConfig when the next right most signal is MSB, it starts on the same byte as
/// the current LSB signal and the next signal extends over 1 byte**
///
/// **Test Steps**
///  1. Call getAndValidateEventConfig.
///
/// **Expected Result**
///  Returned eventConfig has valid configuration, the current LSB signal can go up to the end of next right most signal.
///
/// @endverbatim
TEST_F(ValidateS2SConfigTest, LSBOverlapsMSB1)
{
    // SIG1 Length 9 Start Pos 4 LSB
    // SIG2 Length 6 Start Pos 1 MSB
    iSignalIPduMappingConfigs = {{ByteOrderEnum::MostSignificantByteLast, 4},
                                 {ByteOrderEnum::MostSignificantByteFirst, 1}};
    // clang-format off
    iSignalConfigs            = {{"SIG1", 9, ISignalTypeEnum::Primitive},
                                 {"SIG2", 6, ISignalTypeEnum::Primitive}};
    // clang-format on
    clearAndCreateAllMappings();

    // Invalid configuration
    S2SEventConfig eventConfig = getAndValidateEventConfig(triggerToEventMappings, defaultEventName);
    EXPECT_FALSE(eventConfig.isConfigurationValid);

    // Valid configuration
    iSignalConfigs[0].length = 8;
    clearAndCreateAllMappings();

    eventConfig = getAndValidateEventConfig(triggerToEventMappings, defaultEventName);
    EXPECT_TRUE(eventConfig.isConfigurationValid);
}

/// @addtogroup UT_S2SValidation_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check getAndValidateEventConfig when the next right most signal is MSB, it starts on the same byte as
/// the current LSB signal and the next signal extends over more than 1 bytes**
///
/// **Test Steps**
///  1. Call getAndValidateEventConfig.
///
/// **Expected Result**
///  Returned eventConfig has valid configuration, the current LSB signal can go up to the end of its starting position
///  byte.
///
/// @endverbatim
TEST_F(ValidateS2SConfigTest, LSBOverlapsMSB2)
{
    // SIG1 Length 5 Start Pos 4 LSB
    // SIG2 Length 16 Start Pos 1 MSB
    iSignalIPduMappingConfigs = {{ByteOrderEnum::MostSignificantByteLast, 4},
                                 {ByteOrderEnum::MostSignificantByteFirst, 1}};
    // clang-format off
    iSignalConfigs            = {{"SIG1", 5, ISignalTypeEnum::Primitive},
                                 {"SIG2", 16, ISignalTypeEnum::Primitive}};
    // clang-format on
    clearAndCreateAllMappings();

    // Invalid configuration
    S2SEventConfig eventConfig = getAndValidateEventConfig(triggerToEventMappings, defaultEventName);
    EXPECT_FALSE(eventConfig.isConfigurationValid);

    // Valid configuration
    iSignalConfigs[0].length = 4;
    clearAndCreateAllMappings();

    eventConfig = getAndValidateEventConfig(triggerToEventMappings, defaultEventName);
    EXPECT_TRUE(eventConfig.isConfigurationValid);
}

/// @addtogroup UT_S2SValidation_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check getAndValidateEventConfig when the next right most signal is MSB, it does not start on the same
/// byte as the current LSB signal and the end position of the next signal is on the same byte as its starting position**
///
/// **Test Steps**
///  1. Call getAndValidateEventConfig.
///
/// **Expected Result**
///  Returned eventConfig has valid configuration, the current LSB signal can go up to the end of next right most signal.
///
/// @endverbatim
TEST_F(ValidateS2SConfigTest, LSBOverlapsMSB3)
{
    // SIG1 Length 6 Start Pos 4 LSB
    // SIG2 Length 6 Start Pos 14 MSB
    iSignalIPduMappingConfigs = {{ByteOrderEnum::MostSignificantByteLast, 4},
                                 {ByteOrderEnum::MostSignificantByteFirst, 14}};
    // clang-format off
    iSignalConfigs            = {{"SIG1", 6, ISignalTypeEnum::Primitive},
                                 {"SIG2", 6, ISignalTypeEnum::Primitive}};
    // clang-format on
    clearAndCreateAllMappings();

    // Invalid configuration
    S2SEventConfig eventConfig = getAndValidateEventConfig(triggerToEventMappings, defaultEventName);
    EXPECT_FALSE(eventConfig.isConfigurationValid);

    // Valid configuration
    iSignalConfigs[0].length = 5;
    clearAndCreateAllMappings();

    eventConfig = getAndValidateEventConfig(triggerToEventMappings, defaultEventName);
    EXPECT_TRUE(eventConfig.isConfigurationValid);
}

/// @addtogroup UT_S2SValidation_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check getAndValidateEventConfig when the next right most signal is MSB, it does not start on the same
/// byte as the current LSB signal and the next signal extends over more bytes**
///
/// **Test Steps**
///  1. Call getAndValidateEventConfig.
///
/// **Expected Result**
///  Returned eventConfig has valid configuration, the current LSB signal can go up to the next signal start byte.
///
/// @endverbatim
TEST_F(ValidateS2SConfigTest, LSBOverlapsMSB4)
{
    // SIG1 Length 5 Start Pos 4 LSB
    // SIG2 Length 9 Start Pos 14 MSB
    iSignalIPduMappingConfigs = {{ByteOrderEnum::MostSignificantByteLast, 4},
                                 {ByteOrderEnum::MostSignificantByteFirst, 14}};
    // clang-format off
    iSignalConfigs            = {{"SIG1", 5, ISignalTypeEnum::Primitive},
                                 {"SIG2", 9, ISignalTypeEnum::Primitive}};
    // clang-format on
    clearAndCreateAllMappings();

    // Invalid configuration
    S2SEventConfig eventConfig = getAndValidateEventConfig(triggerToEventMappings, defaultEventName);
    EXPECT_FALSE(eventConfig.isConfigurationValid);

    // Valid configuration
    iSignalConfigs[0].length = 4;
    clearAndCreateAllMappings();

    eventConfig = getAndValidateEventConfig(triggerToEventMappings, defaultEventName);
    EXPECT_TRUE(eventConfig.isConfigurationValid);
}

/// @addtogroup UT_S2SValidation_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check getAndValidateEventConfig when the next right most signal is LSB and it starts on the same byte
/// as the current signal**
///
/// **Test Steps**
///  1. Call getAndValidateEventConfig.
///
/// **Expected Result**
///  Returned eventConfig has valid configuration, the current signal can go to the end of the PDU.
///
/// @endverbatim
TEST_F(ValidateS2SConfigTest, LSBLargerThanPdu2)
{
    // SIG1 Length 35 Start Pos 6 LSB
    // SIG2 Length 6 Start Pos 0 LSB
    iSignalIPduMappingConfigs = {{ByteOrderEnum::MostSignificantByteLast, 6},
                                 {ByteOrderEnum::MostSignificantByteLast, 0}};
    // clang-format off
    iSignalConfigs            = {{"SIG1", 35, ISignalTypeEnum::Primitive},
                                 {"SIG2", 6, ISignalTypeEnum::Primitive}};
    // clang-format on
    clearAndCreateAllMappings();

    // Invalid configuration
    S2SEventConfig eventConfig = getAndValidateEventConfig(triggerToEventMappings, defaultEventName);
    EXPECT_FALSE(eventConfig.isConfigurationValid);

    // Valid configuration
    iSignalConfigs[0].length = 34;
    clearAndCreateAllMappings();

    eventConfig = getAndValidateEventConfig(triggerToEventMappings, defaultEventName);
    EXPECT_TRUE(eventConfig.isConfigurationValid);
}

/// @addtogroup UT_S2SValidation_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check getAndValidateEventConfig when the next right most signal is LSB and it does not start on the
/// same byte as the current signal**
///
/// **Test Steps**
///  1. Call getAndValidateEventConfig.
///
/// **Expected Result**
///  Returned eventConfig has valid configuration, the current signal can go up to start position of the next right most
///  signal.
///
/// @endverbatim
TEST_F(ValidateS2SConfigTest, LSBOverlapsLSB5)
{
    // SIG1 Length 6 Start Pos 4 LSB
    // SIG2 Length 5 Start Pos 9 LSB
    iSignalIPduMappingConfigs = {{ByteOrderEnum::MostSignificantByteLast, 4},
                                 {ByteOrderEnum::MostSignificantByteLast, 9}};
    // clang-format off
    iSignalConfigs            = {{"SIG1", 6, ISignalTypeEnum::Primitive},
                                 {"SIG2", 5, ISignalTypeEnum::Primitive}};
    // clang-format on
    clearAndCreateAllMappings();

    // Invalid configuration
    S2SEventConfig eventConfig = getAndValidateEventConfig(triggerToEventMappings, defaultEventName);
    EXPECT_FALSE(eventConfig.isConfigurationValid);

    // Valid configuration
    iSignalConfigs[0].length = 5;
    clearAndCreateAllMappings();

    eventConfig = getAndValidateEventConfig(triggerToEventMappings, defaultEventName);
    EXPECT_TRUE(eventConfig.isConfigurationValid);
}

/// @addtogroup UT_S2SValidation_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check getAndValidateEventConfig when there are no more signals then the current LSB signal**
///
/// **Test Steps**
///  1. Call getAndValidateEventConfig.
///
/// **Expected Result**
///  Returned eventConfig has valid configuration, the current LSB signal can go until the end of the PDU.
///
/// @endverbatim
TEST_F(ValidateS2SConfigTest, LSBLargerThanPdu3)
{
    // SIG1 Length 8 Start Pos 7 MSB
    // SIG2 Length 33 Start Pos 8 LSB
    iSignalIPduMappingConfigs = {{ByteOrderEnum::MostSignificantByteFirst, 7},
                                 {ByteOrderEnum::MostSignificantByteLast, 8}};
    // clang-format off
    iSignalConfigs            = {{"SIG1", 8, ISignalTypeEnum::Primitive},
                                 {"SIG2", 33, ISignalTypeEnum::Primitive}};
    // clang-format on
    clearAndCreateAllMappings();

    // Invalid configuration
    S2SEventConfig eventConfig = getAndValidateEventConfig(triggerToEventMappings, defaultEventName);
    EXPECT_FALSE(eventConfig.isConfigurationValid);

    // Valid configuration
    iSignalConfigs[1].length = 32;
    clearAndCreateAllMappings();

    eventConfig = getAndValidateEventConfig(triggerToEventMappings, defaultEventName);
    EXPECT_TRUE(eventConfig.isConfigurationValid);
}

/// @addtogroup UT_S2SValidation_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check getAndValidateEventConfig when getRightMostSignal returns the right most signal from the next
/// byte which is equal to the next signal**
///
/// **Test Steps**
///  1. Call getAndValidateEventConfig.
///
/// **Expected Result**
///  Returned eventConfig has valid configuration.
///
/// @endverbatim
TEST_F(ValidateS2SConfigTest, GetRightMostSignal1)
{
    // SIG1 Length 5 Start Pos 4 LSB
    // SIG2 Length 6 Start Pos 13 MSB
    // SIG3 Length 8 Start Pos 18 MSB
    iSignalIPduMappingConfigs = {{ByteOrderEnum::MostSignificantByteLast, 4},
                                 {ByteOrderEnum::MostSignificantByteFirst, 13},
                                 {ByteOrderEnum::MostSignificantByteFirst, 18}};
    // clang-format off
    iSignalConfigs            = {{"SIG1", 5, ISignalTypeEnum::Primitive},
                                 {"SIG2", 6, ISignalTypeEnum::Primitive},
                                 {"SIG3", 8, ISignalTypeEnum::Primitive}};
    // clang-format on
    clearAndCreateAllMappings();

    // Invalid configuration
    S2SEventConfig eventConfig = getAndValidateEventConfig(triggerToEventMappings, defaultEventName);
    EXPECT_FALSE(eventConfig.isConfigurationValid);

    // Valid configuration
    iSignalConfigs[0].length = 4;
    clearAndCreateAllMappings();

    eventConfig = getAndValidateEventConfig(triggerToEventMappings, defaultEventName);
    EXPECT_TRUE(eventConfig.isConfigurationValid);
}

/// @addtogroup UT_S2SValidation_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check getAndValidateEventConfig when getRightMostSignal returns the right most MSB signal from the same
/// start byte**
///
/// **Test Steps**
///  1. Call getAndValidateEventConfig.
///
/// **Expected Result**
///  Returned eventConfig has valid configuration.
///
/// @endverbatim
TEST_F(ValidateS2SConfigTest, GetRightMostSignal2)
{
    // SIG1 Length 11 Start Pos 4 LSB
    // SIG2 Length 6 Start Pos 3 MSB
    // SIG3 Length 8 Start Pos 19 MSB
    iSignalIPduMappingConfigs = {{ByteOrderEnum::MostSignificantByteLast, 4},
                                 {ByteOrderEnum::MostSignificantByteFirst, 3},
                                 {ByteOrderEnum::MostSignificantByteFirst, 18}};
    // clang-format off
    iSignalConfigs            = {{"SIG1", 11, ISignalTypeEnum::Primitive},
                                 {"SIG2", 6, ISignalTypeEnum::Primitive},
                                 {"SIG3", 8, ISignalTypeEnum::Primitive}};
    // clang-format on
    clearAndCreateAllMappings();

    // Invalid configuration
    S2SEventConfig eventConfig = getAndValidateEventConfig(triggerToEventMappings, defaultEventName);
    EXPECT_FALSE(eventConfig.isConfigurationValid);

    // Valid configuration
    iSignalConfigs[0].length = 10;
    clearAndCreateAllMappings();

    eventConfig = getAndValidateEventConfig(triggerToEventMappings, defaultEventName);
    EXPECT_TRUE(eventConfig.isConfigurationValid);
}

/// @addtogroup UT_S2SValidation_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check getAndValidateEventConfig when getRightMostSignal returns the right most MSB signal from the same
/// start byte which is not equal to the next signal**
///
/// **Test Steps**
///  1. Call getAndValidateEventConfig.
///
/// **Expected Result**
///  Returned eventConfig has valid configuration.
///
/// @endverbatim
TEST_F(ValidateS2SConfigTest, GetRightMostSignal3)
{
    // SIG1 Length 7 Start Pos 4 LSB
    // SIG2 Length 4 Start Pos 0 LSB
    // SIG3 Length 8 Start Pos 10 LSB
    iSignalIPduMappingConfigs = {{ByteOrderEnum::MostSignificantByteLast, 4},
                                 {ByteOrderEnum::MostSignificantByteLast, 0},
                                 {ByteOrderEnum::MostSignificantByteLast, 10}};
    // clang-format off
    iSignalConfigs            = {{"SIG1", 7, ISignalTypeEnum::Primitive},
                                 {"SIG2", 4, ISignalTypeEnum::Primitive},
                                 {"SIG3", 8, ISignalTypeEnum::Primitive}};
    // clang-format on
    clearAndCreateAllMappings();

    // Invalid configuration
    S2SEventConfig eventConfig = getAndValidateEventConfig(triggerToEventMappings, defaultEventName);
    EXPECT_FALSE(eventConfig.isConfigurationValid);

    // Valid configuration
    iSignalConfigs[0].length = 6;
    clearAndCreateAllMappings();

    eventConfig = getAndValidateEventConfig(triggerToEventMappings, defaultEventName);
    EXPECT_TRUE(eventConfig.isConfigurationValid);
}

/// @addtogroup UT_S2SValidation_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check getAndValidateEventConfig with array signal type and Opaque byte order**
///
/// **Test Steps**
///  1. Call getAndValidateEventConfig.
///
/// **Expected Result**
///  Returned eventConfig has valid configuration.
///
/// @endverbatim
TEST_F(ValidateS2SConfigTest, ArrayInvalidByteOrder)
{
    // SIG1 Length 8 Start Pos 0 Opaque
    // SIG2 Length 8 Start Pos 8 MSB
    iSignalIPduMappingConfigs = {{ByteOrderEnum::Opaque, 0}, {ByteOrderEnum::MostSignificantByteFirst, 8}};
    // clang-format off
    iSignalConfigs            = {{"SIG1", 8, ISignalTypeEnum::Array},
                                 {"SIG2", 8, ISignalTypeEnum::Array}};
    // clang-format on
    clearAndCreateAllMappings();

    // Invalid configuration
    S2SEventConfig eventConfig = getAndValidateEventConfig(triggerToEventMappings, defaultEventName);
    EXPECT_FALSE(eventConfig.isConfigurationValid);

    // Valid configuration
    iSignalIPduMappingConfigs[1].packingByteOrder = ByteOrderEnum::Opaque;
    clearAndCreateAllMappings();

    eventConfig = getAndValidateEventConfig(triggerToEventMappings, defaultEventName);
    EXPECT_TRUE(eventConfig.isConfigurationValid);
}

/// @addtogroup UT_S2SValidation_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check getRightMostSignal with same byte index**
///
/// **Test Steps**
///  1. Call getRightMostSignal and check what happens if the number of most significant pdu bytes of start
///     and enposition are the same and the iteration has not gone too far.
///
/// **Expected Result**
///  The address of the last signal configuration is returned.
///
/// @endverbatim
TEST_F(ValidateS2SConfigTest, SameByteIndexIsDetected)
{
    uint32_t nextIndex = 0;
    // clang-format off
    const S2SEventConfig eventConfig = {
        0,
        0,
        {
            {"", 34, 1, ByteOrderEnum::MostSignificantByteFirst, ISignalTypeEnum::Array},
            {"", 40, 10, ByteOrderEnum::MostSignificantByteFirst, ISignalTypeEnum::Array},
            {"", 40, 10, ByteOrderEnum::MostSignificantByteFirst, ISignalTypeEnum::Array},
        },
        false};
    // clang-format on
    const PduPosition currentPos = {4, 2};

    auto ret = getRightMostSignal(nextIndex, eventConfig, currentPos);
    EXPECT_EQ(ret, &eventConfig.iSignalConfigs[2]);
}

/// @addtogroup UT_S2SValidation_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check getRightMostSignal with same byte index**
///
/// **Test Steps**
///  1. Call validateOneEventConfig with S2SEventConfig size 0.
///
/// **Expected Result**
///  validateOneEventConfig returns false.
///
/// @endverbatim
TEST_F(ValidateS2SConfigTest, validateOneEventConfig_Overflow)
{
    uint32_t nextIndex         = 0;
    S2SEventConfig eventConfig = {0, 0, {{}}, false};
    eventConfig.iSignalConfigs.clear();

    EXPECT_FALSE(validateOneEventConfig(eventConfig, nextIndex));
}

/// @addtogroup UT_S2SValidation_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check getRightMostSignal with same byte index**
///
/// **Test Steps**
///  1. Call getMaxAllowedByteLast with idx max.
///
/// **Expected Result**
///  Returned member variable of PduPosition are 0.
///
/// @endverbatim
TEST_F(ValidateS2SConfigTest, getMaxAllowedByteLast_Overflow)
{
    uint32_t nextIndex = UINT32_MAX;
    const PduPosition expected{0U, 0U};
    // clang-format off
    const S2SEventConfig eventConfig = {
        0,
        0,
        {
            {"", 34, 1, ByteOrderEnum::MostSignificantByteFirst, ISignalTypeEnum::Array},
            {"", 40, 10, ByteOrderEnum::MostSignificantByteFirst, ISignalTypeEnum::Array},
            {"", 40, 10, ByteOrderEnum::MostSignificantByteFirst, ISignalTypeEnum::Array},
        },
        false};
    // clang-format on
    const PduPosition currentPos = {4, 2};

    auto ret = getMaxAllowedByteLast(eventConfig, nextIndex, currentPos);

    EXPECT_EQ(ret.PduByte, expected.PduByte);
    EXPECT_EQ(ret.PduBit, expected.PduBit);
}

/// @addtogroup UT_S2SValidation_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check getRightMostSignal with parameter which cause overflow**
///
/// **Test Steps**
///  1. Call getRightMostSignal with same nextIndex as eventConfig.iSignalConfigs.size().
///  2. Call getRightMostSignal with nextIndex 1 greater than eventConfig.iSignalConfigs.size().
///  3. Call getRightMostSignal with nextIndex max.
///
/// **Expected Result**
///  1. nullptr is returned.
///  2. nullptr is returned.
///  3. nullptr is returned.
///
/// @endverbatim
TEST_F(ValidateS2SConfigTest, getRightMostSignal_Overflow)
{
    uint32_t nextIndex = UINT32_MAX;
    // clang-format off
    const S2SEventConfig eventConfig = {
        0,
        0,
        {
            {"", 34, 1, ByteOrderEnum::MostSignificantByteFirst, ISignalTypeEnum::Array},
            {"", 40, 10, ByteOrderEnum::MostSignificantByteFirst, ISignalTypeEnum::Array},
            {"", 40, 10, ByteOrderEnum::MostSignificantByteFirst, ISignalTypeEnum::Array},
        },
        false};
    // clang-format on
    const PduPosition currentPos = {4, 2};

    auto ret = getRightMostSignal(static_cast<uint32_t>(eventConfig.iSignalConfigs.size()), eventConfig, currentPos);
    EXPECT_TRUE(ret == nullptr);

    ret = getRightMostSignal(static_cast<uint32_t>(eventConfig.iSignalConfigs.size() + 1), eventConfig, currentPos);
    EXPECT_TRUE(ret == nullptr);

    ret = getRightMostSignal(nextIndex, eventConfig, currentPos);
    EXPECT_TRUE(ret == nullptr);
}

/// @addtogroup UT_S2SValidation_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check that nullptr check in getAndValidateEventConfig() works correctly**
///
/// **Test Steps**
///  1. Call getAndValidateEventConfig with four valid SignalTriggeringToEventMap and three invalid
///     SignalTriggeringToEventMap (containing null pointer elements) as arguments.
///
/// **Expected Result**
///  1. getAndValidateEventConfig returns without causing any undefined behavior.
///  2. Returned eventConfig has a valid configuration and contains four iSignalConfigs.
///
/// @endverbatim
TEST_F(ValidateS2SConfigTest, getAndValidateEventConfig_CheckNullptr)
{
    auto& triggerToEventMapping = *triggerToEventMappings[0];
    EXPECT_CALL(triggerToEventMapping, iSignalTrigerring).WillOnce(Return(nullptr));

    auto& iSignal = *iSignals[2];
    EXPECT_CALL(iSignal, iSignalIPduMapping).WillOnce(Return(nullptr));

    auto& iSignalIPduMapping = *iSignalIPduMappings[6];
    EXPECT_CALL(iSignalIPduMapping, iSignalIPdu).WillOnce(Return(nullptr));

    S2SEventConfig eventConfig = getAndValidateEventConfig(triggerToEventMappings, defaultEventName);
    EXPECT_TRUE(eventConfig.isConfigurationValid);
    ASSERT_EQ(eventConfig.iSignalConfigs.size(), 4);
}

/// @addtogroup UT_S2SValidation_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check that nullptr check in getMaxAllowedByteLast() works correctly**
///
/// **Test Steps**
///  1. Call getMaxAllowedByteLast with invalid idx.
///
/// **Expected Result**
///  1. getMaxAllowedByteLast returns without causing any undefined behavior.
///  2. Returned member variable of PduPosition are 0.
///
/// @endverbatim
TEST_F(ValidateS2SConfigTest, getMaxAllowedByteLast_CheckNullptr)
{
    uint32_t nextIndex = UINT32_MAX - 1UL;
    const PduPosition expected{0U, 0U};
    // clang-format off
    const S2SEventConfig eventConfig = {
        0,
        0,
        {
            {"", 34, 1, ByteOrderEnum::MostSignificantByteFirst, ISignalTypeEnum::Array},
            {"", 40, 10, ByteOrderEnum::MostSignificantByteFirst, ISignalTypeEnum::Array},
            {"", 40, 10, ByteOrderEnum::MostSignificantByteFirst, ISignalTypeEnum::Array},
        },
        false};
    // clang-format on
    const PduPosition currentPos = {4, 2};

    auto ret = getMaxAllowedByteLast(eventConfig, nextIndex, currentPos);

    EXPECT_EQ(ret.PduByte, expected.PduByte);
    EXPECT_EQ(ret.PduBit, expected.PduBit);
}

} // namespace testing
} // namespace s2s
} // namespace com
