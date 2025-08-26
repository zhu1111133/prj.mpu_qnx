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

// Common header for all service_deployment tests
#include "Common.hpp"

// Unit Under Test
#include "service_deployment/ProxyFactory.hpp"

namespace com
{
namespace testing
{
using namespace ::testing;
using namespace ara::com;
using namespace com::service_deployment;
using namespace com::config;

/// @defgroup ProxyFactoryImplicit_UT_Tests
/// @verbatim embed:rst:leading-slashes
/// .. test_spec:: ProxyFactoryImplicit_UT
///     :id: TS_UT_PROXYFACTORYIMPLICIT
///     :status: accepted
///     :tests:
///     :tags: test_interface
///
///      **Test Scope**
///
///          These unit test cases verify the functionalities of the
///          ProxyFactory class with IMPLICIT network binding.
///
///      **Test Design**
///
///          Create an instance with IMPLICIT network binding and execute the various
///          member functions.
///
///          .. doxygengroup:: ProxyFactoryImplicit_UT_Test_Cases
///              :project: VRTE
/// @endverbatim
struct ProxyFactoryImplicit_UT : public Test
{
    using TestFactory      = ProxyFactory<NetworkBindingEnum::IMPLICIT>;
    using SampleType       = uint8_t;
    using MethodOutputType = uint16_t;
    using MethodInputType  = uint32_t;
    using SamplePointer    = SamplePtr<const SampleType>;
    template<int N, typename... Types>
    using ASC = com::serializer::ArgumentSerializerCarrier<N, Types...>;

    ProxyFactoryImplicit_UT()
    {
        commonExpects();
        EXPECT_CALL(pipc::sd::Runtime::GetInstance(), getProcessId).WillRepeatedly(Return("/dummy"));

        factory = std::make_unique<TestFactory>(requiredImplicitServiceInstance);

        MockGetS2SEventDeserializer<SampleType> = &getS2SEventDeserializer;
        com::e2e::mock::MockE2EFactory          = &e2eFactory;
    }

    /** @brief Mocked function for getS2SEventSerializer. */
    Mock_GetS2SEventDeserializer<SampleType> getS2SEventDeserializer;
    /** @brief Unit Under Test. */
    std::unique_ptr<TestFactory> factory;
};

/// @addtogroup ProxyFactoryImplicit_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Create a single event**
///
/// **Test Steps**
///
///  1. Call createObject() with a new event without serialization.
///
/// **Expected Result**
///
///  1. The implementation pointer of the event was set.
///
/// @endverbatim
TEST_F(ProxyFactoryImplicit_UT, createEvent)
{
    ProxyEvent<SampleType> event;
    UniquePtr<serializer::IDeserializer<SampleType>> deserializer{};

    ASSERT_EQ(event.pImpl.get(), nullptr);
    EXPECT_CALL(e2eFactory,
                getEventE2EChecker_(An<const config::implicit::RequiredServiceInstance&>(),
                                    An<const com::config::implicit::Event&>()));
    factory->createObject(event,
                          "MyEvent",
                          std::move(deserializer),
                          std::function<UniquePtr<IS2SDeserializer<SampleType>>(InstanceId)>(
                              GetS2SEventDeserializer<SampleType>));
    ASSERT_NE(event.pImpl.get(), nullptr);
}

/// @addtogroup ProxyFactoryImplicit_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Create a single serialized event**
///
/// **Test Steps**
///
///  1. Call createObject() with a new event with serialization.
///
/// **Expected Result**
///
///  1. The implementation pointer of the event was set.
///
/// @endverbatim
TEST_F(ProxyFactoryImplicit_UT, createEvent_Serialized)
{
    ProxyEvent<SampleType> event;
    UniquePtr<serializer::IDeserializer<SampleType>> deserializer{};

    ASSERT_EQ(event.pImpl.get(), nullptr);
    EXPECT_CALL(e2eFactory,
                getEventE2EChecker_(An<const config::implicit::RequiredServiceInstance&>(),
                                    An<const com::config::implicit::Event&>()));
    factory->createObject(event,
                          "MyEventSerialized",
                          std::move(deserializer),
                          std::function<UniquePtr<IS2SDeserializer<SampleType>>(InstanceId)>(
                              GetS2SEventDeserializer<SampleType>));
    ASSERT_NE(event.pImpl.get(), nullptr);
}

/// @addtogroup ProxyFactoryImplicit_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Create a single method**
///
/// **Test Steps**
///
///  1. Call createObject() with a method.
///
/// **Expected Result**
///
///  1. getMethodE2EProtector() was called.
///  2. getMethodE2EChecker() was called.
///  3. The implementation pointer of the method was set.
///
/// @endverbatim
TEST_F(ProxyFactoryImplicit_UT, createMethod)
{
    UniquePtr<serializer::IDeserializer<MethodOutputType>> outputDeserializer{};
    UniquePtr<ASC<1U, MethodInputType>> asc{};
    ProxyMethod<MethodOutputType, MethodInputType> method;

    ASSERT_EQ(method.pImpl.get(), nullptr);
    EXPECT_CALL(e2eFactory,
                getMethodE2EProtector_(An<const config::implicit::RequiredServiceInstance&>(),
                                       An<const com::config::implicit::Method&>()));
    EXPECT_CALL(e2eFactory,
                getMethodE2EChecker_(An<const config::implicit::RequiredServiceInstance&>(),
                                     An<const com::config::implicit::Method&>()));
    factory->createObject(method, "MyMethod", std::move(asc), std::move(outputDeserializer), nullptr);
    ASSERT_NE(method.pImpl.get(), nullptr);
}

/// @addtogroup ProxyFactoryImplicit_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Create a single method with void input**
///
/// **Test Steps**
///
///  1. Call createObject() with a method without input.
///
/// **Expected Result**
///
///  1. getMethodE2EProtector() was called.
///  2. getMethodE2EChecker() was called.
///  3. The implementation pointer of the method was set.
///
/// @endverbatim
TEST_F(ProxyFactoryImplicit_UT, createMethodWithoutInput)
{
    UniquePtr<serializer::IDeserializer<MethodOutputType>> outputDeserializer{};
    ProxyMethod<MethodOutputType> method;

    ASSERT_EQ(method.pImpl.get(), nullptr);
    EXPECT_CALL(e2eFactory,
                getMethodE2EProtector_(An<const config::implicit::RequiredServiceInstance&>(),
                                       An<const com::config::implicit::Method&>()));
    EXPECT_CALL(e2eFactory,
                getMethodE2EChecker_(An<const config::implicit::RequiredServiceInstance&>(),
                                     An<const com::config::implicit::Method&>()));
    factory->createObject(method, "MyMethod", std::move(outputDeserializer), nullptr);
    ASSERT_NE(method.pImpl.get(), nullptr);
}

/// @addtogroup ProxyFactoryImplicit_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Create a single serialized fire & forget method**
///
/// **Test Steps**
///
///  1. Call createObject() with a fire and forget method.
///
/// **Expected Result**
///
///  1. getMethodE2EProtector() was called.
///  2. The implementation pointer of the method was set.
///
/// @endverbatim
TEST_F(ProxyFactoryImplicit_UT, createMethodFireForget)
{
    UniquePtr<ASC<1U, MethodInputType>> asc{};
    ProxyMethodFireForget<MethodInputType> methodFireForget;

    ASSERT_EQ(methodFireForget.pImpl.get(), nullptr);
    EXPECT_CALL(e2eFactory,
                getMethodE2EProtector_(An<const config::implicit::RequiredServiceInstance&>(),
                                       An<const com::config::implicit::Method&>()));
    factory->createObject(methodFireForget, "MyMethodFireForget", std::move(asc));
    ASSERT_NE(methodFireForget.pImpl.get(), nullptr);
}

/// @addtogroup ProxyFactoryImplicit_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Create a single serialized fire & forget method with void
/// input**
///
/// **Test Steps**
///
///  1. Call createObject() with a fire and forget method without input.
///
/// **Expected Result**
///
///  1. getMethodE2EProtector() was called.
///  2. The implementation pointer of the method was set.
///
/// @endverbatim
TEST_F(ProxyFactoryImplicit_UT, createMethodFireForgetWithoutInput)
{
    ProxyMethodFireForget<> methodFireForget;

    ASSERT_EQ(methodFireForget.pImpl.get(), nullptr);
    EXPECT_CALL(e2eFactory,
                getMethodE2EProtector_(An<const config::implicit::RequiredServiceInstance&>(),
                                       An<const com::config::implicit::Method&>()));
    factory->createObject(methodFireForget, "MyMethodFireForget");
    ASSERT_NE(methodFireForget.pImpl.get(), nullptr);
}

/// @addtogroup ProxyFactoryImplicit_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Create a single field with all items configured**
///
/// **Test Steps**
///
///  1. Call createObject() with a field.
///
/// **Expected Result**
///
///  1. getEventE2EChecker() was called.
///  2. getMethodE2EProtector() was called twice.
///  3. getMethodE2EChecker() was called twice.
///  4. The implementation pointer of the field was set.
///
/// @endverbatim
TEST_F(ProxyFactoryImplicit_UT, createField_AllConfigured)
{
    ProxyField<SampleType> field;
    UniquePtr<serializer::IDeserializer<SampleType>> eventDeserializer;
    UniquePtr<serializer::IDeserializer<SampleType>> getterOutputDeserializer;
    UniquePtr<serializer::IDeserializer<SampleType>> setterOutputDeserializer;
    UniquePtr<ASC<1U, SampleType>> setterAsc;

    ASSERT_EQ(field.pImpl.get(), nullptr);
    EXPECT_CALL(e2eFactory,
                getEventE2EChecker_(An<const config::implicit::RequiredServiceInstance&>(),
                                    An<const com::config::implicit::Event&>()));
    EXPECT_CALL(e2eFactory,
                getMethodE2EProtector_(An<const config::implicit::RequiredServiceInstance&>(),
                                       An<const com::config::implicit::Method&>()))
        .Times(2);
    EXPECT_CALL(e2eFactory,
                getMethodE2EChecker_(An<const config::implicit::RequiredServiceInstance&>(),
                                     An<const com::config::implicit::Method&>()))
        .Times(2);
    factory->createObject(field,
                          "MyField",
                          std::move(eventDeserializer),
                          std::move(getterOutputDeserializer),
                          std::move(setterOutputDeserializer),
                          std::move(setterAsc));
    ASSERT_NE(field.pImpl.get(), nullptr);
}

/// @addtogroup ProxyFactoryImplicit_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Create a single field with no items configured**
///
/// **Test Steps**
///
///  1. Call createObject() with a field without configured items.
///
/// **Expected Result**
///
///  1. getEventE2EChecker() was never called.
///  2. getMethodE2EProtector() was never called.
///  3. getMethodE2EChecker() was never called.
///  4. The implementation pointer of the field was set.
///
/// @endverbatim
TEST_F(ProxyFactoryImplicit_UT, createField_NoneConfigured)
{
    ProxyField<SampleType> field;
    UniquePtr<serializer::IDeserializer<SampleType>> eventDeserializer;
    UniquePtr<serializer::IDeserializer<SampleType>> getterOutputDeserializer;
    UniquePtr<serializer::IDeserializer<SampleType>> setterOutputDeserializer;
    UniquePtr<ASC<1U, SampleType>> setterAsc;

    ASSERT_EQ(field.pImpl.get(), nullptr);
    EXPECT_CALL(e2eFactory,
                getEventE2EChecker_(An<const config::implicit::RequiredServiceInstance&>(),
                                    An<const com::config::implicit::Event&>()))
        .Times(0);
    EXPECT_CALL(e2eFactory,
                getMethodE2EProtector_(An<const config::implicit::RequiredServiceInstance&>(),
                                       An<const com::config::implicit::Method&>()))
        .Times(0);
    EXPECT_CALL(e2eFactory,
                getMethodE2EChecker_(An<const config::implicit::RequiredServiceInstance&>(),
                                     An<const com::config::implicit::Method&>()))
        .Times(0);
    factory->createObject(field,
                          "MyFieldNone",
                          std::move(eventDeserializer),
                          std::move(getterOutputDeserializer),
                          std::move(setterOutputDeserializer),
                          std::move(setterAsc));
    ASSERT_NE(field.pImpl.get(), nullptr);
}

} // namespace testing
} // namespace com
