//==============================================================================================
// C O P Y R I G H T
//----------------------------------------------------------------------------------------------
/// @copyright (c) 2023-2024 by Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//==============================================================================================
//
/// @file      FlatCfgReader_CT.cpp
/// @brief     This component test case is to verify the behaviour of FlatCfgReader.
//==============================================================================================

#include "gtest/gtest.h"
#include <map>
#include <stdlib.h>
#include <string>

// File Under Test
#include "FlatCfgReader.hpp"

namespace com
{
namespace someip
{
namespace testing
{
/// @page CT_GatewayFlatbufferReader
/// @{
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: CT_GatewayFlatbufferReader
///     :id: TS_CT_GatewayFlatbufferReader
///     :status: accepted
///     :tests: SWS_CM_EXT_90109, SWS_CM_EXT_90116, SWS_CM_EXT_11346_1, SC_COM_SIPGW_CONFIG_READER
///     :tags: test_req_based
///
///     **Test Scope**
///
///         Test that gateway FlatCfgReader reads correctly the data from com__SWCL_1_flatcfg.bin.
///
///
///     **Test Design**
///
///         Call configReader.prepareServiceInstances().
///         Get the service configurations by calling configReader.getServiceInstances().
///         Compare the read service configurations with the expected values.
///
///     .. doxygenpage:: CT_GatewayFlatbufferReader_TestCases
///        :project: VRTE
///
/// @endverbatim
/// @}
class CT_GatewayFlatbufferReader : public ::testing::Test
{
public:
    using ExpectedServiceKey = std::pair<int32_t, bool>; // instance id, provided service

    CT_GatewayFlatbufferReader() : m_configReader()
    {
    }

    std::string testId()
    {
        return std::string(::testing::UnitTest::GetInstance()->current_test_info()->test_case_name()) + "."
               + std::string(::testing::UnitTest::GetInstance()->current_test_info()->name());
    }

    void compareConfiguration(std::map<ExpectedServiceKey, ServiceDefinition>& expectedDefinitions,
                              std::vector<ServiceDefinition>& rxServiceDefintion);

    FlatCfgReader m_configReader;
};

/// @brief Compares configurations.
/// @param [in] expectedDefinitions The expected config
/// @param [in] rxServiceDefintion The received config
/// @return No return. Expects equality.
void CT_GatewayFlatbufferReader::compareConfiguration(
    std::map<ExpectedServiceKey, ServiceDefinition>& expectedDefinitions,
    std::vector<ServiceDefinition>& rxServiceDefintion)
{
    ASSERT_EQ(expectedDefinitions.size(), rxServiceDefintion.size())
        << "Expected definitions size is not the same as rxServiceDefintion size";

    uint32_t i = 0;
    for (auto it = rxServiceDefintion.begin(); it != rxServiceDefintion.end(); it++)
    {
        int32_t instanceId = it->getInstanceID();
        bool provided      = it->getIsProvided();
        auto expectedIt    = expectedDefinitions.find(ExpectedServiceKey{instanceId, provided});
        ASSERT_NE(expectedIt, expectedDefinitions.end()) << "Expected definitions doesnt contain rxServiceDefintion";

        auto& expecteDefinition = expectedIt->second;

        EXPECT_EQ(expecteDefinition.getServiceID(), it->getServiceID())
            << "ServiceId of ServiceInterface(" << i << ") should be " << expecteDefinition.getServiceID();
        EXPECT_EQ(expecteDefinition.getInstanceID(), it->getInstanceID())
            << "InstanceId of ServiceInterface(" << i << ") should be " << expecteDefinition.getInstanceID();
        EXPECT_EQ(expecteDefinition.getIsProvided(), it->getIsProvided())
            << "Mismatch in ServiceInterface(" << i << ") IsOfferedByDomain";

        ASSERT_EQ(expecteDefinition.getEventDefinitions().size(), it->getEventDefinitions().size())
            << "Failed at i = " << i;
        ASSERT_EQ(expecteDefinition.getMethodDefinitions().size(), it->getMethodDefinitions().size())
            << "Failed at i = " << i;
        ASSERT_EQ(expecteDefinition.getFieldDefinitions().size(), it->getFieldDefinitions().size())
            << "Failed at i = " << i;

        for (size_t j = 0; j < expecteDefinition.getEventDefinitions().size(); j++)
        {
            EXPECT_EQ(expecteDefinition.getEventDefinitions().at(j), it->getEventDefinitions().at(j))
                << "Failed at j = " << j;
        }

        for (size_t j = 0; j < expecteDefinition.getMethodDefinitions().size(); j++)
        {
            EXPECT_EQ(expecteDefinition.getMethodDefinitions().at(j), it->getMethodDefinitions().at(j))
                << "Failed at j = " << j;
        }

        for (size_t j = 0; j < expecteDefinition.getFieldDefinitions().size(); j++)
        {
            EXPECT_EQ(expecteDefinition.getFieldDefinitions().at(j), it->getFieldDefinitions().at(j))
                << "Failed at j = " << j;
        }
        i++;
    }
}

// clang-format off
/// @page CT_GatewayFlatbufferReader_TestCases
/// @{
///
/// @verbatim embed:rst:leading-slashes
/// ========= ================================================================================================== ========================================================================================
/// Case      Test Case                                                                                          Expected result
/// ========= ================================================================================================== ========================================================================================
///     1     Read flatcfg configuration.                                                                            The configuration read by Gateway FlatCfgReader is the same as the one configured in arxmls.
/// ========= ================================================================================================== ========================================================================================
///
/// **Test Steps**
///     1. Call configReader.prepareServiceInstances().
///     2. Get the service configurations by calling configReader.getServiceInstances().
///     3. Compare the read service configurations with the expected values. 
///    
/// @endverbatim
/// @}
// clang-format on
namespace compare
{
TEST_F(CT_GatewayFlatbufferReader, TestCompareOkConfiguration)
{
    EXPECT_TRUE(m_configReader.prepareServiceInstances());

    std::vector<ServiceDefinition>& rxServiceDefintion = m_configReader.getServiceInstances();

    std::map<ExpectedServiceKey, ServiceDefinition> expectedDefinitions;

    // Provided 0
    {
        ServiceDefinition definition(11, 254, 4294967294, 101, true);
        std::string interfaceEvent = "/ara/com/testing/Test_CustomSerializationSize/CustomEvent";
        definition.getEventDefinitions().push_back({interfaceEvent,
                                                    11,
                                                    112233,
                                                    1337228,
                                                    777777,
                                                    false,
                                                    COMFlatBuffer::TransportLayerProtocolEnum::Tcp,
                                                    1404,
                                                    {}});
        definition.getMethodDefinitions().push_back({"CustomMethod", 12, 1000000, 1000000, false, 54321});
        definition.getMethodDefinitions().push_back({"CustomMethodFF", 16, 1000000, 0, true, 20});
        definition.getFieldDefinitions().push_back({"CustomField", 13, 14, 15, 7, 1122, 999998, 1231231, 12345});
        expectedDefinitions.insert({ExpectedServiceKey{101, true}, definition});
    }

    // Provided 1
    {
        ServiceDefinition definition(10, 1, 0, 102, true);
        std::string interfaceEvent = "/ara/com/testing/Test_DefaultSerializationSize/DefaultEvent";
        definition.getEventDefinitions().push_back(
            {interfaceEvent, 1, 10240, 20, 10, false, COMFlatBuffer::TransportLayerProtocolEnum::Udp, 1122, {}});
        definition.getMethodDefinitions().push_back({"DefaultMethod", 2, 10240, 10240, false, 20});
        definition.getFieldDefinitions().push_back({"DefaultField", 3, 4, 5, 7, 10240, 20, 10, 20});
        expectedDefinitions.insert({ExpectedServiceKey{102, true}, definition});
    }

    // Provided 2
    {
        ServiceDefinition definition(12, 1, 1, 103, true);
        definition.getFieldDefinitions().push_back({"FieldOnlyNotify", 21, 0, 0, 1, 10240, 20, 10, 20});
        definition.getFieldDefinitions().push_back({"FieldOnlySet", 0, 0, 22, 4, 10240, 20, 10, 20});
        definition.getFieldDefinitions().push_back({"FieldOnlyGet", 0, 23, 0, 2, 10240, 20, 10, 20});
        definition.getFieldDefinitions().push_back({"FieldGetSet", 0, 24, 25, 6, 10240, 20, 10, 20});
        definition.getFieldDefinitions().push_back({"FieldGetSetNotify", 26, 27, 28, 7, 10240, 20, 10, 20});
        expectedDefinitions.insert({ExpectedServiceKey{103, true}, definition});
    }

    // Provided 3
    {
        ServiceDefinition definition(13, 2, 2, 104, true);
        definition.getMethodDefinitions().push_back({"MethodFF_NoIn", 31, 0, 0, true, 20});
        definition.getMethodDefinitions().push_back({"MethodFF_In", 32, 10240, 0, true, 20});
        definition.getMethodDefinitions().push_back({"MethodRR_OnlyOut", 33, 10240, 10240, false, 20});
        definition.getMethodDefinitions().push_back({"MethodRR_OnlyIn", 34, 10240, 32, false, 20});
        definition.getMethodDefinitions().push_back({"MethodRR_InAndOut", 35, 10240, 10240, false, 20});
        definition.getMethodDefinitions().push_back({"MethodRR_NoInNoOut", 36, 10240, 32, false, 20});
        expectedDefinitions.insert({ExpectedServiceKey{104, true}, definition});
    }

    // Provided 4
    {
        // SWS_CM_EXT_11346_1
        ServiceDefinition definition(15, 3, 3, 105, true);
        definition.getEventDefinitions().push_back(
            {"/ara/com/testing/Test_S2SSecOC/S2SPrimitiveEvent",
             51,
             10240,
             20,
             10,
             true,
             COMFlatBuffer::TransportLayerProtocolEnum::Udp,
             1404,
             {ara::core::InstanceSpecifier{ara::core::StringView("FCInteractions/providedS2SPrimitiveMapping")},
              "CMAC/AES-128",
              99,
              101,
              32,
              32,
              48,
              10,
              10,
              static_cast<uint8_t>(SecOCState::kS2SOk)}});
        definition.getEventDefinitions().push_back(
            {"/ara/com/testing/Test_S2SSecOC/S2SStructEvent",
             52,
             10240,
             20,
             10,
             true,
             COMFlatBuffer::TransportLayerProtocolEnum::Udp,
             1404,
             {ara::core::InstanceSpecifier{ara::core::StringView("FCInteractions/providedS2SStructMapping")},
              "CMAC/AES-128",
              110,
              111,
              32,
              32,
              48,
              9,
              9,
              static_cast<uint8_t>(SecOCState::kS2SOk)}});
        expectedDefinitions.insert({ExpectedServiceKey{105, true}, definition});
    }

    // Provided 5
    {
        // SWS_CM_EXT_90109 & SWS_CM_EXT_90116
        ServiceDefinition definition(14, 4, 4, 106, true);
        definition.getEventDefinitions().push_back(
            {"/ara/com/testing/Test_SomeipSecOC/SecOCEventUDP",
             42,
             10240,
             20,
             10,
             false,
             COMFlatBuffer::TransportLayerProtocolEnum::Udp,
             1404,
             {ara::core::InstanceSpecifier{ara::core::StringView("FCInteractions/providedSomeipSecOCUDPMapping")},
              "CMAC/AES-128",
              2,
              2,
              16,
              8,
              8,
              1,
              1,
              static_cast<uint8_t>(SecOCState::kSomeipOk)}});
        definition.getEventDefinitions().push_back(
            {"/ara/com/testing/Test_SomeipSecOC/SecOCEventTCP",
             41,
             10240,
             20,
             10,
             false,
             COMFlatBuffer::TransportLayerProtocolEnum::Tcp,
             1404,
             {ara::core::InstanceSpecifier{ara::core::StringView("FCInteractions/providedSomeipSecOCTCPMapping")},
              "CMAC/AES-128",
              1,
              1,
              32,
              16,
              16,
              5,
              7,
              static_cast<uint8_t>(SecOCState::kSomeipOk)}});
        expectedDefinitions.insert({ExpectedServiceKey{106, true}, definition});
    }

    // Required 0
    {
        ServiceDefinition definition(11, 254, 4294967294, 101, false);
        std::string interfaceEvent = "/ara/com/testing/Test_CustomSerializationSize/CustomEvent";
        definition.getEventDefinitions().push_back({interfaceEvent,
                                                    11,
                                                    112233,
                                                    1337228,
                                                    777777,
                                                    false,
                                                    COMFlatBuffer::TransportLayerProtocolEnum::Tcp,
                                                    1404,
                                                    {}});
        definition.getMethodDefinitions().push_back({"CustomMethod", 12, 1000000, 1000000, false, 54321});
        definition.getMethodDefinitions().push_back({"CustomMethodFF", 16, 1000000, 0, true, 20});
        definition.getFieldDefinitions().push_back({"CustomField", 13, 14, 15, 7, 1122, 999998, 1231231, 12345});
        expectedDefinitions.insert({ExpectedServiceKey{101, false}, definition});
    }

    // Required 1
    {
        ServiceDefinition definition(10, 1, 0, 102, false);
        std::string interfaceEvent = "/ara/com/testing/Test_DefaultSerializationSize/DefaultEvent";
        definition.getEventDefinitions().push_back(
            {interfaceEvent, 1, 10240, 20, 10, false, COMFlatBuffer::TransportLayerProtocolEnum::Udp, 1122, {}});
        definition.getMethodDefinitions().push_back({"DefaultMethod", 2, 10240, 10240, false, 20});
        definition.getFieldDefinitions().push_back({"DefaultField", 3, 4, 5, 7, 10240, 20, 10, 20});
        expectedDefinitions.insert({ExpectedServiceKey{102, false}, definition});
    }

    // Required 2
    {
        ServiceDefinition definition(12, 1, 1, 103, false);
        definition.getFieldDefinitions().push_back({"FieldOnlyNotify", 21, 0, 0, 1, 10240, 20, 10, 20});
        definition.getFieldDefinitions().push_back({"FieldOnlySet", 0, 0, 22, 4, 10240, 20, 10, 20});
        definition.getFieldDefinitions().push_back({"FieldOnlyGet", 0, 23, 0, 2, 10240, 20, 10, 20});
        definition.getFieldDefinitions().push_back({"FieldGetSet", 0, 24, 25, 6, 10240, 20, 10, 20});
        definition.getFieldDefinitions().push_back({"FieldGetSetNotify", 26, 27, 28, 7, 10240, 20, 10, 20});
        expectedDefinitions.insert({ExpectedServiceKey{103, false}, definition});
    }

    // Required 3
    {
        ServiceDefinition definition(13, 2, 2, 104, false);
        definition.getMethodDefinitions().push_back({"MethodFF_NoIn", 31, 0, 0, true, 20});
        definition.getMethodDefinitions().push_back({"MethodFF_In", 32, 10240, 0, true, 20});
        definition.getMethodDefinitions().push_back({"MethodRR_OnlyOut", 33, 10240, 10240, false, 20});
        definition.getMethodDefinitions().push_back({"MethodRR_OnlyIn", 34, 10240, 32, false, 20});
        definition.getMethodDefinitions().push_back({"MethodRR_InAndOut", 35, 10240, 10240, false, 20});
        definition.getMethodDefinitions().push_back({"MethodRR_NoInNoOut", 36, 10240, 32, false, 20});
        expectedDefinitions.insert({ExpectedServiceKey{104, false}, definition});
    }

    // Required 4
    {
        // SWS_CM_EXT_11346_1
        ServiceDefinition definition(15, 3, 3, 105, false);
        definition.getEventDefinitions().push_back(
            {"/ara/com/testing/Test_S2SSecOC/S2SPrimitiveEvent",
             51,
             10240,
             20,
             10,
             true,
             COMFlatBuffer::TransportLayerProtocolEnum::Udp,
             1404,
             {ara::core::InstanceSpecifier{ara::core::StringView("FCInteractions/requiredS2SPrimitiveMapping")},
              "CMAC/AES-128",
              99,
              101,
              32,
              32,
              48,
              10,
              10,
              static_cast<uint8_t>(SecOCState::kS2SOk)}});
        definition.getEventDefinitions().push_back(
            {"/ara/com/testing/Test_S2SSecOC/S2SStructEvent",
             52,
             10240,
             20,
             10,
             true,
             COMFlatBuffer::TransportLayerProtocolEnum::Udp,
             1404,
             {ara::core::InstanceSpecifier{ara::core::StringView("FCInteractions/requiredS2SStructMapping")},
              "CMAC/AES-128",
              110,
              111,
              32,
              32,
              48,
              9,
              9,
              static_cast<uint8_t>(SecOCState::kS2SOk)}});
        expectedDefinitions.insert({ExpectedServiceKey{105, false}, definition});
    }

    // Required 5
    {
        // SWS_CM_EXT_90109 & SWS_CM_EXT_90116
        ServiceDefinition definition(14, 4, 4, 106, false);
        definition.getEventDefinitions().push_back(
            {"/ara/com/testing/Test_SomeipSecOC/SecOCEventUDP",
             42,
             10240,
             20,
             10,
             false,
             COMFlatBuffer::TransportLayerProtocolEnum::Udp,
             1404,
             {ara::core::InstanceSpecifier{ara::core::StringView("FCInteractions/requiredSomeipSecOCUDPMapping")},
              "CMAC/AES-128",
              2,
              2,
              16,
              8,
              8,
              1,
              1,
              static_cast<uint8_t>(SecOCState::kSomeipOk)}});
        definition.getEventDefinitions().push_back(
            {"/ara/com/testing/Test_SomeipSecOC/SecOCEventTCP",
             41,
             10240,
             20,
             10,
             false,
             COMFlatBuffer::TransportLayerProtocolEnum::Tcp,
             1404,
             {ara::core::InstanceSpecifier{ara::core::StringView("FCInteractions/requiredSomeipSecOCTCPMapping")},
              "CMAC/AES-128",
              1,
              1,
              32,
              16,
              16,
              5,
              7,
              static_cast<uint8_t>(SecOCState::kSomeipOk)}});
        expectedDefinitions.insert({ExpectedServiceKey{106, false}, definition});
    }

    CT_GatewayFlatbufferReader::compareConfiguration(expectedDefinitions, rxServiceDefintion);
}
} // namespace compare

int main(int argc, char** argv)
{
    // The following line must be executed to initialize Google Mock
    // (and Google Test) before running the tests.
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}

} // namespace testing

} /* end namespace someip */
} /* end namespace com */
