/// @copyright : 2023 Robert Bosch GmbH. All rights reserved.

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

struct ProxyFactoryIpc_UT : public Test
{
    using TestFactory      = ProxyFactory<NetworkBindingEnum::IPC>;
    using SampleType       = uint8_t;
    using MethodOutputType = uint16_t;
    using MethodInputType  = uint32_t;
    using SamplePointer    = SamplePtr<const SampleType>;
    template<int N, typename... Types>
    using ASC = com::serializer::ArgumentSerializerCarrier<N, Types...>;

    ProxyFactoryIpc_UT()
    {
        EXPECT_CALL(pipc::sd::Runtime::GetInstance(), getProcessId).WillRepeatedly(Return("/dummy"));

        auto instanceIdentifier = CreateInstanceIdentifier(DeploymentType::IPC, 2U);
        factory                 = std::make_unique<TestFactory>(*MyServiceCfg.getIpcRequiredServiceInstance(),
                                                MyServiceCfg.getIpcDeploymentContext(instanceIdentifier));

        MockGetMethodChecker        = &getMethodChecker;
        MockGetMethodProtector      = &getMethodProtector;
        MockGetS2SEventConfig       = &getS2SEventConfig;
        MockGetS2SE2ECheckerConfigs = &getS2SE2ECheckerConfigs;
        MockGetProtector            = &getProtector;
    }

    /** @brief Mocked function for GetMethodChecker. */
    Mock_GetMethodChecker getMethodChecker;
    /** @brief Mocked function for GetMethodProtector. */
    Mock_GetMethodProtector getMethodProtector;
    /** @brief Mocked function for getProtector. */
    Mock_GetProtector getProtector;
    /** @brief Mocked function for getS2SEventConfig. */
    Mock_GetS2SEventConfig getS2SEventConfig;
    /** @brief Mocked function for getS2SE2ECheckerConfigs. */
    Mock_GetS2SE2ECheckerConfigs getS2SE2ECheckerConfigs;
    /** @brief Unit Under Test. */
    std::unique_ptr<TestFactory> factory;
};

namespace proxy_ipc
{
std::vector<std::tuple<ara::com::InstanceIdentifier, ara::core::String, ara::core::String>> listOfGetMethodProtector;
std::vector<std::tuple<ara::com::InstanceIdentifier, ara::core::String, ara::core::String>> listOfGetMethodChecker;
} // namespace proxy_ipc

/** @test Create a single event. */
TEST_F(ProxyFactoryIpc_UT, createEvent)
{
    ProxyEvent<SampleType> event;
    UniquePtr<serializer::IDeserializer<SampleType>> deserializer{};
    UniquePtr<IE2EChecker> e2eChecker{};

    ASSERT_EQ(event.pImpl.get(), nullptr);
    factory->createObjects(event, "MyEvent", std::move(deserializer), std::move(e2eChecker));
    ASSERT_NE(event.pImpl.get(), nullptr);
}

/** @test Create a single serialized event. */
TEST_F(ProxyFactoryIpc_UT, createEvent_Serialized)
{
    ProxyEvent<SampleType> event;
    UniquePtr<serializer::IDeserializer<SampleType>> deserializer{};
    UniquePtr<IE2EChecker> e2eChecker{};

    ASSERT_EQ(event.pImpl.get(), nullptr);
    factory->createObjects(event, "MyEventSerialized", std::move(deserializer), std::move(e2eChecker));
    ASSERT_NE(event.pImpl.get(), nullptr);
}

/** @test Create a single s2sEvent. */
TEST_F(ProxyFactoryIpc_UT, createS2SEvent)
{
    ProxyEvent<SampleType> event;
    UniquePtr<serializer::IS2SDeserializer<SampleType>> deserializer{};

    ASSERT_EQ(event.pImpl.get(), nullptr);
    // Called once because the interface for S2S events is not consistent...
    EXPECT_CALL(getS2SEventConfig, Call).Times(1);
    EXPECT_CALL(getS2SE2ECheckerConfigs, Call).Times(0);
    factory->createObjects(event,
                           "MyS2SEvent",
                           std::move(deserializer),
                           GetS2SEventConfig(1, 1001),
                           GetS2SE2ECheckerConfigs);
    ASSERT_EQ(event.pImpl.get(), nullptr);
}

/** @test Create a single method. */
TEST_F(ProxyFactoryIpc_UT, createMethod)
{
    UniquePtr<serializer::IDeserializer<MethodOutputType>> outputDeserializer{};
    UniquePtr<ASC<1U, MethodInputType>> asc{};
    ProxyMethod<MethodOutputType, MethodInputType> method;

    ASSERT_EQ(method.pImpl.get(), nullptr);
    EXPECT_CALL(getMethodProtector, Call);
    EXPECT_CALL(getMethodChecker, Call);
    factory->createObjects(method,
                           "MyMethod",
                           std::move(asc),
                           GetMethodProtector,
                           std::move(outputDeserializer),
                           GetMethodChecker);
    ASSERT_NE(method.pImpl.get(), nullptr);
}

/** @test Create a single method with void input. */
TEST_F(ProxyFactoryIpc_UT, createMethodWithoutInput)
{
    UniquePtr<serializer::IDeserializer<MethodOutputType>> outputDeserializer{};
    ProxyMethod<MethodOutputType> method;

    ASSERT_EQ(method.pImpl.get(), nullptr);
    EXPECT_CALL(getMethodProtector, Call);
    EXPECT_CALL(getMethodChecker, Call);
    factory->createObjects(method, "MyMethod", GetMethodProtector, std::move(outputDeserializer), GetMethodChecker);
    ASSERT_NE(method.pImpl.get(), nullptr);
}

/** @test Create a single serialized Fire & Forget Method method. */
TEST_F(ProxyFactoryIpc_UT, createMethodFireForget)
{
    UniquePtr<ASC<1U, MethodInputType>> asc{};
    ProxyMethodFireForget<MethodInputType> methodFireForget;

    ASSERT_EQ(methodFireForget.pImpl.get(), nullptr);
    EXPECT_CALL(getMethodProtector, Call);
    factory->createObjects(methodFireForget, "MyMethodFireForget", std::move(asc), GetMethodProtector);
    ASSERT_NE(methodFireForget.pImpl.get(), nullptr);
}

/** @test Create a single Fire & Forget Method method without input. */
TEST_F(ProxyFactoryIpc_UT, createMethodFireForgetWithoutInput)
{
    ProxyMethodFireForget<> methodFireForget;

    ASSERT_EQ(methodFireForget.pImpl.get(), nullptr);
    EXPECT_CALL(getMethodProtector, Call);
    factory->createObjects(methodFireForget, "MyMethodFireForget", GetMethodProtector);
    ASSERT_NE(methodFireForget.pImpl.get(), nullptr);
}

/** @test Create a single field with all items configured. */
TEST_F(ProxyFactoryIpc_UT, createField_AllConfigured)
{
    ProxyField<SampleType> field;
    UniquePtr<serializer::IDeserializer<SampleType>> eventDeserializer;
    UniquePtr<IE2EChecker> e2eChecker;
    UniquePtr<e2e::IE2EProtector> e2eProtector;
    UniquePtr<serializer::IDeserializer<SampleType>> getterOutputDeserializer;
    UniquePtr<serializer::IDeserializer<SampleType>> setterOutputDeserializer;
    UniquePtr<ASC<1U, SampleType>> setterAsc;

    ASSERT_EQ(field.pImpl.get(), nullptr);
    EXPECT_CALL(getMethodProtector, Call).Times(2);
    EXPECT_CALL(getMethodChecker, Call).Times(2);
    factory->createObjects(field,
                           "MyField",
                           std::move(eventDeserializer),
                           std::move(e2eChecker),
                           std::move(getterOutputDeserializer),
                           std::move(setterOutputDeserializer),
                           std::move(setterAsc),
                           GetMethodProtector,
                           GetMethodChecker);
    ASSERT_NE(field.pImpl.get(), nullptr);
}

/** @test Create a single field with no items configured. */
TEST_F(ProxyFactoryIpc_UT, createField_NoneConfigured)
{
    ProxyField<SampleType> field;
    UniquePtr<serializer::IDeserializer<SampleType>> eventDeserializer;
    UniquePtr<IE2EChecker> e2eChecker;
    UniquePtr<serializer::IDeserializer<SampleType>> getterOutputDeserializer;
    UniquePtr<serializer::IDeserializer<SampleType>> setterOutputDeserializer;
    UniquePtr<ASC<1U, SampleType>> setterAsc;

    ASSERT_EQ(field.pImpl.get(), nullptr);
    EXPECT_CALL(getMethodProtector, Call).Times(0);
    EXPECT_CALL(getMethodChecker, Call).Times(0);
    factory->createObjects(field,
                           "MyFieldNone",
                           std::move(eventDeserializer),
                           std::move(e2eChecker),
                           std::move(getterOutputDeserializer),
                           std::move(setterOutputDeserializer),
                           std::move(setterAsc),
                           GetMethodProtector,
                           GetMethodChecker);
    ASSERT_NE(field.pImpl.get(), nullptr);
}

} // namespace testing
} // namespace com
