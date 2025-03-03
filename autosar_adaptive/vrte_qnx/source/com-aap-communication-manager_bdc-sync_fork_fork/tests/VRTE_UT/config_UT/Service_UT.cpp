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

#include "Config.hpp"

// Unit Under Test
#include "config/Service.hpp"

// Other includes
#include "gtest/gtest.h"

namespace com
{
namespace config
{
namespace testing
{
// Force CTC to save the execution counters before killing the forked process by googletest
extern "C" void abort_handler(int signo)
{
    (void)signo;
#ifdef __CTC__
    _Pragma("CTC APPEND");
#endif
}

/// @defgroup Service_UT_Test
/// @verbatim embed:rst:leading-slashes
/// .. test_spec:: Service_UT
///     :id: TS_UT_SERVICE
///     :status: accepted
///     :tests:
///     :tags: test_interface
///
///      **Test Scope**
///
///          This unit test verifies the functionalities of the Service header.
///
///      **Test Design**
///
///          Call various member functions.
///
///     .. doxygengroup:: Service_UT_Test_Cases
///         :project: VRTE
/// @endverbatim
class Service_UT : public ::testing::Test
{
public:
    Service_UT()
    {
        commonExpects();
    }

    void SetUp() override
    {
        signal(SIGABRT, &abort_handler);
    }
};

/// @addtogroup Service_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Check GetProvidedInstance()**
///
/// **Test Steps**
///
///  1. Call the function with different instance identifiers.
///  2. Check if it returns a valid instance.
///  3. In case of valid instance, check its service id.
///
/// **Expected Result**
///
///  Configured instance gets returned for valid identifiers.
///
/// @endverbatim
TEST_F(Service_UT, GetProvidedInstance)
{
    // Implicit
    {
        ara::com::InstanceIdentifier id{"implicit:1"};
        auto instance = Service::GetProvidedInstance(id, providedImplicitServiceInstance);
        EXPECT_EQ(static_cast<config::VariantIndex>(instance.index()), config::VariantIndex::kImplicit);
        ASSERT_TRUE(Service::isValid(instance));
        EXPECT_EQ(Service::GetServiceIdentifier(instance), 11U);
    }

    // Ipc
    {
        ara::com::InstanceIdentifier id{"ipc:1"};
        auto instance = Service::GetProvidedInstance(id, providedImplicitServiceInstance);
        EXPECT_EQ(static_cast<config::VariantIndex>(instance.index()), config::VariantIndex::kIpc);
        ASSERT_TRUE(Service::isValid(instance));
        EXPECT_EQ(Service::GetServiceIdentifier(instance), 1U);
    }

    // Ipc - service id not ok
    {
        ara::com::InstanceIdentifier id{"ipc:1:2"};
        auto instance = Service::GetProvidedInstance(id, providedImplicitServiceInstance);
        EXPECT_EQ(static_cast<config::VariantIndex>(instance.index()), config::VariantIndex::kIpc);
        EXPECT_FALSE(Service::isValid(instance));
    }

    // Someip
    {
        ara::com::InstanceIdentifier id{"someip:2:10"};
        auto instance = Service::GetProvidedInstance(id, providedImplicitServiceInstance);
        EXPECT_EQ(static_cast<config::VariantIndex>(instance.index()), config::VariantIndex::kSomeip);
        ASSERT_TRUE(Service::isValid(instance));
        EXPECT_EQ(Service::GetServiceIdentifier(instance), 10U);
    }

    // Someip - instance id not ok
    {
        ara::com::InstanceIdentifier id{"someip:1:10"};
        auto instance = Service::GetProvidedInstance(id, providedImplicitServiceInstance);
        EXPECT_EQ(static_cast<config::VariantIndex>(instance.index()), config::VariantIndex::kSomeip);
        EXPECT_FALSE(Service::isValid(instance));
    }

    // Reserved
    {
        ara::com::InstanceIdentifier id{"1337"};
        id.deploymentType_ = DeploymentType::RESERVED;
        EXPECT_DEATH(Service::GetProvidedInstance(id, providedImplicitServiceInstance),
                     "Local failure has been detected by the network binding.");
    }

    // Default
    {
        ara::com::InstanceIdentifier id{"1337"};
        id.deploymentType_ = static_cast<DeploymentType>(100U);
        EXPECT_DEATH(Service::GetProvidedInstance(id, providedImplicitServiceInstance),
                     "Local failure has been detected by the network binding.");
        ProvidedInstance instance;
        EXPECT_FALSE(Service::isValid(instance));
        EXPECT_EQ(Service::GetServiceIdentifier(instance), 0UL);
    }
}

/// @addtogroup Service_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Check GetRequiredInstance()**
///
/// **Test Steps**
///
///  Call the function with different instance identifiers and check if it returns a valid instance.
///
/// **Expected Result**
///
///  Configured instance gets returned for valid identifiers.
///
/// @endverbatim
TEST_F(Service_UT, GetRequiredInstance)
{
    // Implicit
    {
        ara::com::InstanceIdentifier id{"implicit:1"};
        auto instance = Service::GetRequiredInstance(id, requiredImplicitServiceInstance);
        EXPECT_EQ(static_cast<config::VariantIndex>(instance.index()), config::VariantIndex::kImplicit);
        EXPECT_TRUE(Service::isValid(instance));
    }

    // Ipc
    {
        ara::com::InstanceIdentifier id{"ipc:1"};
        auto instance = Service::GetRequiredInstance(id, requiredImplicitServiceInstance);
        EXPECT_EQ(static_cast<config::VariantIndex>(instance.index()), config::VariantIndex::kIpc);
        EXPECT_TRUE(Service::isValid(instance));
    }

    // Ipc - service id not ok
    {
        ara::com::InstanceIdentifier id{"ipc:1:2"};
        auto instance = Service::GetRequiredInstance(id, requiredImplicitServiceInstance);
        EXPECT_EQ(static_cast<config::VariantIndex>(instance.index()), config::VariantIndex::kIpc);
        EXPECT_FALSE(Service::isValid(instance));
    }

    // Someip
    {
        ara::com::InstanceIdentifier id{"someip:2:10"};
        auto instance = Service::GetRequiredInstance(id, requiredImplicitServiceInstance);
        EXPECT_EQ(static_cast<config::VariantIndex>(instance.index()), config::VariantIndex::kSomeip);
        EXPECT_TRUE(Service::isValid(instance));
    }

    // Someip - no instances
    {
        ara::com::InstanceIdentifier id{"someip:2:10"};
        EXPECT_CALL(*clientFlatConfig->comFb, requiredSomeipInstances).Times(AnyNumber()).WillRepeatedly(Return(nullptr));
        auto instance = Service::GetRequiredInstance(id, requiredImplicitServiceInstance);
        EXPECT_EQ(static_cast<config::VariantIndex>(instance.index()), config::VariantIndex::kSomeip);
        EXPECT_FALSE(Service::isValid(instance));
    }

    // Reserved
    {
        ara::com::InstanceIdentifier id{"1337"};
        id.deploymentType_ = DeploymentType::RESERVED;
        EXPECT_DEATH(Service::GetRequiredInstance(id, requiredImplicitServiceInstance),
                     "Local failure has been detected by the network binding.");
    }

    // Default
    {
        ara::com::InstanceIdentifier id{"1337"};
        id.deploymentType_ = static_cast<DeploymentType>(100U);
        EXPECT_DEATH(Service::GetRequiredInstance(id, requiredImplicitServiceInstance),
                     "Local failure has been detected by the network binding.");
        RequiredInstance instance;
        EXPECT_FALSE(Service::isValid(instance));
    }
}

/// @addtogroup Service_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Check get service elements**
///
/// **Test Steps**
///
///  Call the GetEvent(), GetMethod(), and GetField() functions with different inputs.
///
/// **Expected Result**
///
///  Valid element gets returned in case of matching name.
///
/// @endverbatim
TEST_F(Service_UT, GetElements)
{
    std::string maxName(128, 'n');

    // GetEvent
    EXPECT_NE(Service::GetEvent<someip::Event>(&someipEvents, "MyEvent"), nullptr);

    // GetEvent nok name
    EXPECT_DEATH(Service::GetEvent<someip::Event>(&someipEvents, "NotMyEvent"),
                 "Configuration for event 'NotMyEvent' is missing");

    // GetEvent nok name, max name length
    EXPECT_DEATH(Service::GetEvent<someip::Event>(&someipEvents, maxName.c_str()),
                 "Configuration for event '" + maxName + "' is missing");

    // GetMethod
    EXPECT_NE(Service::GetMethod<someip::Method>(&someipMethods, "MyMethod"), nullptr);

    // GetMethod nok name
    EXPECT_DEATH(Service::GetMethod<someip::Method>(&someipMethods, "Easter egg"),
                 "Configuration for method 'Easter egg' is missing");

    // GetMethod nok name, max name length
    EXPECT_DEATH(Service::GetMethod<someip::Method>(&someipMethods, maxName.c_str()),
                 "Configuration for method '" + maxName + "' is missing");

    // GetField
    EXPECT_NE(Service::GetField<someip::Field>(&someipFields, "MyField"), nullptr);

    // GetField nok name
    EXPECT_DEATH(Service::GetField<someip::Field>(&someipFields, "NotMyField"),
                 "Configuration for field 'NotMyField' is missing");

    // GetField nok name, max name length
    EXPECT_DEATH(Service::GetField<someip::Field>(&someipFields, maxName.c_str()),
                 "Configuration for field '" + maxName + "' is missing");
}

/// @addtogroup Service_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Check HasE2EMethods()**
///
/// **Test Steps**
///
///  Call the function with different ProvidedInstance.
///
/// **Expected Result**
///
///  Returns true only in case of someip instance with methodProtectionProps.
///
/// @endverbatim
TEST_F(Service_UT, HasE2EMethods)
{
    // Implicit
    {
        ProvidedInstance providedImplicitInstance;
        providedImplicitInstance.emplace<const implicit::ProvidedServiceInstance*>(&providedImplicitServiceInstance);
        EXPECT_FALSE(Service::HasE2EMethods(providedImplicitInstance));
    }

    // Ipc
    {
        ProvidedInstance providedIpcInstance;
        providedIpcInstance.emplace<const ipc::ProvidedServiceInstance*>(providedIpcServiceInstances[0]);
        EXPECT_FALSE(Service::HasE2EMethods(providedIpcInstance));
    }

    // Someip
    {
        ProvidedInstance providedSomeipInstance;
        providedSomeipInstance.emplace<const someip::ProvidedServiceInstance*>(providedSomeipServiceInstances[0]);
        methodProtectionProps.resize(1);
        EXPECT_TRUE(Service::HasE2EMethods(providedSomeipInstance));
    }

    // Someip - size 0 of methodProtectionProps
    {
        ProvidedInstance providedSomeipInstance;
        providedSomeipInstance.emplace<const someip::ProvidedServiceInstance*>(providedSomeipServiceInstances[0]);
        methodProtectionProps.resize(0);
        EXPECT_FALSE(Service::HasE2EMethods(providedSomeipInstance));
    }

    // Someip - no methodProtectionProps
    {
        ProvidedInstance providedSomeipInstance;
        providedSomeipInstance.emplace<const someip::ProvidedServiceInstance*>(providedSomeipServiceInstances[0]);
        EXPECT_CALL(*providedSomeipServiceInstances[0], methodProtectionProps)
            .Times(AnyNumber())
            .WillRepeatedly(Return(nullptr));
        EXPECT_FALSE(Service::HasE2EMethods(providedSomeipInstance));
    }

    // Default
    {
        ProvidedInstance providedInstance;
        EXPECT_FALSE(Service::HasE2EMethods(providedInstance));
    }
}

/// @addtogroup Service_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Check checkNullPtr()**
///
/// **Test Steps**
///
///  Call the function checkNullPtr with dummy smart pointers to check the nullptr validations.
///
/// **Expected Result**
///
///  Returns false if a nullptr is passed, true otherwise.
///
/// @endverbatim
TEST_F(Service_UT, checkNullPtr)
{
    // dummy value to be checked whether its a nullptr
    struct Dummy
    {
        int a = 0;
    } dummyStruct;
    // dummy pointers
    Dummy* instance   = nullptr;
    Dummy** instance2 = nullptr;

    // instance parameter == nullptr
    ASSERT_FALSE(Service::checkNullPtr(instance2));

    instance2 = &instance;
    // instance parameter != nullptr && *instance parameter == nullptr
    ASSERT_FALSE(Service::checkNullPtr(instance2));

    // instance parameter != nullptr && *instance parameter != nullptr
    instance = &dummyStruct;
    ASSERT_TRUE(Service::checkNullPtr(instance2));
}

} // namespace testing
} // namespace config
} // namespace com
