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
#include "service_deployment/SkeletonFactory.hpp"

namespace com
{
namespace testing
{
using namespace ::testing;
using namespace ara::com;
using namespace com::service_deployment;
using namespace com::config;
using namespace com::serializer;

/// @defgroup SkeletonFactorySomeIp_UT_Tests
/// @verbatim embed:rst:leading-slashes
/// .. test_spec:: SkeletonFactorySomeIp_UT
///     :id: TS_UT_SKELETONFACTORYSOMEIP
///     :status: accepted
///     :tests:
///     :tags: test_interface
///
///      **Test Scope**
///
///          These unit test cases verify the functionalities of the
///          SkeletonFactory class with SomeIp network binding.
///
///      **Test Design**
///
///          Create an instance with SomeIp network binding and execute the
///          various member functions.
///
///          .. doxygengroup:: SkeletonFactorySomeIp_UT_Test_Cases
///              :project: VRTE
/// @endverbatim
struct SkeletonFactorySomeIp_UT : public Test
{
    using TestFactory      = SkeletonFactory<NetworkBindingEnum::SOME_IP>;
    using SampleType       = uint8_t;
    using MethodOutputType = uint16_t;
    using MethodInputType  = uint32_t;
    using SamplePointer    = SamplePtr<const SampleType>;
    template<int N, typename... Types>
    using ADC = com::serializer::ArgumentDeserializerCarrier<N, Types...>;

    SkeletonFactorySomeIp_UT()
    {
        commonExpects();
        EXPECT_CALL(pipc::sd::Runtime::GetInstance(), getProcessId).WillRepeatedly(Return("/dummy"));

        factory = std::make_unique<TestFactory>(providedSomeipServiceInstance);

        MockGetS2SEventSerializer<SampleType> = &getS2SEventSerializer;
        com::e2e::mock::MockE2EFactory        = &e2eFactory;
        com::s2s::mock::MockS2SE2EFactory     = &s2se2eFactory;
        com::s2s::mock::MockS2SValidation     = &s2sValidation;
    }

    /** @brief Limit of the methods for the capacity calculation of the command queue. */
    static constexpr size_t Methods{100};
    /** @brief Mocked function for getS2SEventSerializer. */
    Mock_GetS2SEventSerializer<SampleType> getS2SEventSerializer;
    /** @brief Stubbed methodQueue. */
    binding::MethodQueue<Methods> methodQueue{MethodCallProcessingMode::kEvent};

    /** @brief Unit Under Test. */
    std::unique_ptr<TestFactory> factory;
};

/// @addtogroup SkeletonFactorySomeIp_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Create a single event**
///
/// **Test Steps**
///
///  1. Call createObject() with a new event.
///
/// **Expected Result**
///
///  1. getEventE2EProtector() was called.
///  2. The implementation pointer of the field was set.
///
/// @endverbatim
TEST_F(SkeletonFactorySomeIp_UT, createEvent)
{
    SkeletonEvent<SampleType> event;
    UniquePtr<ISerializer<SampleType>> serializer;

    ASSERT_EQ(event.pImpl.get(), nullptr);
    EXPECT_CALL(getS2SEventSerializer, Call).Times(0);
    EXPECT_CALL(e2eFactory,
                getEventE2EProtector_(An<const config::someip::ProvidedServiceInstance&>(),
                                      An<const com::config::someip::Event&>()));
    factory->createObject(event,
                          "MyEvent",
                          std::move(serializer),
                          std::function<UniquePtr<IS2SSerializer<SampleType>>(InstanceId)>(
                              GetS2SEventSerializer<SampleType>));
    ASSERT_NE(event.pImpl.get(), nullptr);
}

/// @addtogroup SkeletonFactorySomeIp_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Create a single S2S event**
///
/// **Test Steps**
///
///  1. Call createObject() with a new S2S event.
///
/// **Expected Result**
///
///  1. getS2SEventDeserializer() was called.
///  2. getAndValidateEventConfig() was called.
///  3. getProtectors() was called.
///  4. The implementation pointer of the field was set.
///
/// @endverbatim
TEST_F(SkeletonFactorySomeIp_UT, createS2SEvent)
{
    SkeletonEvent<SampleType> event;
    UniquePtr<serializer::ISerializer<SampleType>> serializer{};

    ASSERT_EQ(event.pImpl.get(), nullptr);
    EXPECT_CALL(getS2SEventSerializer, Call);
    EXPECT_CALL(e2eFactory,
                getEventE2EProtector_(An<const config::someip::ProvidedServiceInstance&>(),
                                      An<const com::config::someip::Event&>()))
        .Times(0);
    EXPECT_CALL(s2sValidation, getAndValidateEventConfig);
    EXPECT_CALL(s2se2eFactory, getProtectors);
    factory->createObject(event,
                          "MyS2SEvent",
                          std::move(serializer),
                          std::function<UniquePtr<IS2SSerializer<SampleType>>(InstanceId)>(
                              GetS2SEventSerializer<SampleType>));
    ASSERT_NE(event.pImpl.get(), nullptr);
}

/// @addtogroup SkeletonFactorySomeIp_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Create a single method**
///
/// **Test Steps**
///
///  1. Call createObject() with a new method.
///
/// **Expected Result**
///
///  1. getMethodE2EProtector() was called.
///  2. getMethodE2EChecker() was called.
///  3. The implementation pointer of the method was set.
///
/// @endverbatim
TEST_F(SkeletonFactorySomeIp_UT, createMethod)
{
    SkeletonMethod<MethodOutputType, MethodInputType> method;
    UniquePtr<ADC<1U, MethodInputType>> argDeserializers;
    UniquePtr<ISerializer<MethodOutputType>> outputSerializer;
    // std::function<void(const ara::core::ErrorCode&)> func;

    ASSERT_EQ(method.pImpl.get(), nullptr);
    EXPECT_CALL(e2eFactory,
                getMethodE2EProtector_(An<const config::someip::ProvidedServiceInstance&>(),
                                       An<const com::config::someip::Method&>()));
    EXPECT_CALL(e2eFactory,
                getMethodE2EChecker_(An<const config::someip::ProvidedServiceInstance&>(),
                                     An<const com::config::someip::Method&>()));
    factory->createObject(method,
                          "MyMethod",
                          methodQueue,
                          std::move(argDeserializers),
                          std::move(outputSerializer),
                          nullptr);
    ASSERT_NE(method.pImpl.get(), nullptr);
}

/// @addtogroup SkeletonFactorySomeIp_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Create a single method with void input**
///
/// **Test Steps**
///
///  1. Call createObject() with a new method without input.
///
/// **Expected Result**
///
///  1. getMethodE2EChecker() was called.
///  2. getMethodE2EProtector() was called.
///  3. The implementation pointer of the method was set.
///
/// @endverbatim
TEST_F(SkeletonFactorySomeIp_UT, createMethodWithoutInput)
{
    SkeletonMethod<MethodOutputType> method;
    UniquePtr<ISerializer<MethodOutputType>> outputSerializer;
    // std::function<void(const ara::core::ErrorCode&)> func;

    ASSERT_EQ(method.pImpl.get(), nullptr);
    EXPECT_CALL(e2eFactory,
                getMethodE2EProtector_(An<const config::someip::ProvidedServiceInstance&>(),
                                       An<const com::config::someip::Method&>()));
    EXPECT_CALL(e2eFactory,
                getMethodE2EChecker_(An<const config::someip::ProvidedServiceInstance&>(),
                                     An<const com::config::someip::Method&>()));
    factory->createObject(method, "MyMethod", methodQueue, std::move(outputSerializer), nullptr);
    ASSERT_NE(method.pImpl.get(), nullptr);
}

/// @addtogroup SkeletonFactorySomeIp_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Create a single fire & forget method**
///
/// **Test Steps**
///
///  1. Call createObject() with a new fire and forget method.
///
/// **Expected Result**
///
///  1. getMethodE2EChecker() was called.
///  2. The implementation pointer of the method was set.
///
/// @endverbatim
TEST_F(SkeletonFactorySomeIp_UT, createMethodFireForget)
{
    SkeletonMethodFireForget<MethodInputType> methodFireForget;
    UniquePtr<ADC<1U, MethodInputType>> argDeserializers;

    ASSERT_EQ(methodFireForget.pImpl.get(), nullptr);
    EXPECT_CALL(e2eFactory,
                getMethodE2EChecker_(An<const config::someip::ProvidedServiceInstance&>(),
                                     An<const com::config::someip::Method&>()));
    factory->createObject(methodFireForget, "MyMethodFireForget", methodQueue, std::move(argDeserializers));
    ASSERT_NE(methodFireForget.pImpl.get(), nullptr);
}

/// @addtogroup SkeletonFactorySomeIp_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Create a single fire & forget method with void input**
///
/// **Test Steps**
///
///  1. Call createObject() with a new fire and forget method without input.
///
/// **Expected Result**
///
///  1. getMethodE2EChecker() was called.
///  2. The implementation pointer of the method was set.
///
/// @endverbatim
TEST_F(SkeletonFactorySomeIp_UT, createMethodFireForgetWithoutInput)
{
    SkeletonMethodFireForget<> methodFireForget;

    ASSERT_EQ(methodFireForget.pImpl.get(), nullptr);
    EXPECT_CALL(e2eFactory,
                getMethodE2EChecker_(An<const config::someip::ProvidedServiceInstance&>(),
                                     An<const com::config::someip::Method&>()));
    factory->createObject(methodFireForget, "MyMethodFireForget", methodQueue);
    ASSERT_NE(methodFireForget.pImpl.get(), nullptr);
}

/// @addtogroup SkeletonFactorySomeIp_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Create a single field with all items configured**
///
/// **Test Steps**
///
///  1. Call createObject() with a new field.
///
/// **Expected Result**
///
///  1. getEventE2EProtector() was called.
///  2. getMethodE2EProtector() was called twice.
///  3. getMethodE2EChecker() was called twice.
///  4. The implementation pointer of the method was set.
///
/// @endverbatim
TEST_F(SkeletonFactorySomeIp_UT, createField_AllConfigured)
{
    SkeletonField<SampleType> field;
    UniquePtr<serializer::ISerializer<SampleType>> eventSerializer;
    UniquePtr<serializer::ISerializer<SampleType>> getterOutputSerializer;
    UniquePtr<serializer::ISerializer<SampleType>> setterOutputSerializer;
    UniquePtr<ADC<1U, SampleType>> setterAdc;

    ASSERT_EQ(field.pImpl.get(), nullptr);
    EXPECT_CALL(e2eFactory,
                getEventE2EProtector_(An<const config::someip::ProvidedServiceInstance&>(),
                                      An<const com::config::someip::Event&>()));
    EXPECT_CALL(e2eFactory,
                getMethodE2EProtector_(An<const config::someip::ProvidedServiceInstance&>(),
                                       An<const com::config::someip::Method&>()))
        .Times(2);
    EXPECT_CALL(e2eFactory,
                getMethodE2EChecker_(An<const config::someip::ProvidedServiceInstance&>(),
                                     An<const com::config::someip::Method&>()))
        .Times(2);
    factory->createObject(field,
                          "MyField",
                          std::move(eventSerializer),
                          std::move(getterOutputSerializer),
                          std::move(setterOutputSerializer),
                          std::move(setterAdc),
                          methodQueue);
    ASSERT_NE(field.pImpl.get(), nullptr);
}

/// @addtogroup SkeletonFactorySomeIp_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Create a single field with no items configured**
///
/// **Test Steps**
///
///  1. Call createObject() with a new field without configured items.
///
/// **Expected Result**
///
///  1. getEventE2EChecker() was not called.
///  2. getMethodE2EProtector() was not called.
///  3. getMethodE2EChecker() was not called.
///  4. The implementation pointer of the method was set.
///
/// @endverbatim
TEST_F(SkeletonFactorySomeIp_UT, createField_NoneConfigured)
{
    SkeletonField<SampleType> field;
    UniquePtr<serializer::ISerializer<SampleType>> eventSerializer;
    UniquePtr<serializer::ISerializer<SampleType>> getterOutputSerializer;
    UniquePtr<serializer::ISerializer<SampleType>> setterOutputSerializer;
    UniquePtr<ADC<1U, SampleType>> setterAdc;

    ASSERT_EQ(field.pImpl.get(), nullptr);
    EXPECT_CALL(e2eFactory,
                getEventE2EChecker_(An<const config::someip::ProvidedServiceInstance&>(),
                                    An<const com::config::someip::Event&>()))
        .Times(0);
    EXPECT_CALL(e2eFactory,
                getMethodE2EProtector_(An<const config::someip::ProvidedServiceInstance&>(),
                                       An<const com::config::someip::Method&>()))
        .Times(0);
    EXPECT_CALL(e2eFactory,
                getMethodE2EChecker_(An<const config::someip::ProvidedServiceInstance&>(),
                                     An<const com::config::someip::Method&>()))
        .Times(0);
    factory->createObject(field,
                          "MyFieldNone",
                          std::move(eventSerializer),
                          std::move(getterOutputSerializer),
                          std::move(setterOutputSerializer),
                          std::move(setterAdc),
                          methodQueue);
    ASSERT_NE(field.pImpl.get(), nullptr);
}

/// @addtogroup SkeletonFactorySomeIp_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Create a single field with just a configured notifier**
///
/// **Test Steps**
///
///  1. Call createObject() with a new field with a configured notifier.
///
/// **Expected Result**
///
///  1. getEventE2EProtector() was called.
///  2. The implementation pointer of the method was set.
///
/// @endverbatim
TEST_F(SkeletonFactorySomeIp_UT, createField_justNotifier_allConfigured)
{
    SkeletonField<SampleType> field;
    UniquePtr<serializer::ISerializer<SampleType>> eventSerializer;

    ASSERT_EQ(field.pImpl.get(), nullptr);
    EXPECT_CALL(e2eFactory,
                getEventE2EProtector_(An<const config::someip::ProvidedServiceInstance&>(),
                                      An<const com::config::someip::Event&>()));
    factory->createObject(field, "MyFieldJustNotifier", std::move(eventSerializer));
    ASSERT_NE(field.pImpl.get(), nullptr);
}

/// @addtogroup SkeletonFactorySomeIp_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Create a single field with just an unconfigured notifier**
///
/// **Test Steps**
///
///  1. Call createObject() with a new field with an unconfigured notifier.
///
/// **Expected Result**
///
///  1. getEventE2EProtector() was called.
///  2. The implementation pointer of the method was set.
///
/// @endverbatim
TEST_F(SkeletonFactorySomeIp_UT, createField_justNotifier_noneConfigured)
{
    SkeletonField<SampleType> field;
    UniquePtr<ISerializer<SampleType>> serializer;

    ASSERT_EQ(field.pImpl.get(), nullptr);
    EXPECT_CALL(e2eFactory,
                getEventE2EProtector_(An<const config::someip::ProvidedServiceInstance&>(),
                                      An<const com::config::someip::Event&>()));
    factory->createObject(field, "MyFieldNone", std::move(serializer));
    ASSERT_NE(field.pImpl.get(), nullptr);
}

} // namespace testing
} // namespace com
