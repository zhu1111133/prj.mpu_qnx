#include "s2s_validation.cpp"

#include "gtest/gtest.h"

namespace com
{
namespace s2s
{
namespace testing
{
class ValidateS2SConfigTest : public ::testing::Test
{
public:
    ValidateS2SConfigTest()
    {
    }

    // Test interface
protected:
    virtual void SetUp() override
    {
        resetMaps();
    }
    virtual void TearDown() override
    {
    }

    void resetMaps()
    {
        serviceInstanceToSignalMapping.clear();
        iSignals.clear();
        iSignalIPdus.clear();
        iSignalGroups.clear();
        e2eConfigs.clear();

        // SIG1 Length 7 Start Pos 7 MSB
        // SIG2 Length 3 Start Pos 0 MSB
        // SIG3 Length 4 Start Pos 10 LSB
        // SIG5 Length 2 Start Pos 9 MSB
        // SIG5 Length 8 Start Pos 19 LSB
        // SIG6 Length 8 Start Pos 18 MSB
        // SIG7 Lenght 8 Start Pos 32 Opaque

        serviceInstanceToSignalMapping[std::make_tuple(99, 19, 1)]
            = {"SIG1", "SIG2", "SIG3", "SIG4", "SIG5", "SIG6", "SIG7"};

        iSignals["SIG1"] = {DataTypePolicyEnum::networkRepresentationFromComSpec, 7, ISignalTypeEnum::primitive};
        iSignals["SIG2"] = {DataTypePolicyEnum::networkRepresentationFromComSpec, 3, ISignalTypeEnum::primitive};
        iSignals["SIG3"] = {DataTypePolicyEnum::networkRepresentationFromComSpec, 4, ISignalTypeEnum::primitive};
        iSignals["SIG4"] = {DataTypePolicyEnum::networkRepresentationFromComSpec, 2, ISignalTypeEnum::primitive};
        iSignals["SIG5"] = {DataTypePolicyEnum::networkRepresentationFromComSpec, 8, ISignalTypeEnum::primitive};
        iSignals["SIG6"] = {DataTypePolicyEnum::networkRepresentationFromComSpec, 8, ISignalTypeEnum::primitive};
        iSignals["SIG7"] = {DataTypePolicyEnum::networkRepresentationFromComSpec, 8, ISignalTypeEnum::primitive};

        std::map<std::string, ISignalToIPduMapping> iSignalToIPduMappings;
        iSignalIPdus.push_back({"PDU1",
                                5,
                                0,
                                0,
                                {{"SIG1", {ByteOrderEnum::mostSignificantByteFirst, 7}},
                                 {"SIG2", {ByteOrderEnum::mostSignificantByteFirst, 0}},
                                 {"SIG3", {ByteOrderEnum::mostSignificantByteLast, 10}},
                                 {"SIG4", {ByteOrderEnum::mostSignificantByteFirst, 9}},
                                 {"SIG5", {ByteOrderEnum::mostSignificantByteLast, 19}},
                                 {"SIG6", {ByteOrderEnum::mostSignificantByteFirst, 18}},
                                 {"SIG7", {ByteOrderEnum::opaque, 32}}},
                                e2eConfigs});

        desc.profileName             = "PROFILE_04";
        desc.maxDeltaCounter         = 2;
        desc.windowSizeValid         = 5;
        desc.windowSizeInvalid       = 5;
        desc.windowSizeInit          = 5;
        desc.clearFromValidToInvalid = true;
        desc.maxErrorStateInit       = 3;
        desc.maxErrorStateInvalid    = 3;
        desc.maxErrorStateValid      = 3;
        desc.minOkStateInit          = 2;
        desc.minOkStateInvalid       = 2;
        desc.minOkStateValid         = 2;
    }

public:
    std::map<std::tuple<uint32_t, uint32_t, uint32_t>, std::vector<std::string>> serviceInstanceToSignalMapping;
    std::map<std::string, ::com::s2s::ISignal> iSignals;
    std::vector<::com::s2s::IPdu> iSignalIPdus;
    std::map<std::string, ::com::s2s::ISignalGroup> iSignalGroups;
    std::vector<::com::s2s::S2SE2EConfig> e2eConfigs;
    ::com::s2s::EndToEndTransformationDescription desc;
};

TEST_F(ValidateS2SConfigTest, TestValidConfiguration)
{
    S2SEventConfig eventConfig
        = getAndValidateEventConfig(99, 19, 1, serviceInstanceToSignalMapping, iSignals, iSignalGroups, iSignalIPdus);
    EXPECT_TRUE(eventConfig.isConfigurationValid);

    auto iPdu = iSignalIPdus[0];
    EXPECT_EQ(eventConfig.pduLength, 5);
    EXPECT_EQ(eventConfig.iSignalConfigs.size(), 7);

    // Verify each signal from the structure
    for (uint8_t i = 0; i < eventConfig.iSignalConfigs.size(); i++)
    {
        auto& signalConfig = eventConfig.iSignalConfigs[i];
        auto signalIt      = iSignals.find(signalConfig.iSignalName);
        auto pduIt         = iPdu.iSignalToIPduMappings.find(signalConfig.iSignalName);
        if (signalIt != iSignals.end() && pduIt != iPdu.iSignalToIPduMappings.end())
        {
            EXPECT_EQ(signalConfig.startPosition, pduIt->second.startPosition);
            EXPECT_EQ(signalConfig.packingByteOrder, pduIt->second.packingByteOrder);
            EXPECT_EQ(signalConfig.length, signalIt->second.length);
            EXPECT_EQ(signalConfig.iSignalType, signalIt->second.iSignalType);
        }
        else
        {
            EXPECT_FALSE(true);
        }
    }
}

TEST_F(ValidateS2SConfigTest, InexistentEvent)
{
    S2SEventConfig eventConfig = getAndValidateEventConfig(100,
                                                           100,
                                                           100,
                                                           serviceInstanceToSignalMapping,
                                                           iSignals,
                                                           iSignalGroups,
                                                           iSignalIPdus);
    EXPECT_FALSE(eventConfig.isConfigurationValid);
}

TEST_F(ValidateS2SConfigTest, NoMappingToSignals)
{
    serviceInstanceToSignalMapping[std::make_tuple(99, 19, 1)].clear();

    S2SEventConfig eventConfig
        = getAndValidateEventConfig(99, 19, 1, serviceInstanceToSignalMapping, iSignals, iSignalGroups, iSignalIPdus);
    EXPECT_FALSE(eventConfig.isConfigurationValid);
}

TEST_F(ValidateS2SConfigTest, DuplicateSignalMapping)
{
    serviceInstanceToSignalMapping[std::make_tuple(99, 19, 1)].push_back("SIG1");

    S2SEventConfig eventConfig
        = getAndValidateEventConfig(99, 19, 1, serviceInstanceToSignalMapping, iSignals, iSignalGroups, iSignalIPdus);
    EXPECT_FALSE(eventConfig.isConfigurationValid);
}

TEST_F(ValidateS2SConfigTest, IncorrectSignalToPDUMapping)
{
    iSignalIPdus[0].iSignalToIPduMappings.erase("SIG4");

    S2SEventConfig eventConfig
        = getAndValidateEventConfig(99, 19, 1, serviceInstanceToSignalMapping, iSignals, iSignalGroups, iSignalIPdus);
    EXPECT_FALSE(eventConfig.isConfigurationValid);

    iSignalIPdus[0].iSignalToIPduMappings["SIG8"] = {ByteOrderEnum::mostSignificantByteFirst, 18};
    eventConfig
        = getAndValidateEventConfig(99, 19, 1, serviceInstanceToSignalMapping, iSignals, iSignalGroups, iSignalIPdus);
    EXPECT_FALSE(eventConfig.isConfigurationValid);
}

TEST_F(ValidateS2SConfigTest, IncorrectPduLength)
{
    iSignalIPdus[0].length = 0;

    S2SEventConfig eventConfig
        = getAndValidateEventConfig(99, 19, 1, serviceInstanceToSignalMapping, iSignals, iSignalGroups, iSignalIPdus);
    EXPECT_FALSE(eventConfig.isConfigurationValid);
}

TEST_F(ValidateS2SConfigTest, EventMappedToInexistentSignal)
{
    serviceInstanceToSignalMapping[std::make_tuple(99, 19, 1)].push_back("SIG8");
    iSignalIPdus[0].iSignalToIPduMappings["SIG8"] = {ByteOrderEnum::mostSignificantByteFirst, 18};

    S2SEventConfig eventConfig
        = getAndValidateEventConfig(99, 19, 1, serviceInstanceToSignalMapping, iSignals, iSignalGroups, iSignalIPdus);
    EXPECT_FALSE(eventConfig.isConfigurationValid);
}

TEST_F(ValidateS2SConfigTest, IncorrectSignalLength)
{
    iSignals["SIG1"].length = 0;

    S2SEventConfig eventConfig
        = getAndValidateEventConfig(99, 19, 1, serviceInstanceToSignalMapping, iSignals, iSignalGroups, iSignalIPdus);
    EXPECT_FALSE(eventConfig.isConfigurationValid);
}

TEST_F(ValidateS2SConfigTest, SignalSorting)
{
    // Shuffle signals
    auto mapKey                               = std::make_tuple(99, 19, 1);
    auto tmp                                  = serviceInstanceToSignalMapping[mapKey][3];
    serviceInstanceToSignalMapping[mapKey][3] = serviceInstanceToSignalMapping[mapKey][2];
    serviceInstanceToSignalMapping[mapKey][2] = tmp;

    tmp                                       = serviceInstanceToSignalMapping[mapKey][4];
    serviceInstanceToSignalMapping[mapKey][4] = serviceInstanceToSignalMapping[mapKey][1];
    serviceInstanceToSignalMapping[mapKey][1] = tmp;

    S2SEventConfig eventConfig
        = getAndValidateEventConfig(99, 19, 1, serviceInstanceToSignalMapping, iSignals, iSignalGroups, iSignalIPdus);
    EXPECT_TRUE(eventConfig.isConfigurationValid);

    if (eventConfig.iSignalConfigs.size() == 7)
    {
        EXPECT_EQ(eventConfig.iSignalConfigs[0].iSignalName, "SIG1");
        EXPECT_EQ(eventConfig.iSignalConfigs[1].iSignalName, "SIG2");
        EXPECT_EQ(eventConfig.iSignalConfigs[2].iSignalName, "SIG3");
        EXPECT_EQ(eventConfig.iSignalConfigs[3].iSignalName, "SIG4");
        EXPECT_EQ(eventConfig.iSignalConfigs[4].iSignalName, "SIG5");
        EXPECT_EQ(eventConfig.iSignalConfigs[5].iSignalName, "SIG6");
        EXPECT_EQ(eventConfig.iSignalConfigs[6].iSignalName, "SIG7");
    }
    else
    {
        EXPECT_FALSE(true);
    }
}

// If there are no more signals then the current MSB signal can go until
// the end of the PDU
TEST_F(ValidateS2SConfigTest, MSBLargerThanPDU)
{
    serviceInstanceToSignalMapping.clear();
    iSignals.clear();
    iSignalIPdus.clear();

    // SIG1 Length 8 Start Pos 7 MSB
    // SIG2 Length 33 Start Pos 15 MSB

    serviceInstanceToSignalMapping[std::make_tuple(99, 19, 1)] = {"SIG1", "SIG2"};

    iSignals["SIG1"] = {DataTypePolicyEnum::networkRepresentationFromComSpec, 8, ISignalTypeEnum::primitive};
    iSignals["SIG2"] = {DataTypePolicyEnum::networkRepresentationFromComSpec, 33, ISignalTypeEnum::primitive};

    std::map<std::string, ISignalToIPduMapping> iSignalToIPduMappings;
    iSignalIPdus.push_back({"PDU1",
                            5,
                            0,
                            0,
                            {{"SIG1", {ByteOrderEnum::mostSignificantByteFirst, 7}},
                             {"SIG2", {ByteOrderEnum::mostSignificantByteFirst, 15}}},
                            e2eConfigs});

    // Invalid configuration
    S2SEventConfig eventConfig
        = getAndValidateEventConfig(99, 19, 1, serviceInstanceToSignalMapping, iSignals, iSignalGroups, iSignalIPdus);
    EXPECT_FALSE(eventConfig.isConfigurationValid);

    // Valid configuration
    iSignals["SIG2"].length = 32;
    eventConfig
        = getAndValidateEventConfig(99, 19, 1, serviceInstanceToSignalMapping, iSignals, iSignalGroups, iSignalIPdus);
    EXPECT_TRUE(eventConfig.isConfigurationValid);
}

// If the next signal is MSB, then the current MSB signal can go up to the start
// position of the next one
TEST_F(ValidateS2SConfigTest, MSBIntersectsMSB)
{
    serviceInstanceToSignalMapping.clear();
    iSignals.clear();
    iSignalIPdus.clear();

    // SIG1 Length 9 Start Pos 7 MSB
    // SIG2 Length 3 Start Pos 15 MSB

    serviceInstanceToSignalMapping[std::make_tuple(99, 19, 1)] = {"SIG1", "SIG2"};

    iSignals["SIG1"] = {DataTypePolicyEnum::networkRepresentationFromComSpec, 9, ISignalTypeEnum::primitive};
    iSignals["SIG2"] = {DataTypePolicyEnum::networkRepresentationFromComSpec, 3, ISignalTypeEnum::primitive};

    std::map<std::string, ISignalToIPduMapping> iSignalToIPduMappings;
    iSignalIPdus.push_back({"PDU1",
                            5,
                            0,
                            0,
                            {{"SIG1", {ByteOrderEnum::mostSignificantByteFirst, 7}},
                             {"SIG2", {ByteOrderEnum::mostSignificantByteFirst, 15}}},
                            e2eConfigs});

    // Invalid configuration
    S2SEventConfig eventConfig
        = getAndValidateEventConfig(99, 19, 1, serviceInstanceToSignalMapping, iSignals, iSignalGroups, iSignalIPdus);
    EXPECT_FALSE(eventConfig.isConfigurationValid);

    // Valid configuration
    iSignals["SIG1"].length = 8;
    eventConfig
        = getAndValidateEventConfig(99, 19, 1, serviceInstanceToSignalMapping, iSignals, iSignalGroups, iSignalIPdus);
    EXPECT_TRUE(eventConfig.isConfigurationValid);
}

// If the next signal is LSB and dosent extend on multiple bytes, then the
// current MSB signal can go up to the end position of the next one
TEST_F(ValidateS2SConfigTest, MSBOverlapsLSB1)
{
    serviceInstanceToSignalMapping.clear();
    iSignals.clear();
    iSignalIPdus.clear();

    // SIG1 Length 11 Start Pos 7 MSB
    // SIG2 Length 3 Start Pos 11 LSB

    serviceInstanceToSignalMapping[std::make_tuple(99, 19, 1)] = {"SIG1", "SIG2"};

    iSignals["SIG1"] = {DataTypePolicyEnum::networkRepresentationFromComSpec, 11, ISignalTypeEnum::primitive};
    iSignals["SIG2"] = {DataTypePolicyEnum::networkRepresentationFromComSpec, 3, ISignalTypeEnum::primitive};

    std::map<std::string, ISignalToIPduMapping> iSignalToIPduMappings;
    iSignalIPdus.push_back({"PDU1",
                            5,
                            0,
                            0,
                            {{"SIG1", {ByteOrderEnum::mostSignificantByteFirst, 7}},
                             {"SIG2", {ByteOrderEnum::mostSignificantByteLast, 11}}},
                            e2eConfigs});

    // Invalid configuration
    S2SEventConfig eventConfig
        = getAndValidateEventConfig(99, 19, 1, serviceInstanceToSignalMapping, iSignals, iSignalGroups, iSignalIPdus);
    EXPECT_FALSE(eventConfig.isConfigurationValid);

    // Valid configuration
    iSignals["SIG2"].length = 2;
    eventConfig
        = getAndValidateEventConfig(99, 19, 1, serviceInstanceToSignalMapping, iSignals, iSignalGroups, iSignalIPdus);
    EXPECT_TRUE(eventConfig.isConfigurationValid);
}

// If the next signal is LSB, and extends to multiple bytes, and if the
// start position byte of the current MSB signal is equal to the start position
// byte of the next signal, then the next signal will overlap
// with the current one and the configuration is invalid
TEST_F(ValidateS2SConfigTest, MSBOverlapsLSB2)
{
    serviceInstanceToSignalMapping.clear();
    iSignals.clear();
    iSignalIPdus.clear();

    // SIG1 Length 7 Start Pos 7 MSB
    // SIG2 Length 13 Start Pos 0 LSB

    serviceInstanceToSignalMapping[std::make_tuple(99, 19, 1)] = {"SIG1", "SIG2"};

    iSignals["SIG1"] = {DataTypePolicyEnum::networkRepresentationFromComSpec, 7, ISignalTypeEnum::primitive};
    iSignals["SIG2"] = {DataTypePolicyEnum::networkRepresentationFromComSpec, 13, ISignalTypeEnum::primitive};

    std::map<std::string, ISignalToIPduMapping> iSignalToIPduMappings;
    iSignalIPdus.push_back({"PDU1",
                            5,
                            0,
                            0,
                            {{"SIG1", {ByteOrderEnum::mostSignificantByteFirst, 7}},
                             {"SIG2", {ByteOrderEnum::mostSignificantByteLast, 0}}},
                            e2eConfigs});

    // Invalid configuration
    S2SEventConfig eventConfig
        = getAndValidateEventConfig(99, 19, 1, serviceInstanceToSignalMapping, iSignals, iSignalGroups, iSignalIPdus);
    EXPECT_FALSE(eventConfig.isConfigurationValid);

    // Valid configuration
    iSignals["SIG2"].length = 1;
    eventConfig
        = getAndValidateEventConfig(99, 19, 1, serviceInstanceToSignalMapping, iSignals, iSignalGroups, iSignalIPdus);
    EXPECT_TRUE(eventConfig.isConfigurationValid);
}

// If the next signal is LSB, and extends to multiple bytes, and if the
// start position byte of the current MSB signal is not equal to the start position
// byte of the next signal, then the current MSB signal can go up to start byte of
// the next signal
TEST_F(ValidateS2SConfigTest, MSBOverlapsLSB3)
{
    serviceInstanceToSignalMapping.clear();
    iSignals.clear();
    iSignalIPdus.clear();

    // SIG1 Length 9 Start Pos 7 MSB
    // SIG2 Length 13 Start Pos 14 LSB

    serviceInstanceToSignalMapping[std::make_tuple(99, 19, 1)] = {"SIG1", "SIG2"};

    iSignals["SIG1"] = {DataTypePolicyEnum::networkRepresentationFromComSpec, 9, ISignalTypeEnum::primitive};
    iSignals["SIG2"] = {DataTypePolicyEnum::networkRepresentationFromComSpec, 13, ISignalTypeEnum::primitive};

    std::map<std::string, ISignalToIPduMapping> iSignalToIPduMappings;
    iSignalIPdus.push_back({"PDU1",
                            5,
                            0,
                            0,
                            {{"SIG1", {ByteOrderEnum::mostSignificantByteFirst, 7}},
                             {"SIG2", {ByteOrderEnum::mostSignificantByteLast, 14}}},
                            e2eConfigs});

    // Invalid configuration
    S2SEventConfig eventConfig
        = getAndValidateEventConfig(99, 19, 1, serviceInstanceToSignalMapping, iSignals, iSignalGroups, iSignalIPdus);
    EXPECT_FALSE(eventConfig.isConfigurationValid);

    // Valid configuration
    iSignals["SIG1"].length = 8;
    eventConfig
        = getAndValidateEventConfig(99, 19, 1, serviceInstanceToSignalMapping, iSignals, iSignalGroups, iSignalIPdus);
    EXPECT_TRUE(eventConfig.isConfigurationValid);
}

// If the order of the current signal is opaque, the length should be
// multiple of 1 byte and should always start on bit 0
TEST_F(ValidateS2SConfigTest, OpaqueNotMultipleOfOneByte)
{
    serviceInstanceToSignalMapping.clear();
    iSignals.clear();
    iSignalIPdus.clear();

    // SIG1 Length 8 Start Pos 0 LSB
    // SIG2 Length 7 Start Pos 8 Opaque

    serviceInstanceToSignalMapping[std::make_tuple(99, 19, 1)] = {"SIG1", "SIG2"};

    iSignals["SIG1"] = {DataTypePolicyEnum::networkRepresentationFromComSpec, 8, ISignalTypeEnum::primitive};
    iSignals["SIG2"] = {DataTypePolicyEnum::networkRepresentationFromComSpec, 7, ISignalTypeEnum::primitive};

    std::map<std::string, ISignalToIPduMapping> iSignalToIPduMappings;
    iSignalIPdus.push_back(
        {"PDU1",
         5,
         0,
         0,
         {{"SIG1", {ByteOrderEnum::mostSignificantByteLast, 0}}, {"SIG2", {ByteOrderEnum::opaque, 8}}},
         e2eConfigs});

    // Invalid configuration
    S2SEventConfig eventConfig
        = getAndValidateEventConfig(99, 19, 1, serviceInstanceToSignalMapping, iSignals, iSignalGroups, iSignalIPdus);
    EXPECT_FALSE(eventConfig.isConfigurationValid);

    // Valid configuration
    iSignals["SIG2"].length = 8;
    eventConfig
        = getAndValidateEventConfig(99, 19, 1, serviceInstanceToSignalMapping, iSignals, iSignalGroups, iSignalIPdus);
    EXPECT_TRUE(eventConfig.isConfigurationValid);
}

// If the order of the current signal is opaque, the length should be
// multiple of 1 byte and should always start on bit 0
TEST_F(ValidateS2SConfigTest, OpaqueInvalidStartPosition)
{
    serviceInstanceToSignalMapping.clear();
    iSignals.clear();
    iSignalIPdus.clear();

    // SIG1 Length 8 Start Pos 0 LSB
    // SIG2 Length 8 Start Pos 9 Opaque

    serviceInstanceToSignalMapping[std::make_tuple(99, 19, 1)] = {"SIG1", "SIG2"};

    iSignals["SIG1"] = {DataTypePolicyEnum::networkRepresentationFromComSpec, 8, ISignalTypeEnum::primitive};
    iSignals["SIG2"] = {DataTypePolicyEnum::networkRepresentationFromComSpec, 8, ISignalTypeEnum::primitive};

    std::map<std::string, ISignalToIPduMapping> iSignalToIPduMappings;
    iSignalIPdus.push_back(
        {"PDU1",
         5,
         0,
         0,
         {{"SIG1", {ByteOrderEnum::mostSignificantByteLast, 0}}, {"SIG2", {ByteOrderEnum::opaque, 9}}},
         e2eConfigs});

    // Invalid configuration
    S2SEventConfig eventConfig
        = getAndValidateEventConfig(99, 19, 1, serviceInstanceToSignalMapping, iSignals, iSignalGroups, iSignalIPdus);
    EXPECT_FALSE(eventConfig.isConfigurationValid);

    // Valid configuration
    iSignalIPdus.front().iSignalToIPduMappings["SIG2"].startPosition = 8;
    eventConfig
        = getAndValidateEventConfig(99, 19, 1, serviceInstanceToSignalMapping, iSignals, iSignalGroups, iSignalIPdus);
    EXPECT_TRUE(eventConfig.isConfigurationValid);
}

// If the next signal is LSB, and if it has the same start byte
// as the current LSB signal, then the next signal should not overextend
// on multiple bytes, or if it does not overextend, it should not have an end
// bit larger or equal to the start bit of the current LSB signal
// Next LSB signal overextends on multiple bytes
TEST_F(ValidateS2SConfigTest, LSBOverlapsLSB1)
{
    serviceInstanceToSignalMapping.clear();
    iSignals.clear();
    iSignalIPdus.clear();

    // SIG1 Length 10 Start Pos 4 LSB
    // SIG2 Length 16 Start Pos 0 LSB

    serviceInstanceToSignalMapping[std::make_tuple(99, 19, 1)] = {"SIG1", "SIG2"};

    iSignals["SIG1"] = {DataTypePolicyEnum::networkRepresentationFromComSpec, 10, ISignalTypeEnum::primitive};
    iSignals["SIG2"] = {DataTypePolicyEnum::networkRepresentationFromComSpec, 16, ISignalTypeEnum::primitive};

    std::map<std::string, ISignalToIPduMapping> iSignalToIPduMappings;
    iSignalIPdus.push_back(
        {"PDU1",
         5,
         0,
         0,
         {{"SIG1", {ByteOrderEnum::mostSignificantByteLast, 4}}, {"SIG2", {ByteOrderEnum::mostSignificantByteLast, 0}}},
         e2eConfigs});

    // Invalid configuration
    S2SEventConfig eventConfig
        = getAndValidateEventConfig(99, 19, 1, serviceInstanceToSignalMapping, iSignals, iSignalGroups, iSignalIPdus);
    EXPECT_FALSE(eventConfig.isConfigurationValid);

    // Invalid configuration
    iSignals["SIG2"].length = 5;
    eventConfig
        = getAndValidateEventConfig(99, 19, 1, serviceInstanceToSignalMapping, iSignals, iSignalGroups, iSignalIPdus);
    EXPECT_FALSE(eventConfig.isConfigurationValid);

    // Valid configuration
    iSignals["SIG2"].length = 4;
    eventConfig
        = getAndValidateEventConfig(99, 19, 1, serviceInstanceToSignalMapping, iSignals, iSignalGroups, iSignalIPdus);
    EXPECT_TRUE(eventConfig.isConfigurationValid);
}

// If the next signal is LSB, and if it has the same start byte
// as the current LSB signal, then the next signal should not overextend
// on multiple bytes, or if it does not overextend, it should not have an end
// bit larger or equal to the start bit of the current LSB signal
// Next LSB signal end bit larger than start bit of the current LSB signal
TEST_F(ValidateS2SConfigTest, LSBOverlapsLSB2)
{
    serviceInstanceToSignalMapping.clear();
    iSignals.clear();
    iSignalIPdus.clear();

    // SIG1 Length 10 Start Pos 4 LSB
    // SIG2 Length 6 Start Pos 0 LSB

    serviceInstanceToSignalMapping[std::make_tuple(99, 19, 1)] = {"SIG1", "SIG2"};

    iSignals["SIG1"] = {DataTypePolicyEnum::networkRepresentationFromComSpec, 10, ISignalTypeEnum::primitive};
    iSignals["SIG2"] = {DataTypePolicyEnum::networkRepresentationFromComSpec, 6, ISignalTypeEnum::primitive};

    std::map<std::string, ISignalToIPduMapping> iSignalToIPduMappings;
    iSignalIPdus.push_back(
        {"PDU1",
         5,
         0,
         0,
         {{"SIG1", {ByteOrderEnum::mostSignificantByteLast, 4}}, {"SIG2", {ByteOrderEnum::mostSignificantByteLast, 0}}},
         e2eConfigs});

    // Invalid configuration
    S2SEventConfig eventConfig
        = getAndValidateEventConfig(99, 19, 1, serviceInstanceToSignalMapping, iSignals, iSignalGroups, iSignalIPdus);
    EXPECT_FALSE(eventConfig.isConfigurationValid);

    // Valid configuration
    iSignals["SIG2"].length = 4;
    eventConfig
        = getAndValidateEventConfig(99, 19, 1, serviceInstanceToSignalMapping, iSignals, iSignalGroups, iSignalIPdus);
    EXPECT_TRUE(eventConfig.isConfigurationValid);
}

// If the next right most signal is MSB, and if it starts on the same byte
// as the current LSB signal, and if the end position of the next signal
// is on the same byte, then the current LSB signal can go up to the end of PDU
TEST_F(ValidateS2SConfigTest, LSBLargerThanPdu1)
{
    serviceInstanceToSignalMapping.clear();
    iSignals.clear();
    iSignalIPdus.clear();

    // SIG1 Length 35 Start Pos 6 LSB
    // SIG2 Length 6 Start Pos 5 MSB

    serviceInstanceToSignalMapping[std::make_tuple(99, 19, 1)] = {"SIG1", "SIG2"};

    iSignals["SIG1"] = {DataTypePolicyEnum::networkRepresentationFromComSpec, 35, ISignalTypeEnum::primitive};
    iSignals["SIG2"] = {DataTypePolicyEnum::networkRepresentationFromComSpec, 6, ISignalTypeEnum::primitive};

    std::map<std::string, ISignalToIPduMapping> iSignalToIPduMappings;
    iSignalIPdus.push_back({"PDU1",
                            5,
                            0,
                            0,
                            {{"SIG1", {ByteOrderEnum::mostSignificantByteLast, 6}},
                             {"SIG2", {ByteOrderEnum::mostSignificantByteFirst, 5}}},
                            e2eConfigs});

    // Invalid configuration
    S2SEventConfig eventConfig
        = getAndValidateEventConfig(99, 19, 1, serviceInstanceToSignalMapping, iSignals, iSignalGroups, iSignalIPdus);
    EXPECT_FALSE(eventConfig.isConfigurationValid);

    // Valid configuration
    iSignals["SIG1"].length = 34;
    eventConfig
        = getAndValidateEventConfig(99, 19, 1, serviceInstanceToSignalMapping, iSignals, iSignalGroups, iSignalIPdus);
    EXPECT_TRUE(eventConfig.isConfigurationValid);
}

// If the next right most signal is MSB, and if it starts on the same byte
// as the current LSB signal, and if the next signal extends over 1 byte,
// then the current LSB signal can go up to the end of next right most signal
TEST_F(ValidateS2SConfigTest, LSBOverlapsMSB1)
{
    serviceInstanceToSignalMapping.clear();
    iSignals.clear();
    iSignalIPdus.clear();

    // SIG1 Length 9 Start Pos 4 LSB
    // SIG2 Length 6 Start Pos 1 MSB

    serviceInstanceToSignalMapping[std::make_tuple(99, 19, 1)] = {"SIG1", "SIG2"};

    iSignals["SIG1"] = {DataTypePolicyEnum::networkRepresentationFromComSpec, 9, ISignalTypeEnum::primitive};
    iSignals["SIG2"] = {DataTypePolicyEnum::networkRepresentationFromComSpec, 6, ISignalTypeEnum::primitive};

    std::map<std::string, ISignalToIPduMapping> iSignalToIPduMappings;
    iSignalIPdus.push_back({"PDU1",
                            5,
                            0,
                            0,
                            {{"SIG1", {ByteOrderEnum::mostSignificantByteLast, 4}},
                             {"SIG2", {ByteOrderEnum::mostSignificantByteFirst, 1}}},
                            e2eConfigs});

    // Invalid configuration
    S2SEventConfig eventConfig
        = getAndValidateEventConfig(99, 19, 1, serviceInstanceToSignalMapping, iSignals, iSignalGroups, iSignalIPdus);
    EXPECT_FALSE(eventConfig.isConfigurationValid);

    // Valid configuration
    iSignals["SIG1"].length = 8;
    eventConfig
        = getAndValidateEventConfig(99, 19, 1, serviceInstanceToSignalMapping, iSignals, iSignalGroups, iSignalIPdus);
    EXPECT_TRUE(eventConfig.isConfigurationValid);
}

// If the next right most signal is MSB, and if it starts on the same byte
// as the current LSB signal, and if the next signal extends over more than 1 bytes,
// then the current LSB signal can go up to the end of its starting position byte
TEST_F(ValidateS2SConfigTest, LSBOverlapsMSB2)
{
    serviceInstanceToSignalMapping.clear();
    iSignals.clear();
    iSignalIPdus.clear();

    // SIG1 Length 5 Start Pos 4 LSB
    // SIG2 Length 16 Start Pos 1 MSB

    serviceInstanceToSignalMapping[std::make_tuple(99, 19, 1)] = {"SIG1", "SIG2"};

    iSignals["SIG1"] = {DataTypePolicyEnum::networkRepresentationFromComSpec, 5, ISignalTypeEnum::primitive};
    iSignals["SIG2"] = {DataTypePolicyEnum::networkRepresentationFromComSpec, 16, ISignalTypeEnum::primitive};

    std::map<std::string, ISignalToIPduMapping> iSignalToIPduMappings;
    iSignalIPdus.push_back({"PDU1",
                            5,
                            0,
                            0,
                            {{"SIG1", {ByteOrderEnum::mostSignificantByteLast, 4}},
                             {"SIG2", {ByteOrderEnum::mostSignificantByteFirst, 1}}},
                            e2eConfigs});

    // Invalid configuration
    S2SEventConfig eventConfig
        = getAndValidateEventConfig(99, 19, 1, serviceInstanceToSignalMapping, iSignals, iSignalGroups, iSignalIPdus);
    EXPECT_FALSE(eventConfig.isConfigurationValid);

    // Valid configuration
    iSignals["SIG1"].length = 4;
    eventConfig
        = getAndValidateEventConfig(99, 19, 1, serviceInstanceToSignalMapping, iSignals, iSignalGroups, iSignalIPdus);
    EXPECT_TRUE(eventConfig.isConfigurationValid);
}

// If the next right most signal is MSB, and if it doesnt starts on the same byte
// as the current LSB signal, and if the end position of the next signal
// is on the same byte as its starting position,
// then the current LSB signal can go up to the end of next right most signal
TEST_F(ValidateS2SConfigTest, LSBOverlapsMSB3)
{
    serviceInstanceToSignalMapping.clear();
    iSignals.clear();
    iSignalIPdus.clear();

    // SIG1 Length 6 Start Pos 4 LSB
    // SIG2 Length 6 Start Pos 14 MSB

    serviceInstanceToSignalMapping[std::make_tuple(99, 19, 1)] = {"SIG1", "SIG2"};

    iSignals["SIG1"] = {DataTypePolicyEnum::networkRepresentationFromComSpec, 6, ISignalTypeEnum::primitive};
    iSignals["SIG2"] = {DataTypePolicyEnum::networkRepresentationFromComSpec, 6, ISignalTypeEnum::primitive};

    std::map<std::string, ISignalToIPduMapping> iSignalToIPduMappings;
    iSignalIPdus.push_back({"PDU1",
                            5,
                            0,
                            0,
                            {{"SIG1", {ByteOrderEnum::mostSignificantByteLast, 4}},
                             {"SIG2", {ByteOrderEnum::mostSignificantByteFirst, 14}}},
                            e2eConfigs});

    // Invalid configuration
    S2SEventConfig eventConfig
        = getAndValidateEventConfig(99, 19, 1, serviceInstanceToSignalMapping, iSignals, iSignalGroups, iSignalIPdus);
    EXPECT_FALSE(eventConfig.isConfigurationValid);

    // Valid configuration
    iSignals["SIG1"].length = 5;
    eventConfig
        = getAndValidateEventConfig(99, 19, 1, serviceInstanceToSignalMapping, iSignals, iSignalGroups, iSignalIPdus);
    EXPECT_TRUE(eventConfig.isConfigurationValid);
}

// If the next right most signal is MSB, and if it doesnt starts on the same byte
// as the current LSB signal, and if the next signal extends over more bytes,
// then the current LSB signal can go up to the next signal start byte
TEST_F(ValidateS2SConfigTest, LSBOverlapsMSB4)
{
    serviceInstanceToSignalMapping.clear();
    iSignals.clear();
    iSignalIPdus.clear();

    // SIG1 Length 5 Start Pos 4 LSB
    // SIG2 Length 9 Start Pos 14 MSB

    serviceInstanceToSignalMapping[std::make_tuple(99, 19, 1)] = {"SIG1", "SIG2"};

    iSignals["SIG1"] = {DataTypePolicyEnum::networkRepresentationFromComSpec, 5, ISignalTypeEnum::primitive};
    iSignals["SIG2"] = {DataTypePolicyEnum::networkRepresentationFromComSpec, 9, ISignalTypeEnum::primitive};

    std::map<std::string, ISignalToIPduMapping> iSignalToIPduMappings;
    iSignalIPdus.push_back({"PDU1",
                            5,
                            0,
                            0,
                            {{"SIG1", {ByteOrderEnum::mostSignificantByteLast, 4}},
                             {"SIG2", {ByteOrderEnum::mostSignificantByteFirst, 14}}},
                            e2eConfigs});

    // Invalid configuration
    S2SEventConfig eventConfig
        = getAndValidateEventConfig(99, 19, 1, serviceInstanceToSignalMapping, iSignals, iSignalGroups, iSignalIPdus);
    EXPECT_FALSE(eventConfig.isConfigurationValid);

    // Valid configuration
    iSignals["SIG1"].length = 4;
    eventConfig
        = getAndValidateEventConfig(99, 19, 1, serviceInstanceToSignalMapping, iSignals, iSignalGroups, iSignalIPdus);
    EXPECT_TRUE(eventConfig.isConfigurationValid);
}

// If the next right most signal is LSB, and if it starts on the same byte as the
// current signal, then the current signal can go to the end of the PDU
TEST_F(ValidateS2SConfigTest, LSBLargerThanPdu2)
{
    serviceInstanceToSignalMapping.clear();
    iSignals.clear();
    iSignalIPdus.clear();

    // SIG1 Length 35 Start Pos 6 LSB
    // SIG2 Length 6 Start Pos 0 LSB

    serviceInstanceToSignalMapping[std::make_tuple(99, 19, 1)] = {"SIG1", "SIG2"};

    iSignals["SIG1"] = {DataTypePolicyEnum::networkRepresentationFromComSpec, 35, ISignalTypeEnum::primitive};
    iSignals["SIG2"] = {DataTypePolicyEnum::networkRepresentationFromComSpec, 6, ISignalTypeEnum::primitive};

    std::map<std::string, ISignalToIPduMapping> iSignalToIPduMappings;
    iSignalIPdus.push_back(
        {"PDU1",
         5,
         0,
         0,
         {{"SIG1", {ByteOrderEnum::mostSignificantByteLast, 6}}, {"SIG2", {ByteOrderEnum::mostSignificantByteLast, 0}}},
         e2eConfigs});

    // Invalid configuration
    S2SEventConfig eventConfig
        = getAndValidateEventConfig(99, 19, 1, serviceInstanceToSignalMapping, iSignals, iSignalGroups, iSignalIPdus);
    EXPECT_FALSE(eventConfig.isConfigurationValid);

    // Valid configuration
    iSignals["SIG1"].length = 34;
    eventConfig
        = getAndValidateEventConfig(99, 19, 1, serviceInstanceToSignalMapping, iSignals, iSignalGroups, iSignalIPdus);
    EXPECT_TRUE(eventConfig.isConfigurationValid);
}

// If the next right most signal is LSB, and if it doesnt start on the same byte as
// the current signal, then the current signal ca go up to start position of the next
// right most signal
TEST_F(ValidateS2SConfigTest, LSBOverlapsLSB5)
{
    serviceInstanceToSignalMapping.clear();
    iSignals.clear();
    iSignalIPdus.clear();

    // SIG1 Length 6 Start Pos 4 LSB
    // SIG2 Length 5 Start Pos 9 LSB

    serviceInstanceToSignalMapping[std::make_tuple(99, 19, 1)] = {"SIG1", "SIG2"};

    iSignals["SIG1"] = {DataTypePolicyEnum::networkRepresentationFromComSpec, 6, ISignalTypeEnum::primitive};
    iSignals["SIG2"] = {DataTypePolicyEnum::networkRepresentationFromComSpec, 5, ISignalTypeEnum::primitive};

    std::map<std::string, ISignalToIPduMapping> iSignalToIPduMappings;
    iSignalIPdus.push_back(
        {"PDU1",
         5,
         0,
         0,
         {{"SIG1", {ByteOrderEnum::mostSignificantByteLast, 4}}, {"SIG2", {ByteOrderEnum::mostSignificantByteLast, 9}}},
         e2eConfigs});

    // Invalid configuration
    S2SEventConfig eventConfig
        = getAndValidateEventConfig(99, 19, 1, serviceInstanceToSignalMapping, iSignals, iSignalGroups, iSignalIPdus);
    EXPECT_FALSE(eventConfig.isConfigurationValid);

    // Valid configuration
    iSignals["SIG1"].length = 5;
    eventConfig
        = getAndValidateEventConfig(99, 19, 1, serviceInstanceToSignalMapping, iSignals, iSignalGroups, iSignalIPdus);
    EXPECT_TRUE(eventConfig.isConfigurationValid);
}

// If there are no more signals then the current LSB signal can go until
// the end of the PDU
TEST_F(ValidateS2SConfigTest, LSBLargerThanPdu3)
{
    serviceInstanceToSignalMapping.clear();
    iSignals.clear();
    iSignalIPdus.clear();

    // SIG1 Length 8 Start Pos 7 MSB
    // SIG2 Length 33 Start Pos 8 LSB

    serviceInstanceToSignalMapping[std::make_tuple(99, 19, 1)] = {"SIG1", "SIG2"};

    iSignals["SIG1"] = {DataTypePolicyEnum::networkRepresentationFromComSpec, 8, ISignalTypeEnum::primitive};
    iSignals["SIG2"] = {DataTypePolicyEnum::networkRepresentationFromComSpec, 33, ISignalTypeEnum::primitive};

    std::map<std::string, ISignalToIPduMapping> iSignalToIPduMappings;
    iSignalIPdus.push_back({"PDU1",
                            5,
                            0,
                            0,
                            {{"SIG1", {ByteOrderEnum::mostSignificantByteFirst, 7}},
                             {"SIG2", {ByteOrderEnum::mostSignificantByteLast, 8}}},
                            e2eConfigs});

    // Invalid configuration
    S2SEventConfig eventConfig
        = getAndValidateEventConfig(99, 19, 1, serviceInstanceToSignalMapping, iSignals, iSignalGroups, iSignalIPdus);
    EXPECT_FALSE(eventConfig.isConfigurationValid);

    // Valid configuration
    iSignals["SIG2"].length = 32;
    eventConfig
        = getAndValidateEventConfig(99, 19, 1, serviceInstanceToSignalMapping, iSignals, iSignalGroups, iSignalIPdus);
    EXPECT_TRUE(eventConfig.isConfigurationValid);
}

// getRightMostSignal returns the right most signal from the next byte
// The right most signal is equal with the next signal
TEST_F(ValidateS2SConfigTest, GetRightMostSignal1)
{
    serviceInstanceToSignalMapping.clear();
    iSignals.clear();
    iSignalIPdus.clear();

    // SIG1 Length 5 Start Pos 4 LSB
    // SIG2 Length 6 Start Pos 13 MSB
    // SIG3 Length 8 Start Pos 18 MSB

    serviceInstanceToSignalMapping[std::make_tuple(99, 19, 1)] = {"SIG1", "SIG2", "SIG3"};

    iSignals["SIG1"] = {DataTypePolicyEnum::networkRepresentationFromComSpec, 5, ISignalTypeEnum::primitive};
    iSignals["SIG2"] = {DataTypePolicyEnum::networkRepresentationFromComSpec, 6, ISignalTypeEnum::primitive};
    iSignals["SIG3"] = {DataTypePolicyEnum::networkRepresentationFromComSpec, 8, ISignalTypeEnum::primitive};

    std::map<std::string, ISignalToIPduMapping> iSignalToIPduMappings;
    iSignalIPdus.push_back({"PDU1",
                            5,
                            0,
                            0,
                            {{"SIG1", {ByteOrderEnum::mostSignificantByteLast, 4}},
                             {"SIG2", {ByteOrderEnum::mostSignificantByteFirst, 13}},
                             {"SIG3", {ByteOrderEnum::mostSignificantByteFirst, 18}}},
                            e2eConfigs});

    // Invalid configuration
    S2SEventConfig eventConfig
        = getAndValidateEventConfig(99, 19, 1, serviceInstanceToSignalMapping, iSignals, iSignalGroups, iSignalIPdus);
    EXPECT_FALSE(eventConfig.isConfigurationValid);

    // Valid configuration
    iSignals["SIG1"].length = 4;
    eventConfig
        = getAndValidateEventConfig(99, 19, 1, serviceInstanceToSignalMapping, iSignals, iSignalGroups, iSignalIPdus);
    EXPECT_TRUE(eventConfig.isConfigurationValid);
}

// getRightMostSignal returns the right most MSB signal from the same start byte
TEST_F(ValidateS2SConfigTest, GetRightMostSignal2)
{
    serviceInstanceToSignalMapping.clear();
    iSignals.clear();
    iSignalIPdus.clear();

    // SIG1 Length 11 Start Pos 4 LSB
    // SIG2 Length 6 Start Pos 3 MSB
    // SIG3 Length 8 Start Pos 19 MSB

    serviceInstanceToSignalMapping[std::make_tuple(99, 19, 1)] = {"SIG1", "SIG2", "SIG3"};

    iSignals["SIG1"] = {DataTypePolicyEnum::networkRepresentationFromComSpec, 11, ISignalTypeEnum::primitive};
    iSignals["SIG2"] = {DataTypePolicyEnum::networkRepresentationFromComSpec, 6, ISignalTypeEnum::primitive};
    iSignals["SIG3"] = {DataTypePolicyEnum::networkRepresentationFromComSpec, 8, ISignalTypeEnum::primitive};

    std::map<std::string, ISignalToIPduMapping> iSignalToIPduMappings;
    iSignalIPdus.push_back({"PDU1",
                            5,
                            0,
                            0,
                            {{"SIG1", {ByteOrderEnum::mostSignificantByteLast, 4}},
                             {"SIG2", {ByteOrderEnum::mostSignificantByteFirst, 3}},
                             {"SIG3", {ByteOrderEnum::mostSignificantByteFirst, 18}}},
                            e2eConfigs});

    // Invalid configuration
    S2SEventConfig eventConfig
        = getAndValidateEventConfig(99, 19, 1, serviceInstanceToSignalMapping, iSignals, iSignalGroups, iSignalIPdus);
    EXPECT_FALSE(eventConfig.isConfigurationValid);

    // Valid configuration
    iSignals["SIG1"].length = 10;
    eventConfig
        = getAndValidateEventConfig(99, 19, 1, serviceInstanceToSignalMapping, iSignals, iSignalGroups, iSignalIPdus);
    EXPECT_TRUE(eventConfig.isConfigurationValid);
}

// getRightMostSignal returns the right most signal from the next byte
// The right most signal is not equal with the next signal
TEST_F(ValidateS2SConfigTest, GetRightMostSignal3)
{
    serviceInstanceToSignalMapping.clear();
    iSignals.clear();
    iSignalIPdus.clear();

    // SIG1 Length 7 Start Pos 4 LSB
    // SIG2 Length 4 Start Pos 0 LSB
    // SIG3 Length 8 Start Pos 10 LSB

    serviceInstanceToSignalMapping[std::make_tuple(99, 19, 1)] = {"SIG1", "SIG2", "SIG3"};

    iSignals["SIG1"] = {DataTypePolicyEnum::networkRepresentationFromComSpec, 7, ISignalTypeEnum::primitive};
    iSignals["SIG2"] = {DataTypePolicyEnum::networkRepresentationFromComSpec, 4, ISignalTypeEnum::primitive};
    iSignals["SIG3"] = {DataTypePolicyEnum::networkRepresentationFromComSpec, 8, ISignalTypeEnum::primitive};

    std::map<std::string, ISignalToIPduMapping> iSignalToIPduMappings;
    iSignalIPdus.push_back({"PDU1",
                            5,
                            0,
                            0,
                            {{"SIG1", {ByteOrderEnum::mostSignificantByteLast, 4}},
                             {"SIG2", {ByteOrderEnum::mostSignificantByteLast, 0}},
                             {"SIG3", {ByteOrderEnum::mostSignificantByteLast, 10}}},
                            e2eConfigs});

    // Invalid configuration
    S2SEventConfig eventConfig
        = getAndValidateEventConfig(99, 19, 1, serviceInstanceToSignalMapping, iSignals, iSignalGroups, iSignalIPdus);
    EXPECT_FALSE(eventConfig.isConfigurationValid);

    // Valid configuration
    iSignals["SIG1"].length = 6;
    eventConfig
        = getAndValidateEventConfig(99, 19, 1, serviceInstanceToSignalMapping, iSignals, iSignalGroups, iSignalIPdus);
    EXPECT_TRUE(eventConfig.isConfigurationValid);
}

// If the type of the current signal is array, the byteOrder should be opaque
TEST_F(ValidateS2SConfigTest, ArrayInvalidByteOrder)
{
    serviceInstanceToSignalMapping.clear();
    iSignals.clear();
    iSignalIPdus.clear();

    // SIG1 Length 8 Start Pos 0 Opaque
    // SIG2 Length 8 Start Pos 8 MSB

    serviceInstanceToSignalMapping[std::make_tuple(99, 19, 1)] = {"SIG1", "SIG2"};

    iSignals["SIG1"] = {DataTypePolicyEnum::networkRepresentationFromComSpec, 8, ISignalTypeEnum::array};
    iSignals["SIG2"] = {DataTypePolicyEnum::networkRepresentationFromComSpec, 8, ISignalTypeEnum::array};

    std::map<std::string, ISignalToIPduMapping> iSignalToIPduMappings;
    iSignalIPdus.push_back(
        {"PDU1",
         5,
         0,
         0,
         {{"SIG1", {ByteOrderEnum::opaque, 0}}, {"SIG2", {ByteOrderEnum::mostSignificantByteFirst, 8}}},
         e2eConfigs});

    // Invalid configuration
    S2SEventConfig eventConfig
        = getAndValidateEventConfig(99, 19, 1, serviceInstanceToSignalMapping, iSignals, iSignalGroups, iSignalIPdus);
    EXPECT_FALSE(eventConfig.isConfigurationValid);

    // Valid configuration
    iSignalIPdus.front().iSignalToIPduMappings["SIG2"].packingByteOrder = opaque;
    eventConfig
        = getAndValidateEventConfig(99, 19, 1, serviceInstanceToSignalMapping, iSignals, iSignalGroups, iSignalIPdus);
    EXPECT_TRUE(eventConfig.isConfigurationValid);
}

/// @addtogroup UT_S2SValidation_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: SignalGroup validate**
///
/// **Test Steps**
///
///            1. Call getAndValidateEventConfig.
///
/// **Expected Result:**
///
///            1. isConfigurationValid of S2SEventConfig is true.
///
/// @endverbatim
TEST_F(ValidateS2SConfigTest, SignalGroupValidate)
{
    serviceInstanceToSignalMapping.clear();
    iSignals.clear();
    iSignalIPdus.clear();

    // E2E1 Length 96 Start Pos   8 MSB (E2E Header)
    // SIG1 Length  8 Start Pos 104 MSB
    // SIG2 Length  8 Start Pos 112 MSB
    // E2E2 Length 96 Start Pos 120 MSB (E2E Header)
    // SIG3 Length  8 Start Pos 216 MSB
    // SIG4 Length  8 Start Pos 224 MSB

    serviceInstanceToSignalMapping[std::make_tuple(99, 19, 1)] = {"SIG1", "SIG2", "SIG3", "SIG4"};

    iSignals["E2E1"] = {DataTypePolicyEnum::networkRepresentationFromComSpec, 96, ISignalTypeEnum::primitive};
    iSignals["SIG1"] = {DataTypePolicyEnum::networkRepresentationFromComSpec, 8, ISignalTypeEnum::primitive};
    iSignals["SIG2"] = {DataTypePolicyEnum::networkRepresentationFromComSpec, 8, ISignalTypeEnum::primitive};
    iSignals["E2E2"] = {DataTypePolicyEnum::networkRepresentationFromComSpec, 96, ISignalTypeEnum::primitive};
    iSignals["SIG3"] = {DataTypePolicyEnum::networkRepresentationFromComSpec, 8, ISignalTypeEnum::primitive};
    iSignals["SIG4"] = {DataTypePolicyEnum::networkRepresentationFromComSpec, 8, ISignalTypeEnum::primitive};

    iSignalGroups["GRP1"] = ::com::s2s::ISignalGroup{{"E2E1", "SIG1", "SIG2"}};
    iSignalGroups["GRP2"] = ::com::s2s::ISignalGroup{{"E2E2", "SIG3", "SIG4"}};

    std::map<std::string, ISignalToIPduMapping> iSignalToIPduMappings;
    ::com::s2s::S2SE2EConfig e2eConfig;
    e2eConfig.signalGroupName = "GRP1";
    e2eConfig.startPosition   = 1;
    e2eConfig.length          = 14;
    e2eConfig.e2eDescription  = desc;
    e2eConfig.e2eProps.dataIds.push_back(1234);
    e2eConfig.e2eProps.minDataLength = 96;
    e2eConfig.e2eProps.maxDataLength = 32768;
    e2eConfigs.push_back(e2eConfig);

    ::com::s2s::S2SE2EConfig e2eConfig2;
    e2eConfig2.signalGroupName = "GRP2";
    e2eConfig2.startPosition   = 15;
    e2eConfig2.length          = 14;
    e2eConfig2.e2eDescription  = desc;
    e2eConfig2.e2eProps.dataIds.push_back(5678);
    e2eConfig2.e2eProps.minDataLength = 96;
    e2eConfig2.e2eProps.maxDataLength = 32768;
    e2eConfigs.push_back(e2eConfig2);

    iSignalIPdus.push_back({"PDU1",
                            29,
                            0,
                            2,
                            {{"E2E1", {ByteOrderEnum::mostSignificantByteLast, 8}},
                             {"SIG1", {ByteOrderEnum::mostSignificantByteLast, 104}},
                             {"SIG2", {ByteOrderEnum::mostSignificantByteLast, 112}},
                             {"E2E2", {ByteOrderEnum::mostSignificantByteLast, 120}},
                             {"SIG3", {ByteOrderEnum::mostSignificantByteLast, 216}},
                             {"SIG4", {ByteOrderEnum::mostSignificantByteLast, 224}}},
                            e2eConfigs});

    // Valid configuration
    S2SEventConfig eventConfig
        = getAndValidateEventConfig(99, 19, 1, serviceInstanceToSignalMapping, iSignals, iSignalGroups, iSignalIPdus);
    EXPECT_TRUE(eventConfig.isConfigurationValid);
}

/// @addtogroup UT_S2SValidation_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: SignalGroup upper area overlap**
///
/// **Test Steps**
///
///            1. Call getAndValidateEventConfig. And the SignalGroup upper area overlap another SignalGroup.
///
/// **Expected Result:**
///
///            1. isConfigurationValid of S2SEventConfig is false.
///
/// @endverbatim
TEST_F(ValidateS2SConfigTest, SignalGroupValidateErrorUpperSideOverlapSignalGroup)
{
    serviceInstanceToSignalMapping.clear();
    iSignals.clear();
    iSignalIPdus.clear();

    // E2E1 Length 96 Start Pos   8 MSB (E2E Header)
    // SIG1 Length  8 Start Pos 104 MSB
    // SIG2 Length  8 Start Pos 112 MSB
    // E2E2 Length 96 Start Pos  16 MSB (E2E Header)
    // SIG3 Length  8 Start Pos 112 MSB
    // SIG4 Length  8 Start Pos 120 MSB

    serviceInstanceToSignalMapping[std::make_tuple(99, 19, 1)] = {"SIG1", "SIG2", "SIG3", "SIG4"};

    iSignals["E2E1"] = {DataTypePolicyEnum::networkRepresentationFromComSpec, 96, ISignalTypeEnum::primitive};
    iSignals["SIG1"] = {DataTypePolicyEnum::networkRepresentationFromComSpec, 8, ISignalTypeEnum::primitive};
    iSignals["SIG2"] = {DataTypePolicyEnum::networkRepresentationFromComSpec, 8, ISignalTypeEnum::primitive};
    iSignals["E2E2"] = {DataTypePolicyEnum::networkRepresentationFromComSpec, 96, ISignalTypeEnum::primitive};
    iSignals["SIG3"] = {DataTypePolicyEnum::networkRepresentationFromComSpec, 8, ISignalTypeEnum::primitive};
    iSignals["SIG4"] = {DataTypePolicyEnum::networkRepresentationFromComSpec, 8, ISignalTypeEnum::primitive};

    iSignalGroups["GRP1"] = ::com::s2s::ISignalGroup{{"E2E1", "SIG1", "SIG2"}};
    iSignalGroups["GRP2"] = ::com::s2s::ISignalGroup{{"E2E2", "SIG3", "SIG4"}};

    std::map<std::string, ISignalToIPduMapping> iSignalToIPduMappings;
    ::com::s2s::S2SE2EConfig e2eConfig;
    e2eConfig.signalGroupName = "GRP1";
    e2eConfig.startPosition   = 1;
    e2eConfig.length          = 14;
    e2eConfig.e2eDescription  = desc;
    e2eConfig.e2eProps.dataIds.push_back(1234);
    e2eConfig.e2eProps.minDataLength = 96;
    e2eConfig.e2eProps.maxDataLength = 32768;
    e2eConfigs.push_back(e2eConfig);

    ::com::s2s::S2SE2EConfig e2eConfig2;
    e2eConfig2.signalGroupName = "GRP2";
    e2eConfig2.startPosition   = 2;
    e2eConfig2.length          = 14;
    e2eConfig2.e2eDescription  = desc;
    e2eConfig2.e2eProps.dataIds.push_back(5678);
    e2eConfig2.e2eProps.minDataLength = 96;
    e2eConfig2.e2eProps.maxDataLength = 32768;
    e2eConfigs.push_back(e2eConfig2);

    iSignalIPdus.push_back({"PDU1",
                            29,
                            0,
                            2,
                            {{"E2E1", {ByteOrderEnum::mostSignificantByteLast, 8}},
                             {"SIG1", {ByteOrderEnum::mostSignificantByteLast, 104}},
                             {"SIG2", {ByteOrderEnum::mostSignificantByteLast, 112}},
                             {"E2E2", {ByteOrderEnum::mostSignificantByteLast, 16}},
                             {"SIG3", {ByteOrderEnum::mostSignificantByteLast, 112}},
                             {"SIG4", {ByteOrderEnum::mostSignificantByteLast, 120}}},
                            e2eConfigs});

    // Invalid configuration
    S2SEventConfig eventConfig
        = getAndValidateEventConfig(99, 19, 1, serviceInstanceToSignalMapping, iSignals, iSignalGroups, iSignalIPdus);
    EXPECT_FALSE(eventConfig.isConfigurationValid);
}

/// @addtogroup UT_S2SValidation_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: SignalGroup lower area overlap**
///
/// **Test Steps**
///
///            1. Call getAndValidateEventConfig. And the SignalGroup lower area overlap another SignalGroup.
///
/// **Expected Result:**
///
///            1. isConfigurationValid of S2SEventConfig is false.
///
/// @endverbatim
TEST_F(ValidateS2SConfigTest, SignalGroupValidateErrorLowerSideOverlapSignalGroup)
{
    serviceInstanceToSignalMapping.clear();
    iSignals.clear();
    iSignalIPdus.clear();

    // E2E1 Length 96 Start Pos   8 MSB (E2E Header)
    // SIG1 Length  8 Start Pos 104 MSB
    // SIG2 Length  8 Start Pos 112 MSB
    // E2E2 Length 96 Start Pos   0 MSB (E2E Header)
    // SIG3 Length  8 Start Pos  96 MSB
    // SIG4 Length  8 Start Pos 104 MSB

    serviceInstanceToSignalMapping[std::make_tuple(99, 19, 1)] = {"SIG1", "SIG2", "SIG3", "SIG4"};

    iSignals["E2E1"] = {DataTypePolicyEnum::networkRepresentationFromComSpec, 96, ISignalTypeEnum::primitive};
    iSignals["SIG1"] = {DataTypePolicyEnum::networkRepresentationFromComSpec, 8, ISignalTypeEnum::primitive};
    iSignals["SIG2"] = {DataTypePolicyEnum::networkRepresentationFromComSpec, 8, ISignalTypeEnum::primitive};
    iSignals["E2E2"] = {DataTypePolicyEnum::networkRepresentationFromComSpec, 96, ISignalTypeEnum::primitive};
    iSignals["SIG3"] = {DataTypePolicyEnum::networkRepresentationFromComSpec, 4, ISignalTypeEnum::primitive};
    iSignals["SIG4"] = {DataTypePolicyEnum::networkRepresentationFromComSpec, 4, ISignalTypeEnum::primitive};

    iSignalGroups["GRP1"] = ::com::s2s::ISignalGroup{{"E2E1", "SIG1", "SIG2"}};
    iSignalGroups["GRP2"] = ::com::s2s::ISignalGroup{{"E2E2", "SIG3", "SIG4"}};

    std::map<std::string, ISignalToIPduMapping> iSignalToIPduMappings;
    ::com::s2s::S2SE2EConfig e2eConfig;
    e2eConfig.signalGroupName = "GRP1";
    e2eConfig.startPosition   = 1;
    e2eConfig.length          = 14;
    e2eConfig.e2eDescription  = desc;
    e2eConfig.e2eProps.dataIds.push_back(1234);
    e2eConfig.e2eProps.minDataLength = 96;
    e2eConfig.e2eProps.maxDataLength = 32768;
    e2eConfigs.push_back(e2eConfig);

    ::com::s2s::S2SE2EConfig e2eConfig2;
    e2eConfig2.signalGroupName = "GRP2";
    e2eConfig2.startPosition   = 0;
    e2eConfig2.length          = 14;
    e2eConfig2.e2eDescription  = desc;
    e2eConfig2.e2eProps.dataIds.push_back(5678);
    e2eConfig2.e2eProps.minDataLength = 96;
    e2eConfig2.e2eProps.maxDataLength = 32768;
    e2eConfigs.push_back(e2eConfig2);

    iSignalIPdus.push_back({"PDU1",
                            29,
                            0,
                            2,
                            {{"E2E1", {ByteOrderEnum::mostSignificantByteLast, 8}},
                             {"SIG1", {ByteOrderEnum::mostSignificantByteLast, 104}},
                             {"SIG2", {ByteOrderEnum::mostSignificantByteLast, 112}},
                             {"E2E2", {ByteOrderEnum::mostSignificantByteLast, 0}},
                             {"SIG3", {ByteOrderEnum::mostSignificantByteLast, 96}},
                             {"SIG4", {ByteOrderEnum::mostSignificantByteLast, 104}}},
                            e2eConfigs});

    // Invalid configuration
    S2SEventConfig eventConfig
        = getAndValidateEventConfig(99, 19, 1, serviceInstanceToSignalMapping, iSignals, iSignalGroups, iSignalIPdus);
    EXPECT_FALSE(eventConfig.isConfigurationValid);
}

/// @addtogroup UT_S2SValidation_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: SignalGroup all area overlap**
///
/// **Test Steps**
///
///            1. Call getAndValidateEventConfig. And the SignalGroup all area overlap another SignalGroup.
///
/// **Expected Result:**
///
///            1. isConfigurationValid of S2SEventConfig is false.
///
/// @endverbatim
TEST_F(ValidateS2SConfigTest, SignalGroupValidateErrorAllOverlapSignalGroup)
{
    serviceInstanceToSignalMapping.clear();
    iSignals.clear();
    iSignalIPdus.clear();

    // E2E1 Length 96 Start Pos   8 MSB (E2E Header)
    // SIG1 Length  8 Start Pos 104 MSB
    // SIG2 Length  8 Start Pos 112 MSB
    // E2E2 Length 96 Start Pos   0 MSB (E2E Header)
    // SIG3 Length 16 Start Pos  96 MSB
    // SIG4 Length 16 Start Pos 112 MSB

    serviceInstanceToSignalMapping[std::make_tuple(99, 19, 1)] = {"SIG1", "SIG2", "SIG3", "SIG4"};

    iSignals["E2E1"] = {DataTypePolicyEnum::networkRepresentationFromComSpec, 96, ISignalTypeEnum::primitive};
    iSignals["SIG1"] = {DataTypePolicyEnum::networkRepresentationFromComSpec, 8, ISignalTypeEnum::primitive};
    iSignals["SIG2"] = {DataTypePolicyEnum::networkRepresentationFromComSpec, 8, ISignalTypeEnum::primitive};
    iSignals["E2E2"] = {DataTypePolicyEnum::networkRepresentationFromComSpec, 96, ISignalTypeEnum::primitive};
    iSignals["SIG3"] = {DataTypePolicyEnum::networkRepresentationFromComSpec, 16, ISignalTypeEnum::primitive};
    iSignals["SIG4"] = {DataTypePolicyEnum::networkRepresentationFromComSpec, 16, ISignalTypeEnum::primitive};

    iSignalGroups["GRP1"] = ::com::s2s::ISignalGroup{{"E2E1", "SIG1", "SIG2"}};
    iSignalGroups["GRP2"] = ::com::s2s::ISignalGroup{{"E2E2", "SIG3", "SIG4"}};

    std::map<std::string, ISignalToIPduMapping> iSignalToIPduMappings;
    ::com::s2s::S2SE2EConfig e2eConfig;
    e2eConfig.signalGroupName = "GRP1";
    e2eConfig.startPosition   = 1;
    e2eConfig.length          = 14;
    e2eConfig.e2eDescription  = desc;
    e2eConfig.e2eProps.dataIds.push_back(1234);
    e2eConfig.e2eProps.minDataLength = 96;
    e2eConfig.e2eProps.maxDataLength = 32768;
    e2eConfigs.push_back(e2eConfig);

    ::com::s2s::S2SE2EConfig e2eConfig2;
    e2eConfig2.signalGroupName = "GRP2";
    e2eConfig2.startPosition   = 0;
    e2eConfig2.length          = 16;
    e2eConfig2.e2eDescription  = desc;
    e2eConfig2.e2eProps.dataIds.push_back(5678);
    e2eConfig2.e2eProps.minDataLength = 96;
    e2eConfig2.e2eProps.maxDataLength = 32768;
    e2eConfigs.push_back(e2eConfig2);

    iSignalIPdus.push_back({"PDU1",
                            28,
                            0,
                            2,
                            {{"E2E1", {ByteOrderEnum::mostSignificantByteLast, 8}},
                             {"SIG1", {ByteOrderEnum::mostSignificantByteLast, 104}},
                             {"SIG2", {ByteOrderEnum::mostSignificantByteLast, 112}},
                             {"E2E2", {ByteOrderEnum::mostSignificantByteLast, 0}},
                             {"SIG3", {ByteOrderEnum::mostSignificantByteLast, 96}},
                             {"SIG4", {ByteOrderEnum::mostSignificantByteLast, 112}}},
                            e2eConfigs});

    // Invalid configuration
    S2SEventConfig eventConfig
        = getAndValidateEventConfig(99, 19, 1, serviceInstanceToSignalMapping, iSignals, iSignalGroups, iSignalIPdus);
    EXPECT_FALSE(eventConfig.isConfigurationValid);
}

/// @addtogroup UT_S2SValidation_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Signal upper area overlap**
///
/// **Test Steps**
///
///            1. Call getAndValidateEventConfig. And Signal upper area overlap SignalGroup.
///
/// **Expected Result:**
///
///            1. isConfigurationValid of S2SEventConfig is false.
///
/// @endverbatim
TEST_F(ValidateS2SConfigTest, SignalGroupValidateErrorUpperSideOverlapSignal)
{
    serviceInstanceToSignalMapping.clear();
    iSignals.clear();
    iSignalIPdus.clear();

    // E2E1 Length 96 Start Pos   8 MSB (E2E Header)
    // SIG1 Length  8 Start Pos 104 MSB
    // SIG2 Length  8 Start Pos 112 MSB
    // SIG3 Length 16 Start Pos 112 MSB

    serviceInstanceToSignalMapping[std::make_tuple(99, 19, 1)] = {"SIG1", "SIG2", "SIG3"};

    iSignals["E2E1"] = {DataTypePolicyEnum::networkRepresentationFromComSpec, 96, ISignalTypeEnum::primitive};
    iSignals["SIG1"] = {DataTypePolicyEnum::networkRepresentationFromComSpec, 8, ISignalTypeEnum::primitive};
    iSignals["SIG2"] = {DataTypePolicyEnum::networkRepresentationFromComSpec, 8, ISignalTypeEnum::primitive};
    iSignals["SIG3"] = {DataTypePolicyEnum::networkRepresentationFromComSpec, 16, ISignalTypeEnum::primitive};

    iSignalGroups["GRP1"] = ::com::s2s::ISignalGroup{{"E2E1", "SIG1", "SIG2"}};

    std::map<std::string, ISignalToIPduMapping> iSignalToIPduMappings;
    ::com::s2s::S2SE2EConfig e2eConfig;
    e2eConfig.signalGroupName = "GRP1";
    e2eConfig.startPosition   = 1;
    e2eConfig.length          = 14;
    e2eConfig.e2eDescription  = desc;
    e2eConfig.e2eProps.dataIds.push_back(1234);
    e2eConfig.e2eProps.minDataLength = 96;
    e2eConfig.e2eProps.maxDataLength = 32768;
    e2eConfigs.push_back(e2eConfig);

    iSignalIPdus.push_back({"PDU1",
                            29,
                            0,
                            1,
                            {{"E2E1", {ByteOrderEnum::mostSignificantByteLast, 8}},
                             {"SIG1", {ByteOrderEnum::mostSignificantByteLast, 104}},
                             {"SIG2", {ByteOrderEnum::mostSignificantByteLast, 112}},
                             {"SIG3", {ByteOrderEnum::mostSignificantByteLast, 112}}},
                            e2eConfigs});

    // Invalid configuration
    S2SEventConfig eventConfig
        = getAndValidateEventConfig(99, 19, 1, serviceInstanceToSignalMapping, iSignals, iSignalGroups, iSignalIPdus);
    EXPECT_FALSE(eventConfig.isConfigurationValid);
}

/// @addtogroup UT_S2SValidation_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Signal lower area overlap**
///
/// **Test Steps**
///
///            1. Call getAndValidateEventConfig. And Signal lower area overlap SignalGroup.
///
/// **Expected Result:**
///
///            1. isConfigurationValid of S2SEventConfig is false.
///
/// @endverbatim
TEST_F(ValidateS2SConfigTest, SignalGroupValidateErrorLowerSideOverlapSignal)
{
    serviceInstanceToSignalMapping.clear();
    iSignals.clear();
    iSignalIPdus.clear();

    // E2E1 Length 96 Start Pos   8 MSB (E2E Header)
    // SIG1 Length  8 Start Pos 104 MSB
    // SIG2 Length  8 Start Pos 112 MSB
    // SIG3 Length 16 Start Pos   0 MSB

    serviceInstanceToSignalMapping[std::make_tuple(99, 19, 1)] = {"SIG1", "SIG2", "SIG3"};

    iSignals["E2E1"] = {DataTypePolicyEnum::networkRepresentationFromComSpec, 96, ISignalTypeEnum::primitive};
    iSignals["SIG1"] = {DataTypePolicyEnum::networkRepresentationFromComSpec, 8, ISignalTypeEnum::primitive};
    iSignals["SIG2"] = {DataTypePolicyEnum::networkRepresentationFromComSpec, 8, ISignalTypeEnum::primitive};
    iSignals["SIG3"] = {DataTypePolicyEnum::networkRepresentationFromComSpec, 16, ISignalTypeEnum::primitive};

    iSignalGroups["GRP1"] = ::com::s2s::ISignalGroup{{"E2E1", "SIG1", "SIG2"}};

    std::map<std::string, ISignalToIPduMapping> iSignalToIPduMappings;
    ::com::s2s::S2SE2EConfig e2eConfig;
    e2eConfig.signalGroupName = "GRP1";
    e2eConfig.startPosition   = 1;
    e2eConfig.length          = 14;
    e2eConfig.e2eDescription  = desc;
    e2eConfig.e2eProps.dataIds.push_back(1234);
    e2eConfig.e2eProps.minDataLength = 96;
    e2eConfig.e2eProps.maxDataLength = 32768;
    e2eConfigs.push_back(e2eConfig);

    iSignalIPdus.push_back({"PDU1",
                            29,
                            0,
                            1,
                            {{"E2E1", {ByteOrderEnum::mostSignificantByteLast, 8}},
                             {"SIG1", {ByteOrderEnum::mostSignificantByteLast, 104}},
                             {"SIG2", {ByteOrderEnum::mostSignificantByteLast, 112}},
                             {"SIG3", {ByteOrderEnum::mostSignificantByteLast, 0}}},
                            e2eConfigs});

    // Invalid configuration
    S2SEventConfig eventConfig
        = getAndValidateEventConfig(99, 19, 1, serviceInstanceToSignalMapping, iSignals, iSignalGroups, iSignalIPdus);
    EXPECT_FALSE(eventConfig.isConfigurationValid);
}

/// @addtogroup UT_S2SValidation_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Signal all area overlap**
///
/// **Test Steps**
///
///            1. Call getAndValidateEventConfig. And Signal all area overlap SignalGroup.
///
/// **Expected Result:**
///
///            1. isConfigurationValid of S2SEventConfig is false.
///
/// @endverbatim
TEST_F(ValidateS2SConfigTest, SignalGroupValidateErrorAllOverlapSignal)
{
    serviceInstanceToSignalMapping.clear();
    iSignals.clear();
    iSignalIPdus.clear();

    // E2E1 Length  96 Start Pos   8 MSB (E2E Header)
    // SIG1 Length   8 Start Pos 104 MSB
    // SIG2 Length   8 Start Pos 112 MSB
    // SIG3 Length 128 Start Pos   0 MSB

    serviceInstanceToSignalMapping[std::make_tuple(99, 19, 1)] = {"SIG1", "SIG2", "SIG3"};

    iSignals["E2E1"] = {DataTypePolicyEnum::networkRepresentationFromComSpec, 96, ISignalTypeEnum::primitive};
    iSignals["SIG1"] = {DataTypePolicyEnum::networkRepresentationFromComSpec, 8, ISignalTypeEnum::primitive};
    iSignals["SIG2"] = {DataTypePolicyEnum::networkRepresentationFromComSpec, 8, ISignalTypeEnum::primitive};
    iSignals["SIG3"] = {DataTypePolicyEnum::networkRepresentationFromComSpec, 128, ISignalTypeEnum::primitive};

    iSignalGroups["GRP1"] = ::com::s2s::ISignalGroup{{"E2E1", "SIG1", "SIG2"}};

    std::map<std::string, ISignalToIPduMapping> iSignalToIPduMappings;
    ::com::s2s::S2SE2EConfig e2eConfig;
    e2eConfig.signalGroupName = "GRP1";
    e2eConfig.startPosition   = 1;
    e2eConfig.length          = 14;
    e2eConfig.e2eDescription  = desc;
    e2eConfig.e2eProps.dataIds.push_back(1234);
    e2eConfig.e2eProps.minDataLength = 96;
    e2eConfig.e2eProps.maxDataLength = 32768;
    e2eConfigs.push_back(e2eConfig);

    iSignalIPdus.push_back({"PDU1",
                            29,
                            0,
                            1,
                            {{"E2E1", {ByteOrderEnum::mostSignificantByteLast, 8}},
                             {"SIG1", {ByteOrderEnum::mostSignificantByteLast, 104}},
                             {"SIG2", {ByteOrderEnum::mostSignificantByteLast, 112}},
                             {"SIG3", {ByteOrderEnum::mostSignificantByteLast, 0}}},
                            e2eConfigs});

    // Invalid configuration
    S2SEventConfig eventConfig
        = getAndValidateEventConfig(99, 19, 1, serviceInstanceToSignalMapping, iSignals, iSignalGroups, iSignalIPdus);
    EXPECT_FALSE(eventConfig.isConfigurationValid);
}

} // namespace testing
} // namespace s2s
} // namespace com
