/// @copyright : 2023 Robert Bosch GmbH. All rights reserved.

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
        EXPECT_CALL(pipc::sd::Runtime::GetInstance(), getProcessId).WillRepeatedly(Return("/dummy"));

        auto instanceIdentifier       = CreateInstanceIdentifier(DeploymentType::SOME_IP, 2U);
        auto& providedServiceInstance = *MyServiceCfg.getSomeIpProvidedServiceInstance(instanceIdentifier);
        factory                       = std::make_unique<TestFactory>(providedServiceInstance,
                                                MyServiceCfg.getSomeIpDeploymentContext(providedServiceInstance));

        MockGetMethodChecker                  = &getMethodChecker;
        MockGetMethodProtector                = &getMethodProtector;
        MockGetProtector                      = &getProtector;
        MockGetProtectors                     = &getProtectors;
        MockGetS2SEventConfig                 = &getS2SEventConfig;
        MockGetS2SEventSerializer<SampleType> = &getS2SEventSerializer;
    }

    /** @brief Mocked function for getMethodChecker. */
    Mock_GetMethodChecker getMethodChecker;
    /** @brief Mocked function for getMethodProtector. */
    Mock_GetMethodProtector getMethodProtector;
    /** @brief Mocked function for getProtector. */
    Mock_GetProtector getProtector;
    /** @brief Mocked function for getProtectors. */
    Mock_GetProtectors getProtectors;
    /** @brief Mocked function for getS2SEventConfig. */
    Mock_GetS2SEventConfig getS2SEventConfig;
    /** @brief Mocked function for getS2SEventSerializer. */
    Mock_GetS2SEventSerializer<SampleType> getS2SEventSerializer;

    /** @brief Stubbed methodQueue. */
    binding::MethodQueue methodQueue{MethodCallProcessingMode::kEvent};

    /** @brief Unit Under Test. */
    std::unique_ptr<TestFactory> factory;
};

/** @test Create a single event. */
TEST_F(SkeletonFactorySomeIp_UT, createEvent)
{
    SkeletonEvent<SampleType> event;
    UniquePtr<ISerializer<SampleType>> serializer;

    ASSERT_EQ(event.pImpl.get(), nullptr);
    EXPECT_CALL(getProtector, Call);
    factory->createObjects(event, "MyEvent", std::move(serializer), GetProtector);
    ASSERT_NE(event.pImpl.get(), nullptr);
}

/** @test Create a single s2s event. */
TEST_F(SkeletonFactorySomeIp_UT, createS2SEvent)
{
    SkeletonEvent<SampleType> event;

    ASSERT_EQ(event.pImpl.get(), nullptr);
    EXPECT_CALL(getS2SEventSerializer, Call);
    EXPECT_CALL(getS2SEventConfig, Call);
    EXPECT_CALL(getProtectors, Call);

    factory->createObjects(event, "MyS2SEvent", GetS2SEventSerializer, GetS2SEventConfig, GetProtectors);
    ASSERT_NE(event.pImpl.get(), nullptr);
}

/** @test Create a single method. */
TEST_F(SkeletonFactorySomeIp_UT, createMethod)
{
    SkeletonMethod<MethodOutputType, MethodInputType> method;
    UniquePtr<ADC<1U, MethodInputType>> argDeserializers;
    UniquePtr<e2e::IE2EChecker> argChecker;
    UniquePtr<ISerializer<MethodOutputType>> outputSerializer;
    UniquePtr<e2e::IE2EProtector> outputProtector;

    ASSERT_EQ(method.pImpl.get(), nullptr);
    EXPECT_CALL(getMethodChecker, Call);
    EXPECT_CALL(getMethodProtector, Call);
    factory->createObjects(method,
                           "MyMethod",
                           methodQueue,
                           std::move(argDeserializers),
                           GetMethodChecker,
                           std::move(outputSerializer),
                           GetMethodProtector);
    ASSERT_NE(method.pImpl.get(), nullptr);
}

/** @test Create a single method with void input. */
TEST_F(SkeletonFactorySomeIp_UT, createMethodWithoutInput)
{
    SkeletonMethod<MethodOutputType> method;
    UniquePtr<e2e::IE2EChecker> argChecker;
    UniquePtr<ISerializer<MethodOutputType>> outputSerializer;
    UniquePtr<e2e::IE2EProtector> outputProtector;

    ASSERT_EQ(method.pImpl.get(), nullptr);
    EXPECT_CALL(getMethodChecker, Call);
    EXPECT_CALL(getMethodProtector, Call);
    factory->createObjects(method,
                           "MyMethod",
                           methodQueue,
                           GetMethodChecker,
                           std::move(outputSerializer),
                           GetMethodProtector);
    ASSERT_NE(method.pImpl.get(), nullptr);
}

/** @test Create a single F&F method. */
TEST_F(SkeletonFactorySomeIp_UT, createMethodFireForget)
{
    SkeletonMethodFireForget<MethodInputType> methodFireForget;
    UniquePtr<ADC<1U, MethodInputType>> argDeserializers;
    UniquePtr<e2e::IE2EChecker> argChecker;

    ASSERT_EQ(methodFireForget.pImpl.get(), nullptr);
    EXPECT_CALL(getMethodChecker, Call);
    factory->createObjects(methodFireForget,
                           "MyMethodFireForget",
                           methodQueue,
                           std::move(argDeserializers),
                           GetMethodChecker);
    ASSERT_NE(methodFireForget.pImpl.get(), nullptr);
}

/** @test Create a single F&F method without input. */
TEST_F(SkeletonFactorySomeIp_UT, createMethodFireForgetWithoutInput)
{
    SkeletonMethodFireForget<> methodFireForget;
    UniquePtr<e2e::IE2EChecker> argChecker;

    ASSERT_EQ(methodFireForget.pImpl.get(), nullptr);
    EXPECT_CALL(getMethodChecker, Call);
    factory->createObjects(methodFireForget, "MyMethodFireForget", methodQueue, GetMethodChecker);
    ASSERT_NE(methodFireForget.pImpl.get(), nullptr);
}

/** @test Create a single field with all items configured. */
TEST_F(SkeletonFactorySomeIp_UT, createField_AllConfigured)
{
    SkeletonField<SampleType> field;
    UniquePtr<serializer::ISerializer<SampleType>> eventSerializer;
    UniquePtr<e2e::IE2EProtector> e2eProtector;
    UniquePtr<serializer::ISerializer<SampleType>> getterOutputSerializer;
    UniquePtr<serializer::ISerializer<SampleType>> setterOutputSerializer;
    UniquePtr<serializer::IDeserializer<SampleType>> inputDeserializer;
    UniquePtr<ADC<1U, SampleType>> setterAdc;

    ASSERT_EQ(field.pImpl.get(), nullptr);
    EXPECT_CALL(getMethodChecker, Call).Times(2);
    EXPECT_CALL(getMethodProtector, Call).Times(2);
    EXPECT_CALL(getProtector, Call);
    factory->createObjects(field,
                           "MyField",
                           std::move(eventSerializer),
                           GetProtector,
                           std::move(getterOutputSerializer),
                           std::move(setterOutputSerializer),
                           std::move(setterAdc),
                           GetMethodChecker,
                           GetMethodProtector,
                           methodQueue);
    ASSERT_NE(field.pImpl.get(), nullptr);
}

/** @test Create a single field with no items configured. */
TEST_F(SkeletonFactorySomeIp_UT, createField_NoneConfigured)
{
    SkeletonField<SampleType> field;
    UniquePtr<serializer::ISerializer<SampleType>> eventSerializer;
    UniquePtr<e2e::IE2EProtector> e2eProtector;
    UniquePtr<serializer::ISerializer<SampleType>> getterOutputSerializer;
    UniquePtr<serializer::ISerializer<SampleType>> setterOutputSerializer;
    UniquePtr<serializer::IDeserializer<SampleType>> inputDeserializer;
    UniquePtr<ADC<1U, SampleType>> setterAdc;

    ASSERT_EQ(field.pImpl.get(), nullptr);
    EXPECT_CALL(getMethodChecker, Call).Times(0);
    EXPECT_CALL(getMethodProtector, Call).Times(0);
    EXPECT_CALL(getProtector, Call);
    factory->createObjects(field,
                           "MyFieldNone",
                           std::move(eventSerializer),
                           GetProtector,
                           std::move(getterOutputSerializer),
                           std::move(setterOutputSerializer),
                           std::move(setterAdc),
                           GetMethodChecker,
                           GetMethodProtector,
                           methodQueue);
    ASSERT_NE(field.pImpl.get(), nullptr);
}

/** @test Create a single field with just a notifier configured. */
TEST_F(SkeletonFactorySomeIp_UT, createField_justNotifier_allConfigured)
{
    SkeletonField<SampleType> field;
    UniquePtr<serializer::ISerializer<SampleType>> eventSerializer;
    UniquePtr<e2e::IE2EProtector> e2eProtector;

    ASSERT_EQ(field.pImpl.get(), nullptr);
    EXPECT_CALL(getProtector, Call);
    factory->createObjects(field,
                           "MyFieldJustNotifier",
                           std::move(eventSerializer),
                           GetProtector);
    ASSERT_NE(field.pImpl.get(), nullptr);
}

/** @test Create a single field with just a notifier which is not configured. */
TEST_F(SkeletonFactorySomeIp_UT, createField_justNotifier_noneConfigured)
{
    SkeletonField<SampleType> field;
    UniquePtr<ISerializer<SampleType>> serializer;
    UniquePtr<e2e::IE2EProtector> e2eProtector;

    ASSERT_EQ(field.pImpl.get(), nullptr);
    EXPECT_CALL(getProtector, Call);
    factory->createObjects(field, 
                           "MyFieldNone", 
                           std::move(serializer), 
                           GetProtector);
    ASSERT_NE(field.pImpl.get(), nullptr);
}

} // namespace testing
} // namespace com
