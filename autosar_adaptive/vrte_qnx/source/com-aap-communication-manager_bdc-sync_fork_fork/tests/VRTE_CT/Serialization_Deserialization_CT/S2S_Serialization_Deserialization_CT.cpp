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
//
/// @file      S2SSerialization_DeserializationCT.cpp
/// @brief     This component test case is to verify the behaviour of the serialize/deserialize functionality.
//==============================================================================

#include "com/testing/ct/ser_der/iappcts2s_2_s2sserializer.h"
#include "com/testing/ct/ser_der/iappcts2s_s2sserializer.h"

#include "gtest/gtest.h"
#include <functional>
#include <memory>

namespace com
{
namespace ser_der
{
bool isBigForCT()
{
    int x = 0x01;
    return *((char*)&x) == 0;
}
} // namespace ser_der

namespace templates
{
namespace testing
{
using namespace com::testing::ct::ser_der;

/// @brief S2S Serialization and Deserialization Component Test
///
/// @page CT_S2SSerializationDeserialization
/// @{
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: S2SSerializationDeserialization_CT
///     :id: TS_CT_S2SSerializationDeserialization
///     :status: accepted
///     :tests: SC_COM_S2S
///     :tags: test_interface
///
///     **Test Scope**
///
///         This component test is focusing on the behaviour of s2s serialization/deserialization.
///
///     **Test Design**
///
///          Test that the process of S2S serialization/deserialization is working correctly.
///
///     .. doxygenpage:: CT_S2SSerializationDeserialization_TestCases
///        :project: VRTE
///
/// @endverbatim
/// @}

class S2SSerializationDeserialization_CT : public ::testing::Test
{
public:
    S2SSerializationDeserialization_CT()
    {
    }

    // Test interface
protected:
    virtual void SetUp() override
    {
        event1OutData       = 0;
        event2OutData       = 0;
        event3OutData       = 0;
        event4OutData.Data1 = 0;
        event4OutData.Data2 = 0;
        event5OutData.fill(0);
        event6OutData = days::enumData::yesterday;
        event7OutData = {s2sEnum::red, s2sEnum::blue, s2sEnum::green};
        event8OutData = enumSignedBasetype::VALUE1;
        iSignalOutBuffer.clear();
        iSignalInBuffer.clear();
    }

    virtual void TearDown() override
    {
    }

    template<typename T>
    void createISignalInBuffer(T value)
    {
        uint8_t typeSize = sizeof(T);
        iSignalInBuffer.clear();
        if (::com::ser_der::isBigForCT())
        {
            for (uint8_t i = 0; i < typeSize; i++)
            {
                iSignalInBuffer.push_back((value >> (8u * (typeSize - i - 1u))) & 0xFFu);
            }
        }
        else
        {
            for (uint8_t i = 0; i < typeSize; i++)
            {
                iSignalInBuffer.push_back((value >> (8u * i)) & 0xFFu);
            }
        }
    }

    template<typename T>
    void checkISignalOutBuffer(T expectedValue)
    {
        uint8_t typeSize = sizeof(T);
        ASSERT_EQ(typeSize, iSignalOutBuffer.size());
        if (::com::ser_der::isBigForCT())
        {
            for (uint8_t i = 0; i < typeSize; i++)
            {
                uint8_t expected = (expectedValue >> (8 * (typeSize - i - 1))) & 0xFFu;
                EXPECT_EQ(expected, iSignalOutBuffer[i]);
            }
        }
        else
        {
            for (uint8_t i = 0; i < typeSize; i++)
            {
                uint8_t expected = (expectedValue >> (8 * i)) & 0xFFu;
                EXPECT_EQ(expected, iSignalOutBuffer[i]);
            }
        }
    }

public:
    const uint8_t event1InData{0xAA};
    const uint32_t event2InData{0xBBCCDDFF};
    const int16_t event3InData{-512};
    const S2SStruct event4InData{895, -512};
    const U8Array event5InData = U8Array{0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08, 0x09, 0x0A};
    const days::enumData event6InData{days::enumData::tomorrow};
    const s2sEnumArray event7InData{s2sEnum::red, s2sEnum::blue, s2sEnum::green};
    const enumSignedBasetype event8InData{enumSignedBasetype::VALUE1};
    uint8_t event1OutData;
    uint32_t event2OutData;
    int16_t event3OutData;
    S2SStruct event4OutData;
    U8Array event5OutData;
    days::enumData event6OutData;
    s2sEnumArray event7OutData;
    enumSignedBasetype event8OutData;
    std::vector<uint8_t> iSignalOutBuffer;
    std::vector<uint8_t> iSignalInBuffer;

    uint16_t testidentifier{19};
    uint16_t unknownIdentifier{1111};
};

// clang-format off
/// @page CT_S2SSerializationDeserialization_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// ========= ================================================================================================== =========================================================================================
/// Case      Test Case                                                                                          Expected result
/// ========= ================================================================================================== =========================================================================================
///     1     Call getS2SEventSerializer for dummy.                                                              GetISignalData returns TRUE and the object data is set correctly to the signal data.  
///
///     2     Call getS2SEventDeserializer for dummy.                                                            SetISignalData returns TRUE and the signal data is set correctly to the object data.
///
///     3     Call getS2SEventSerializer for invalid signal name.                                                GetISignalData returns FALSE and the object data is not set correctly to the signal data.
///
///     4     Call getS2SEventSerializer for invalid signal lenght.                                              GetISignalData returns FALSE and the object data is not set correctly to the signal data.
///
///     5     Call getS2SEventSerializer for invalid signal.                                                     GetISignalData returns FALSE and the object data is not set correctly to the signal data.
///
///     6     Call getS2SEventDeserializer for invalid signal name.                                              SetISignalData returns FALSE and the signal data is not set correctly to the object data.
///
///     7     Call getS2SEventDeserializer for invalid signal lenght.                                            SetISignalData returns FALSE and the signal data is not set correctly to the object data.
///
///     8     Call getS2SEventDeserializer for invalid signal.                                                   SetISignalData returns FALSE and the signal data is not set correctly to the object data.
///
///     9     Call getS2SEventSerializer for signal.                                                             GetISignalOutBufferSize returns the expected sizes.
///
///    10     Call getS2SEventSerializer for dummy.                                                              GetISignalOutBufferSize returns 0.
/// ========= ================================================================================================== =========================================================================================
///
/// **Test Steps**
///     1. Call getS2SEventSerializer/getS2SEventDeserializer
///     2. Call S2SSerializer::GetISignalData/S2SSerializer::SetISignalData/S2SSerializer::GetISignalOutBufferSize
///
/// @endverbatim
/// @}
// clang-format on

namespace s2sevent
{
TEST_F(S2SSerializationDeserialization_CT, TestDummySerializers)
{
    auto event1Serializer = getS2SEventSerializer_IAppCTS2S_S2SEvent1(unknownIdentifier);
    auto event2Serializer = getS2SEventSerializer_IAppCTS2S_S2SEvent2(unknownIdentifier);
    auto event3Serializer = getS2SEventSerializer_IAppCTS2S_S2SEvent3(unknownIdentifier);
    auto event4Serializer = getS2SEventSerializer_IAppCTS2S_S2SEvent4(unknownIdentifier);
    auto event5Serializer = getS2SEventSerializer_IAppCTS2S_S2SEvent5(unknownIdentifier);
    auto event6Serializer = getS2SEventSerializer_IAppCTS2S_S2SEvent6(unknownIdentifier);
    auto event7Serializer = getS2SEventSerializer_IAppCTS2S_S2SEvent7(unknownIdentifier);

    EXPECT_FALSE(event1Serializer->GetISignalData(iSignalOutBuffer, &event1InData, "Signal1", 8));
    EXPECT_FALSE(event2Serializer->GetISignalData(iSignalOutBuffer, &event2InData, "Signal2", 32));
    EXPECT_FALSE(event3Serializer->GetISignalData(iSignalOutBuffer, &event3InData, "Signal3", 16));
    EXPECT_FALSE(event4Serializer->GetISignalData(iSignalOutBuffer, &event4InData, "Signal4_1", 10));
    EXPECT_FALSE(event4Serializer->GetISignalData(iSignalOutBuffer, &event4InData, "Signal4_2", 10));
    EXPECT_FALSE(event5Serializer->GetISignalData(iSignalOutBuffer, &event5InData, "Signal5", 80));
    EXPECT_FALSE(event6Serializer->GetISignalData(iSignalOutBuffer, &event6InData, "Signal6", 8));
    EXPECT_FALSE(event7Serializer->GetISignalData(iSignalOutBuffer, &event7InData, "Signal7", 80));
}

TEST_F(S2SSerializationDeserialization_CT, TestDummyDeserializers)
{
    auto event1Deserializer = getS2SEventDeserializer_IAppCTS2S_S2SEvent1(unknownIdentifier);
    auto event2Deserializer = getS2SEventDeserializer_IAppCTS2S_S2SEvent2(unknownIdentifier);
    auto event3Deserializer = getS2SEventDeserializer_IAppCTS2S_S2SEvent3(unknownIdentifier);
    auto event4Deserializer = getS2SEventDeserializer_IAppCTS2S_S2SEvent4(unknownIdentifier);
    auto event5Deserializer = getS2SEventDeserializer_IAppCTS2S_S2SEvent5(unknownIdentifier);
    auto event6Deserializer = getS2SEventDeserializer_IAppCTS2S_S2SEvent6(unknownIdentifier);
    auto event7Deserializer = getS2SEventDeserializer_IAppCTS2S_S2SEvent7(unknownIdentifier);

    createISignalInBuffer(event1InData);
    EXPECT_FALSE(event1Deserializer->SetISignalData(iSignalInBuffer, &event1OutData, "Signal1", 8));
    createISignalInBuffer(event2InData);
    EXPECT_FALSE(event2Deserializer->SetISignalData(iSignalInBuffer, &event2OutData, "Signal2", 32));
    createISignalInBuffer(event3InData);
    EXPECT_FALSE(event3Deserializer->SetISignalData(iSignalInBuffer, &event3OutData, "Signal3", 16));
    createISignalInBuffer(event4InData.Data1);
    EXPECT_FALSE(event4Deserializer->SetISignalData(iSignalInBuffer, &event4OutData, "Signal4_1", 10));
    createISignalInBuffer(event4InData.Data2);
    EXPECT_FALSE(event4Deserializer->SetISignalData(iSignalInBuffer, &event4OutData, "Signal4_2", 10));
    std::copy(event5InData.begin(), event5InData.end(), iSignalInBuffer.begin());
    EXPECT_FALSE(event5Deserializer->SetISignalData(iSignalInBuffer, &event5OutData, "Signal5", 80));
    iSignalInBuffer.clear();
    iSignalInBuffer.push_back(static_cast<uint8_t>(4U));
    EXPECT_FALSE(event6Deserializer->SetISignalData(iSignalInBuffer, &event6OutData, "Signal6", 8));
    EXPECT_FALSE(event7Deserializer->SetISignalData(iSignalInBuffer, &event7OutData, "Signal7", 80));
}

TEST_F(S2SSerializationDeserialization_CT, SerializeInvalidSignalsWrongSignalsName)
{
    auto event1Serializer = getS2SEventSerializer_IAppCTS2S_S2SEvent1(testidentifier);
    auto event2Serializer = getS2SEventSerializer_IAppCTS2S_S2SEvent2(testidentifier);
    auto event3Serializer = getS2SEventSerializer_IAppCTS2S_S2SEvent3(testidentifier);
    auto event4Serializer = getS2SEventSerializer_IAppCTS2S_S2SEvent4(testidentifier);
    auto event5Serializer = getS2SEventSerializer_IAppCTS2S_S2SEvent5(testidentifier);
    auto event6Serializer = getS2SEventSerializer_IAppCTS2S_S2SEvent6(testidentifier);
    auto event7Serializer = getS2SEventSerializer_IAppCTS2S_S2SEvent7(testidentifier);

    EXPECT_FALSE(event1Serializer->GetISignalData(iSignalOutBuffer, &event1InData, "Signal20", 8));
    EXPECT_FALSE(event2Serializer->GetISignalData(iSignalOutBuffer, &event2InData, "Signal13", 32));
    EXPECT_FALSE(event3Serializer->GetISignalData(iSignalOutBuffer, &event3InData, "Signal10", 16));
    EXPECT_FALSE(event4Serializer->GetISignalData(iSignalOutBuffer, &event4InData, "Signal14", 10));
    EXPECT_FALSE(event4Serializer->GetISignalData(iSignalOutBuffer, &event4InData, "Signal15", 10));
    EXPECT_FALSE(event5Serializer->GetISignalData(iSignalOutBuffer, &event5InData, "Signal16", 80));
    EXPECT_FALSE(event6Serializer->GetISignalData(iSignalOutBuffer, &event6InData, "Signal12", 8));
    EXPECT_FALSE(event7Serializer->GetISignalData(iSignalOutBuffer, &event7InData, "Signal11", 80));
}

TEST_F(S2SSerializationDeserialization_CT, SerializeInvalidSignalsWrongSignalLength)
{
    auto event1Serializer = getS2SEventSerializer_IAppCTS2S_S2SEvent1(testidentifier);
    auto event2Serializer = getS2SEventSerializer_IAppCTS2S_S2SEvent2(testidentifier);
    auto event3Serializer = getS2SEventSerializer_IAppCTS2S_S2SEvent3(testidentifier);
    auto event4Serializer = getS2SEventSerializer_IAppCTS2S_S2SEvent4(testidentifier);
    auto event5Serializer = getS2SEventSerializer_IAppCTS2S_S2SEvent5(testidentifier);
    auto event6Serializer = getS2SEventSerializer_IAppCTS2S_S2SEvent6(testidentifier);
    auto event7Serializer = getS2SEventSerializer_IAppCTS2S_S2SEvent7(testidentifier);

    EXPECT_FALSE(event1Serializer->GetISignalData(iSignalOutBuffer, &event1InData, "Signal1", 16));
    EXPECT_FALSE(event2Serializer->GetISignalData(iSignalOutBuffer, &event2InData, "Signal2", 40));
    EXPECT_FALSE(event3Serializer->GetISignalData(iSignalOutBuffer, &event3InData, "Signal3", 17));
    EXPECT_FALSE(event4Serializer->GetISignalData(iSignalOutBuffer, &event4InData, "Signal4_1", 17));
    EXPECT_FALSE(event4Serializer->GetISignalData(iSignalOutBuffer, &event4InData, "Signal4_2", 17));
    EXPECT_FALSE(event5Serializer->GetISignalData(iSignalOutBuffer, &event5InData, "Signal5", 88));
    EXPECT_FALSE(event6Serializer->GetISignalData(iSignalOutBuffer, &event6InData, "Signal6", 17));
    EXPECT_FALSE(event7Serializer->GetISignalData(iSignalOutBuffer, &event7InData, "Signal7", 81));
}

TEST_F(S2SSerializationDeserialization_CT, SerializeValidSignals)
{
    auto event1Serializer = getS2SEventSerializer_IAppCTS2S_S2SEvent1(testidentifier);
    auto event2Serializer = getS2SEventSerializer_IAppCTS2S_S2SEvent2(testidentifier);
    auto event3Serializer = getS2SEventSerializer_IAppCTS2S_S2SEvent3(testidentifier);
    auto event4Serializer = getS2SEventSerializer_IAppCTS2S_S2SEvent4(testidentifier);
    auto event5Serializer = getS2SEventSerializer_IAppCTS2S_S2SEvent5(testidentifier);
    auto event6Serializer = getS2SEventSerializer_IAppCTS2S_S2SEvent6(testidentifier);
    auto event7Serializer = getS2SEventSerializer_IAppCTS2S_S2SEvent7(testidentifier);
    auto event8Serializer = getS2SEventSerializer_IAppCTS2S_S2SEvent8(testidentifier);

    EXPECT_TRUE(event1Serializer->GetISignalData(iSignalOutBuffer, &event1InData, "Signal1", 8));
    checkISignalOutBuffer(event1InData);

    EXPECT_TRUE(event2Serializer->GetISignalData(iSignalOutBuffer, &event2InData, "Signal2", 32));
    checkISignalOutBuffer(event2InData);

    EXPECT_TRUE(event3Serializer->GetISignalData(iSignalOutBuffer, &event3InData, "Signal3", 16));
    checkISignalOutBuffer(event3InData);

    EXPECT_TRUE(event4Serializer->GetISignalData(iSignalOutBuffer, &event4InData, "Signal4_1", 10));
    checkISignalOutBuffer(event4InData.Data1);

    EXPECT_TRUE(event4Serializer->GetISignalData(iSignalOutBuffer, &event4InData, "Signal4_2", 10));
    checkISignalOutBuffer(event4InData.Data2);

    EXPECT_TRUE(event5Serializer->GetISignalData(iSignalOutBuffer, &event5InData, "Signal5", 80));
    EXPECT_EQ(event5InData.size(), iSignalOutBuffer.size());
    for (uint8_t i = 0; i < sizeof(event5InData); i++)
    {
        EXPECT_EQ(event5InData[i], iSignalOutBuffer[i]);
    }

    EXPECT_TRUE(event6Serializer->GetISignalData(iSignalOutBuffer, &event6InData, "Signal6", 8));
    checkISignalOutBuffer(static_cast<uint16_t>(event6InData));

    EXPECT_TRUE(event7Serializer->GetISignalData(iSignalOutBuffer, &event7InData, "Signal7", 80));
    EXPECT_EQ(event7InData.size(), iSignalOutBuffer.size());
    for (uint8_t i = 0; i < sizeof(event7InData); i++)
    {
        EXPECT_EQ(static_cast<uint8_t>(event7InData[i]), iSignalOutBuffer[i]);
    }

    EXPECT_TRUE(event8Serializer->GetISignalData(iSignalOutBuffer, &event8InData, "Signal8", 16));
    checkISignalOutBuffer(static_cast<int16_t>(event8InData));
}

TEST_F(S2SSerializationDeserialization_CT, DeserializeInvalidSignalsWrongSignalNames)
{
    auto event1Deserializer = getS2SEventDeserializer_IAppCTS2S_S2SEvent1(testidentifier);
    auto event2Deserializer = getS2SEventDeserializer_IAppCTS2S_S2SEvent2(testidentifier);
    auto event3Deserializer = getS2SEventDeserializer_IAppCTS2S_S2SEvent3(testidentifier);
    auto event4Deserializer = getS2SEventDeserializer_IAppCTS2S_S2SEvent4(testidentifier);
    auto event5Deserializer = getS2SEventDeserializer_IAppCTS2S_S2SEvent5(testidentifier);
    auto event6Deserializer = getS2SEventDeserializer_IAppCTS2S_S2SEvent6(testidentifier);
    auto event7Deserializer = getS2SEventDeserializer_IAppCTS2S_S2SEvent7(testidentifier);

    createISignalInBuffer(event1InData);
    EXPECT_FALSE(event1Deserializer->SetISignalData(iSignalInBuffer, &event1OutData, "Signal20", 8));
    createISignalInBuffer(event2InData);
    EXPECT_FALSE(event2Deserializer->SetISignalData(iSignalInBuffer, &event2OutData, "Signal13", 32));
    createISignalInBuffer(event3InData);
    EXPECT_FALSE(event3Deserializer->SetISignalData(iSignalInBuffer, &event3OutData, "Signal10", 16));
    createISignalInBuffer(event4InData.Data1);
    EXPECT_FALSE(event4Deserializer->SetISignalData(iSignalInBuffer, &event4OutData, "Signal14", 10));
    createISignalInBuffer(event4InData.Data2);
    EXPECT_FALSE(event4Deserializer->SetISignalData(iSignalInBuffer, &event4OutData, "Signal15", 10));
    std::copy(event5InData.begin(), event5InData.end(), iSignalInBuffer.begin());
    EXPECT_FALSE(event5Deserializer->SetISignalData(iSignalInBuffer, &event5OutData, "Signal16", 80));
    iSignalInBuffer.clear();
    iSignalInBuffer.push_back(static_cast<uint8_t>(80));
    iSignalInBuffer.push_back(static_cast<uint8_t>(78));
    EXPECT_FALSE(event6Deserializer->SetISignalData(iSignalInBuffer, &event6OutData, "Signal12", 8));
    EXPECT_FALSE(event7Deserializer->SetISignalData(iSignalInBuffer, &event7OutData, "Signal12", 80));
}

TEST_F(S2SSerializationDeserialization_CT, DeserializeInvalidSignalsWrongSignalLength)
{
    auto event1Deserializer = getS2SEventDeserializer_IAppCTS2S_S2SEvent1(testidentifier);
    auto event2Deserializer = getS2SEventDeserializer_IAppCTS2S_S2SEvent2(testidentifier);
    auto event3Deserializer = getS2SEventDeserializer_IAppCTS2S_S2SEvent3(testidentifier);
    auto event4Deserializer = getS2SEventDeserializer_IAppCTS2S_S2SEvent4(testidentifier);
    auto event5Deserializer = getS2SEventDeserializer_IAppCTS2S_S2SEvent5(testidentifier);
    auto event6Deserializer = getS2SEventDeserializer_IAppCTS2S_S2SEvent6(testidentifier);
    auto event7Deserializer = getS2SEventDeserializer_IAppCTS2S_S2SEvent7(testidentifier);

    createISignalInBuffer(event1InData);
    EXPECT_FALSE(event1Deserializer->SetISignalData(iSignalInBuffer, &event1OutData, "Signal1", 16));
    createISignalInBuffer(event2InData);
    EXPECT_FALSE(event2Deserializer->SetISignalData(iSignalInBuffer, &event2OutData, "Signal2", 40));
    createISignalInBuffer(event3InData);
    EXPECT_FALSE(event3Deserializer->SetISignalData(iSignalInBuffer, &event3OutData, "Signal3", 17));
    createISignalInBuffer(event4InData.Data1);
    EXPECT_FALSE(event4Deserializer->SetISignalData(iSignalInBuffer, &event4OutData, "Signal4_1", 17));
    createISignalInBuffer(event4InData.Data2);
    EXPECT_FALSE(event4Deserializer->SetISignalData(iSignalInBuffer, &event4OutData, "Signal4_2", 17));
    std::copy(event5InData.begin(), event5InData.end(), iSignalInBuffer.begin());
    EXPECT_FALSE(event5Deserializer->SetISignalData(iSignalInBuffer, &event5OutData, "Signal5", 88));
    iSignalInBuffer.clear();
    iSignalInBuffer.push_back(static_cast<uint8_t>(80));
    iSignalInBuffer.push_back(static_cast<uint8_t>(78));
    EXPECT_FALSE(event6Deserializer->SetISignalData(iSignalInBuffer, &event6OutData, "Signal6", 20));
    EXPECT_FALSE(event7Deserializer->SetISignalData(iSignalInBuffer, &event7OutData, "Signal7", 81));
}

TEST_F(S2SSerializationDeserialization_CT, DeserializeValidSignals)
{
    auto event1Deserializer = getS2SEventDeserializer_IAppCTS2S_S2SEvent1(testidentifier);
    auto event2Deserializer = getS2SEventDeserializer_IAppCTS2S_S2SEvent2(testidentifier);
    auto event3Deserializer = getS2SEventDeserializer_IAppCTS2S_S2SEvent3(testidentifier);
    auto event4Deserializer = getS2SEventDeserializer_IAppCTS2S_S2SEvent4(testidentifier);
    auto event5Deserializer = getS2SEventDeserializer_IAppCTS2S_S2SEvent5(testidentifier);
    auto event6Deserializer = getS2SEventDeserializer_IAppCTS2S_S2SEvent6(testidentifier);
    auto event7Deserializer = getS2SEventDeserializer_IAppCTS2S_S2SEvent7(testidentifier);
    auto event8Deserializer = getS2SEventDeserializer_IAppCTS2S_S2SEvent8(testidentifier);

    createISignalInBuffer(event1InData);
    EXPECT_TRUE(event1Deserializer->SetISignalData(iSignalInBuffer, &event1OutData, "Signal1", 8));
    EXPECT_EQ(event1InData, event1OutData);

    createISignalInBuffer(event2InData);
    EXPECT_TRUE(event2Deserializer->SetISignalData(iSignalInBuffer, &event2OutData, "Signal2", 32));
    EXPECT_EQ(event2InData, event2OutData);

    createISignalInBuffer(event3InData);
    EXPECT_TRUE(event3Deserializer->SetISignalData(iSignalInBuffer, &event3OutData, "Signal3", 16));
    EXPECT_EQ(event3InData, event3OutData);

    createISignalInBuffer(event4InData.Data1);
    EXPECT_TRUE(event4Deserializer->SetISignalData(iSignalInBuffer, &event4OutData, "Signal4_1", 10));
    EXPECT_EQ(event4InData.Data1, event4OutData.Data1);

    createISignalInBuffer(event4InData.Data2);
    EXPECT_TRUE(event4Deserializer->SetISignalData(iSignalInBuffer, &event4OutData, "Signal4_2", 10));
    EXPECT_EQ(event4InData.Data2, event4OutData.Data2);

    iSignalInBuffer.resize(event5InData.size());
    std::copy(event5InData.begin(), event5InData.end(), iSignalInBuffer.begin());
    EXPECT_TRUE(event5Deserializer->SetISignalData(iSignalInBuffer, &event5OutData, "Signal5", 80));
    EXPECT_EQ(event5InData, event5OutData);

    iSignalInBuffer.clear();
    iSignalInBuffer.push_back(static_cast<uint8_t>(80));
    iSignalInBuffer.push_back(static_cast<uint8_t>(78));
    EXPECT_TRUE(event6Deserializer->SetISignalData(iSignalInBuffer, &event6OutData, "Signal6", 16));
    EXPECT_EQ(event6OutData, event6InData);

    iSignalInBuffer.clear();
    iSignalInBuffer.push_back(static_cast<uint8_t>(0));
    iSignalInBuffer.push_back(static_cast<uint8_t>(4));
    iSignalInBuffer.push_back(static_cast<uint8_t>(2));
    EXPECT_TRUE(event7Deserializer->SetISignalData(iSignalInBuffer, &event7OutData, "Signal7", 80));
    EXPECT_EQ(event7OutData, event7InData);

    createISignalInBuffer(static_cast<int16_t>(event8InData));
    EXPECT_TRUE(event8Deserializer->SetISignalData(iSignalInBuffer, &event8OutData, "Signal8", 16));
    EXPECT_EQ(event8OutData, event8InData);
}

TEST_F(S2SSerializationDeserialization_CT, CorrectBufferSizeValidSignals)
{
    auto event1Serializer = getS2SEventSerializer_IAppCTS2S_S2SEvent1(testidentifier);
    auto event2Serializer = getS2SEventSerializer_IAppCTS2S_S2SEvent2(testidentifier);
    auto event3Serializer = getS2SEventSerializer_IAppCTS2S_S2SEvent3(testidentifier);
    auto event4Serializer = getS2SEventSerializer_IAppCTS2S_S2SEvent4(testidentifier);
    auto event5Serializer = getS2SEventSerializer_IAppCTS2S_S2SEvent5(testidentifier);
    auto event6Serializer = getS2SEventSerializer_IAppCTS2S_S2SEvent6(testidentifier);
    auto event7Serializer = getS2SEventSerializer_IAppCTS2S_S2SEvent7(testidentifier);
    auto event8Serializer = getS2SEventSerializer_IAppCTS2S_S2SEvent8(testidentifier);

    EXPECT_EQ(event1Serializer->GetISignalOutBufferSize(), 1);
    EXPECT_EQ(event2Serializer->GetISignalOutBufferSize(), 4);
    EXPECT_EQ(event3Serializer->GetISignalOutBufferSize(), 2);
    EXPECT_EQ(event4Serializer->GetISignalOutBufferSize(), 2);
    EXPECT_EQ(event5Serializer->GetISignalOutBufferSize(), 10);
    EXPECT_EQ(event6Serializer->GetISignalOutBufferSize(), 2);
    EXPECT_EQ(event7Serializer->GetISignalOutBufferSize(), 10);
    EXPECT_EQ(event8Serializer->GetISignalOutBufferSize(), 2);
}

TEST_F(S2SSerializationDeserialization_CT, CorrectBufferSizeDummy)
{
    auto event1Serializer = getS2SEventSerializer_IAppCTS2S_S2SEvent1(unknownIdentifier);
    auto event2Serializer = getS2SEventSerializer_IAppCTS2S_S2SEvent2(unknownIdentifier);
    auto event3Serializer = getS2SEventSerializer_IAppCTS2S_S2SEvent3(unknownIdentifier);
    auto event4Serializer = getS2SEventSerializer_IAppCTS2S_S2SEvent4(unknownIdentifier);
    auto event5Serializer = getS2SEventSerializer_IAppCTS2S_S2SEvent5(unknownIdentifier);
    auto event6Serializer = getS2SEventSerializer_IAppCTS2S_S2SEvent6(unknownIdentifier);
    auto event7Serializer = getS2SEventSerializer_IAppCTS2S_S2SEvent7(unknownIdentifier);
    auto event8Serializer = getS2SEventSerializer_IAppCTS2S_S2SEvent8(unknownIdentifier);

    EXPECT_EQ(event1Serializer->GetISignalOutBufferSize(), 0);
    EXPECT_EQ(event2Serializer->GetISignalOutBufferSize(), 0);
    EXPECT_EQ(event3Serializer->GetISignalOutBufferSize(), 0);
    EXPECT_EQ(event4Serializer->GetISignalOutBufferSize(), 0);
    EXPECT_EQ(event5Serializer->GetISignalOutBufferSize(), 0);
    EXPECT_EQ(event6Serializer->GetISignalOutBufferSize(), 0);
    EXPECT_EQ(event7Serializer->GetISignalOutBufferSize(), 0);
    EXPECT_EQ(event8Serializer->GetISignalOutBufferSize(), 0);
}
} // namespace s2sevent

// clang-format off
/// @page CT_S2SSerializationDeserialization_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// ========= ================================================================================================== ====================================================================================
/// Case      Test Case                                                                                          Expected result
/// ========= ================================================================================================== ====================================================================================
///     1     Call getS2SEventSerializer for another service with the same event name.                           GetISignalData returns TRUE and the object data is set correctly to the signal data.  
///
///     2     Call getS2SEventDeserializer for another service with the same event name.                         SetISignalData returns TRUE and the signal data is set correctly to the object data.
/// ========= ================================================================================================== ====================================================================================
///
/// **Test Steps**
///     1. Call getS2SEventSerializer/getS2SEventDeserializer
///     2. Call S2SSerializer::GetISignalData/S2SSerializer::SetISignalData
///
/// @endverbatim
/// @}
// clang-format on

namespace s2seventmultipleservice
{
TEST_F(S2SSerializationDeserialization_CT, SerializeMultipleServiceSameEventName)
{
    // Test to confirm fix for PWI 37117 (Sending S2S fails when multiple Service Interfaces have the same namespace,
    // instance ID, and event name but different signal name)
    auto event1Serializer = getS2SEventSerializer_IAppCTS2S_2_S2SEvent1(testidentifier);
    auto event2Serializer = getS2SEventSerializer_IAppCTS2S_2_S2SEvent2(testidentifier);

    EXPECT_TRUE(event1Serializer->GetISignalData(iSignalOutBuffer, &event1InData, "Signal1_2", 8));
    checkISignalOutBuffer(event1InData);

    EXPECT_TRUE(event2Serializer->GetISignalData(iSignalOutBuffer, &event2InData, "Signal2", 32));
    checkISignalOutBuffer(event2InData);
}

TEST_F(S2SSerializationDeserialization_CT, DeserializeMultipleServiceSameEventName)
{
    // Test to confirm fix for PWI 37117 (Sending S2S fails when multiple Service Interfaces have the same namespace,
    // instance ID, and event name but different signal name)
    auto event1Deserializer = getS2SEventDeserializer_IAppCTS2S_2_S2SEvent1(testidentifier);
    auto event2Deserializer = getS2SEventDeserializer_IAppCTS2S_2_S2SEvent2(testidentifier);

    createISignalInBuffer(event1InData);
    EXPECT_TRUE(event1Deserializer->SetISignalData(iSignalInBuffer, &event1OutData, "Signal1_2", 8));
    EXPECT_EQ(event1InData, event1OutData);

    createISignalInBuffer(event2InData);
    EXPECT_TRUE(event2Deserializer->SetISignalData(iSignalInBuffer, &event2OutData, "Signal2", 32));
    EXPECT_EQ(event2InData, event2OutData);
}
} // namespace s2seventmultipleservice
} // namespace testing
} // namespace templates
} // namespace com
