/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.

#ifndef COM_SERVICE_DEPLOYMENT_UT_FACTORY_COMMON_HPP
#define COM_SERVICE_DEPLOYMENT_UT_FACTORY_COMMON_HPP

#include "stubs/COMClientFlatBuffer/comclient_flatcfg_generated.h"

// Mockins PIPC
#include "mockins/pipc/sd/Runtime.hpp"
// Mockins COM
// ara runtime first (ResolveInstanceIds)
#include "mockins/ara/com/runtime/runtime_Static.h"
// SD Runtime second
#include "mockins/com/sd/Runtime.hpp"
//
#include "mockins/com/e2e/E2EFactory.hpp"
#include "mockins/com/s2s/s2s_e2e_factory.hpp"
#include "mockins/com/s2s/s2s_validation.hpp"
//
#include "mockins/com/binding/MethodQueue.hpp"
#include "mockins/com/binding_pipc/EventSubscriber.hpp"
#include "mockins/com/binding_pipc/FieldSubscriberSerialized.hpp"
#include "mockins/com/binding_pipc/MethodClientSerialized.hpp"
#include "mockins/com/binding_pipc/S2SEventSubscriber.hpp"
#include "mockins/com/serializer/IS2SDeserializer.hpp"
#include "mockins/com/serializer/IS2SSerializer.hpp"
#include "stubs/com/binding_pipc/EventPublisher.hpp"
#include "stubs/com/binding_pipc/EventPublisherSerialized.hpp"
#include "stubs/com/binding_pipc/EventSubscriberSerialized.hpp"
#include "stubs/com/binding_pipc/FieldPublisherSerialized.hpp"
#include "stubs/com/binding_pipc/MethodClientFireForgetSerialized.hpp"
#include "stubs/com/binding_pipc/MethodServerFireForgetSerialized.hpp"
#include "stubs/com/binding_pipc/MethodServerSerialized.hpp"
#include "stubs/com/binding_pipc/S2SEventPublisher.hpp"

// Mocks
#include "mocks/com/e2e/Mock_IE2EChecker.hpp"
#include "mocks/com/e2e/Mock_IE2EProtector.hpp"

// We need to assert for the pimpl members of the proxy/skeleton objects
#define private public
#define protected public
#include "ara/com/ProxyEvent.hpp"
#include "ara/com/ProxyField.hpp"
#include "ara/com/ProxyMethod.hpp"
#include "ara/com/SkeletonEvent.hpp"
#include "ara/com/SkeletonField.hpp"
#include "ara/com/SkeletonMethod.hpp"
#undef private
#undef protected

// Other includes
#include "Config.hpp"

namespace com
{
namespace testing
{
using namespace ::testing;
using namespace com::serializer;

using IE2EChecker   = com::e2e::IE2EChecker;
using IE2EProtector = com::e2e::IE2EProtector;

using Mock_GetMethodChecker = MockFunction<IE2EChecker*(InstanceId, const ara::core::String&, const ara::core::String&)>;
using Mock_GetMethodProtector
    = MockFunction<IE2EProtector*(InstanceId, const ara::core::String&, const ara::core::String&)>;
using Mock_GetProtector = MockFunction<IE2EProtector*(InstanceId, const ara::core::String&)>;

using Mock_GetS2SEventConfig       = MockFunction<com::s2s::S2SEventConfig(InstanceId, const uint32_t)>;
using Mock_GetS2SE2ECheckerConfigs = MockFunction<std::vector<com::s2s::S2SE2ECheckerConfig>(InstanceId, const uint32_t)>;
template<typename SampleType>
using Mock_GetS2SEventSerializer = MockFunction<UniquePtr<IS2SSerializer<SampleType>>(InstanceId)>;
template<typename SampleType>
using Mock_GetS2SEventDeserializer = MockFunction<UniquePtr<IS2SDeserializer<SampleType>>(InstanceId)>;
using Mock_GetProtectors = MockFunction<std::vector<com::s2s::S2SE2EProtectorConfig>(InstanceId, const uint32_t)>;

static Mock_GetMethodChecker* MockGetMethodChecker;
static Mock_GetMethodProtector* MockGetMethodProtector;
static Mock_GetProtector* MockGetProtector;

static Mock_GetS2SEventConfig* MockGetS2SEventConfig;
static Mock_GetS2SE2ECheckerConfigs* MockGetS2SE2ECheckerConfigs;
template<typename SampleType>
static Mock_GetS2SEventSerializer<SampleType>* MockGetS2SEventSerializer;
template<typename SampleType>
static Mock_GetS2SEventDeserializer<SampleType>* MockGetS2SEventDeserializer;
static Mock_GetProtectors* MockGetProtectors;

static com::e2e::mock::Mock_E2EFactory e2eFactory;
static com::s2s::mock::Mock_S2SE2EFactory s2se2eFactory;
static com::s2s::mock::Mock_S2SValidation s2sValidation;

__attribute__((unused)) static IE2EProtector* GetProtector(InstanceId instanceId, const ara::core::String& eventName)
{
    return MockGetProtector->Call(instanceId, eventName);
}

__attribute__((unused)) static IE2EChecker* GetMethodChecker(InstanceId instanceId,
                                                             const ara::core::String& methodName,
                                                             const ara::core::String& processName)
{
    return MockGetMethodChecker->Call(instanceId, methodName, processName);
}

__attribute__((unused)) static IE2EProtector* GetMethodProtector(InstanceId instanceId,
                                                                 const ara::core::String& methodName,
                                                                 const ara::core::String& processName)
{
    return MockGetMethodProtector->Call(instanceId, methodName, processName);
}

__attribute__((unused)) static com::s2s::S2SEventConfig GetS2SEventConfig(InstanceId instanceId, const uint32_t eventId)
{
    return MockGetS2SEventConfig->Call(instanceId, eventId);
}

__attribute__((unused)) static std::vector<com::s2s::S2SE2EProtectorConfig> GetProtectors(InstanceId instanceId,
                                                                                          const uint32_t eventId)
{
    return MockGetProtectors->Call(instanceId, eventId);
}

__attribute__((unused)) static std::vector<com::s2s::S2SE2ECheckerConfig> GetS2SE2ECheckerConfigs(InstanceId instanceId,
                                                                                                  const uint32_t eventId)
{
    return MockGetS2SE2ECheckerConfigs->Call(instanceId, eventId);
}

template<typename SampleType>
__attribute__((unused)) static UniquePtr<IS2SSerializer<SampleType>> GetS2SEventSerializer(InstanceId instanceId)
{
    return MockGetS2SEventSerializer<SampleType>->Call(instanceId);
}

template<typename SampleType>
__attribute__((unused)) static UniquePtr<IS2SDeserializer<SampleType>> GetS2SEventDeserializer(InstanceId instanceId)
{
    return MockGetS2SEventDeserializer<SampleType>->Call(instanceId);
}

} // namespace testing
} // namespace com

#endif // COM_SERVICE_DEPLOYMENT_UT_FACTORY_COMMON_HPP
