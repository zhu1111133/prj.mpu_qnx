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
/// @file      MappingFtl_CT.cpp
/// @brief     This component test case is to verify the implicit IPC configuration mapping.
//==============================================================================================
#include "com/testing/ct/cfg_mapping/interface1/verifyeventmethodfieldordering_common.h"
#include "com/testing/ct/cfg_mapping/interface1/verifyeventmethodfieldordering_mapping.h"
#include "com/testing/ct/cfg_mapping/interface2/verifyeventmethodfieldorderingsmall_common.h"
#include "com/testing/ct/cfg_mapping/interface2/verifyeventmethodfieldorderingsmall_mapping.h"
#include "com/testing/ct/cfg_mapping/testinferfaceipc_common.h"
#include "com/testing/ct/cfg_mapping/testinferfaceipc_mapping.h"
#include "config/implicit/Service.hpp"

#include "gtest/gtest.h"
#include <string>

namespace com
{
namespace templates
{
namespace testing
{
using namespace com::testing::ct::cfg_mapping;

/// @brief Configuration Mapping IPC Component Test
///
/// @page CT_MappingFtl
/// @{
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: MappingFtl_CT
///     :id: TS_CT_MappingFtl
///     :status: accepted
///     :tests: SWS_CM_EXT_00201, SWS_CM_EXT_00207, SWS_CM_EXT_00209, SWS_CM_EXT_00210, SWS_CM_EXT_00212,
///             SWS_CM_EXT_00213, SWS_CM_EXT_00214, SWS_CM_EXT_00215, SWS_CM_EXT_00405, SC_COM_GEN_MAPPING
///     :tags: test_equi_class, test_req_based
///
///     **Test Scope**
///
///         This component test is focusing on verifying that the attributes of events, fields and methods retain the
///         expected values.
///
///     **Test Design**
///
///         Testing the Configuration Mapping is working correctly.
///
///     .. doxygenpage:: CT_MappingFtl_TestCases
///        :project: VRTE
///
/// @endverbatim
/// @}

class MappingFtl_CT : public ::testing::Test
{
};

// clang-format off
/// @page CT_MappingFtl_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// ========= ================================================================================================== ==============================================================================================================================
/// Case      Test Case                                                                                          Expected result
/// ========= ================================================================================================== ==============================================================================================================================
///     1     Test size, maxslotsperpublisher, maxslotspersubscriber annotations of members                         The serialization size, maxslots, maxslotsperpublisher and maxslotspersubscriber for all elements match the expected value.
/// ========= ================================================================================================== ==============================================================================================================================
///
/// **Test Steps**
///     1. Gather the events, methods and fields in the configuration.
///     2. Verify their serialization size, maxslots, maxslotsperpublisher and maxslotspersubscriber to match the expected value.
///
/// @endverbatim
/// @}
// clang-format on

namespace customsizeconfigs
{
TEST_F(MappingFtl_CT, CustomSizeOfMembers)
{
    // Gather the events, methods and fields in the configuration.
    // Verify their serialization size, maxslots, maxslotsperpublisher and maxslotspersubscriber to match the expected value.
    uint32_t amountOfChecks            = 0;
    auto& testInterfaceIpcEventConfigs = *(GetTestInferfaceIPCServiceIntfCfg().events());
    for (auto i = 0U; i < testInterfaceIpcEventConfigs.size(); i++)
    {
        auto& eventConfig = testInterfaceIpcEventConfigs[i];
        if (strcmp(eventConfig.name()->c_str(), "customSizeEvent") == 0)
        {
            EXPECT_EQ(eventConfig.maxSerializationSize(), 112233U);
            EXPECT_EQ(eventConfig.maxPublisherSlots(), 1337228UL);
            EXPECT_EQ(eventConfig.maxSubscriberSlots(), 777777UL);
            amountOfChecks++;
        }
        else if (strcmp(eventConfig.name()->c_str(), "simpleStructCT") == 0)
        {
            EXPECT_EQ(eventConfig.maxSerializationSize(), 10240U);
            EXPECT_EQ(eventConfig.maxPublisherSlots(), 20UL);
            EXPECT_EQ(eventConfig.maxSubscriberSlots(), 10UL);
            amountOfChecks++;
        }
    }

    auto& testInterfaceIpcMethodConfigs = *(GetTestInferfaceIPCServiceIntfCfg().methods());
    for (auto i = 0U; i < testInterfaceIpcMethodConfigs.size(); i++)
    {
        auto& methodConfig = testInterfaceIpcMethodConfigs[i];
        if (strcmp(methodConfig.name()->c_str(), "customSizeMethod1") == 0)
        {
            EXPECT_EQ(methodConfig.requestMaxSerializationSize(), 0);
            EXPECT_EQ(methodConfig.responseMaxSerializationSize(), 0);
            EXPECT_EQ(methodConfig.maxSlots(), 112233U);
            amountOfChecks++;
        }
        else if (strcmp(methodConfig.name()->c_str(), "customSizeMethod2") == 0)
        {
            EXPECT_EQ(methodConfig.requestMaxSerializationSize(), 100000U);
            EXPECT_EQ(methodConfig.responseMaxSerializationSize(), 0);
            EXPECT_EQ(methodConfig.maxSlots(), 20U);
            amountOfChecks++;
        }
        else if (strcmp(methodConfig.name()->c_str(), "customSizeMethod3") == 0)
        {
            EXPECT_EQ(methodConfig.requestMaxSerializationSize(), 130000000U);
            EXPECT_EQ(methodConfig.responseMaxSerializationSize(), 130000000U);
            EXPECT_EQ(methodConfig.maxSlots(), 20U);
            amountOfChecks++;
        }
        else if (strcmp(methodConfig.name()->c_str(), "MethodCT") == 0)
        {
            EXPECT_EQ(methodConfig.requestMaxSerializationSize(), 0);
            EXPECT_EQ(methodConfig.responseMaxSerializationSize(), 0);
            EXPECT_EQ(methodConfig.maxSlots(), 20U);
            amountOfChecks++;
        }
    }

    auto& testInterfaceIpcFieldConfigs = *(GetTestInferfaceIPCServiceIntfCfg().fields());
    for (auto i = 0U; i < testInterfaceIpcFieldConfigs.size(); i++)
    {
        auto& fieldConfig = testInterfaceIpcFieldConfigs[i];
        if (strcmp(fieldConfig.name()->c_str(), "customSizeField") == 0)
        {
            EXPECT_EQ(fieldConfig.notifier()->maxSerializationSize(), 999999U);
            EXPECT_EQ(fieldConfig.notifier()->maxPublisherSlots(), 98988898UL);
            EXPECT_EQ(fieldConfig.notifier()->maxSubscriberSlots(), 97777777UL);

            EXPECT_EQ(fieldConfig.setter()->requestMaxSerializationSize(), 999999U);
            EXPECT_EQ(fieldConfig.setter()->responseMaxSerializationSize(), 999999U);
            EXPECT_EQ(fieldConfig.setter()->maxSlots(), 445566U);

            EXPECT_EQ(fieldConfig.getter()->requestMaxSerializationSize(), 999999U);
            EXPECT_EQ(fieldConfig.getter()->responseMaxSerializationSize(), 999999U);
            EXPECT_EQ(fieldConfig.getter()->maxSlots(), 445566U);

            amountOfChecks++;
        }
    }
    EXPECT_EQ(amountOfChecks, 7U);
}
} // namespace customsizeconfigs

// clang-format off
/// @page CT_MappingFtl_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// ========= ================================================================================================== ==================================================================================
/// Case      Test Case                                                                                          Expected result
/// ========= ================================================================================================== ==================================================================================
///     1     Check that the Service ID is generated based on service's name and namespace.                        Stable way of mapping to service id exists.
///
///     2     Check that the Service instance defined events are generated.                                        Events with the same names as defined in the configuration exist.
///                                                                                                                The events have unique ids.        
///
///     3     Check that the Service instance defined methods are generated.                                       Methods with the same names as defined in the configuration exist.
///                                                                                                                The methods have unique ids.  
///
///     4     Check that the Service instance defined fields are generated.                                        Fields with the same names as defined in the configuration exist.
///                                                                                                                Fields' getters, setters, and notifiers with the same names as defined exist.
///                                                                                                                The getters, setters, and notifiers have unique ids.  
///
/// ========= ================================================================================================== ==================================================================================
///
/// **Test Steps**
///     1. Get the service interface configuration from the generated file.
///     2. Gather the events, methods and fields from the config.
///     3. Verify their names and ids.
///
/// @endverbatim
/// @ID{[SWS_CM_EXT_00207, SWS_CM_EXT_00209, SWS_CM_EXT_00210, SWS_CM_EXT_00212, SWS_CM_EXT_00213, SWS_CM_EXT_00214, SWS_CM_EXT_00215, SWS_CM_EXT_00405]}
/// @}
// clang-format on
namespace implicit_config
{
TEST_F(MappingFtl_CT, ImplicitServiceElements)
{
    // Deployment for instance having service id based on namespace and name
    auto& deployment = GetTestInferfaceIPCServiceIntfCfg();
    EXPECT_EQ(deployment.serviceId(), ::com::utils::HashFnv1a64("com.testing.ct.cfg_mapping.TestInferfaceIPC"));

    // Gather the events, methods and fields in the configuration.
    auto& events  = *deployment.events();
    auto& methods = *deployment.methods();
    auto& fields  = *deployment.fields();

    // Verify their names & ids.
    std::vector<std::string> eventNames = {"simpleStructCT", "customSizeEvent"};
    EXPECT_EQ(eventNames.size(), events.size());
    for (auto i = 0U; i < events.size(); ++i)
    {
        auto& eventConfig = events[i];
        EXPECT_EQ(eventConfig.id(), i);
        std::string eventName(eventConfig.name()->c_str());
        EXPECT_NE(std::find(eventNames.begin(), eventNames.end(), eventName), eventNames.end());
    }

    std::vector<std::string> methodNames = {"MethodCT",
                                            "MethodCT2",
                                            "customSizeMethod1",
                                            "customSizeMethod2",
                                            "customSizeMethod3"};
    EXPECT_EQ(methodNames.size(), methods.size());
    for (auto i = 0U; i < methods.size(); ++i)
    {
        auto& methodConfig = methods[i];
        EXPECT_EQ(methodConfig.id(), i);
        std::string methodName(methodConfig.name()->c_str());
        EXPECT_NE(std::find(methodNames.begin(), methodNames.end(), methodName), methodNames.end());
    }

    std::vector<std::string> fieldNames    = {"customSizeField", "FieldCT"};
    std::vector<std::string> getterNames   = {"customSizeField_getter", "FieldCT_getter"};
    std::vector<std::string> setterNames   = {"customSizeField_setter", "FieldCT_setter"};
    std::vector<std::string> notifierNames = {"customSizeField", "FieldCT"};
    EXPECT_EQ(fieldNames.size(), fields.size());
    for (uint32_t i = 0; i < fields.size(); i++)
    {
        auto& fieldConfig = fields[i];
        std::string fieldName(fieldConfig.name()->c_str());
        EXPECT_NE(std::find(fieldNames.begin(), fieldNames.end(), fieldName), fieldNames.end());

        auto& getter = *fieldConfig.getter();
        ASSERT_TRUE(getter.name());
        // Big even value not to interfere with other methods and setters ids
        EXPECT_EQ(getter.id(), i * 2 + 16384);
        std::string getterName(getter.name()->c_str());
        EXPECT_NE(std::find(getterNames.begin(), getterNames.end(), getterName), getterNames.end());

        auto& setter = *fieldConfig.setter();
        ASSERT_TRUE(setter.name());
        // Big odd value not to interfere with other methods and getters ids
        EXPECT_EQ(setter.id(), i * 2 + 16385);
        std::string setterName(setter.name()->c_str());
        EXPECT_NE(std::find(setterNames.begin(), setterNames.end(), setterName), setterNames.end());

        auto& notifier = *fieldConfig.notifier();
        ASSERT_TRUE(notifier.name());
        // Big value not to interfere with other events ids
        EXPECT_EQ(notifier.id(), i * 2 + 16384);
        std::string notifierName(notifier.name()->c_str());
        EXPECT_NE(std::find(notifierNames.begin(), notifierNames.end(), notifierName), notifierNames.end());
    }
}
} // namespace implicit_config

// clang-format off
/// @page CT_MappingFtl_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// ========= ================================================================================================== ==================================================================================
/// Case      Test Case                                                                                          Expected result
/// ========= ================================================================================================== ==================================================================================
///     1     Check that the Events are generated in a sorted order.                                               The mapping c-style array for events includes sorted elements which are sorted
///                                                                                                                by the events shortname. The ordering is done in ascend order.
///
///     2     Check that the Methods are generated in a sorted order.                                              The mapping c-style array for methods includes sorted elements which are sorted
///                                                                                                                by the methods shortname. The ordering is done in ascend order.
///
///     3     Check that the Fields are generated in a sorted order.                                               The mapping c-style array for fields includes sorted elements which are sorted
///                                                                                                                by the fields shortname. The ordering is done in ascend order.
///
/// ========= ================================================================================================== ==================================================================================
///
/// **Test Steps**
///     1. Copy the names from the c-style array into a vector for the given names. Keep the order.
///     2. Iterator through the given names vector and the expected names vector in parallel.
///     3. Expect that each elements given name is equal to the expected name.
///
/// @endverbatim
/// @}
// clang-format on
//@ID{[SWS_CM_EXT_00201]}
namespace ordering
{
struct TestData
{
    template<typename T>
    TestData(const T& config, const std::vector<std::string>& expectedNames) : expectedNames_(expectedNames)
    {
        for (size_t i = 0; i < config.size(); i++)
        {
            givenNames_.push_back(config[i].name()->c_str());
        }
    }

    std::vector<std::string> givenNames_;
    std::vector<std::string> expectedNames_;
};

class MappingFtl_CT_ParameterizedMappingConfigs : public ::testing::TestWithParam<TestData>
{
};

INSTANTIATE_TEST_CASE_P(
    CheckOrderingOfServiceInterfaceComponents,
    MappingFtl_CT_ParameterizedMappingConfigs,
    ::testing::Values(TestData{*(interface1::GetVerifyEventMethodFieldOrderingServiceIntfCfg().events()),
                               {"aA", "aa123", "aAA", "bA", "z", "Z1"}},
                      TestData{*(interface2::GetVerifyEventMethodFieldOrderingSmallServiceIntfCfg().events()),
                               {"aA", "aa123", "aAA", "bA", "z", "Z1"}},
                      TestData{*(interface1::GetVerifyEventMethodFieldOrderingServiceIntfCfg().methods()),
                               {"cA", "dA", "da123", "E", "e1", "eEA"}},
                      TestData{*(interface2::GetVerifyEventMethodFieldOrderingSmallServiceIntfCfg().methods()),
                               {"cA", "dA", "da123", "E", "e1", "eEA"}},
                      TestData{*(interface1::GetVerifyEventMethodFieldOrderingServiceIntfCfg().fields()),
                               {"ak123", "aPA", "mM", "Mm", "zz", "ZZ1"}},
                      TestData{*(interface2::GetVerifyEventMethodFieldOrderingSmallServiceIntfCfg().fields()),
                               {"ak123", "aPA", "mM", "Mm", "zz", "ZZ1"}}));

TEST_P(MappingFtl_CT_ParameterizedMappingConfigs, CheckOrderingOfServiceInterfaceComponents)
{
    const auto& givenOrdering    = GetParam().givenNames_;
    const auto& expectedOrdering = GetParam().expectedNames_;

    for (auto given = givenOrdering.begin(), expected = expectedOrdering.begin();
         given != givenOrdering.end() && expected != expectedOrdering.end();
         ++given, ++expected)
    {
        EXPECT_EQ(*given, *expected);
    }
}

} // namespace ordering
} // namespace testing
} // namespace templates
} // namespace com
