/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.

#ifndef COM_BINDING_TESTING_CALLERCLASSSERIALIZED_HPP
#define COM_BINDING_TESTING_CALLERCLASSSERIALIZED_HPP

#include "binding/SerializedSample.hpp"
#include "serializer/ArgumentDeserializerCarrier.hpp"

#include "gmock/gmock.h"
#include <functional>

namespace com
{
namespace binding
{
namespace testing
{
template<typename MethodOutput_T, typename... Args>
class Mock_CallerClassSerialized
{
public:
    MOCK_METHOD4_T(callerfunction,
                   ara::core::Future<MethodOutput_T>(
                       std::function<ara::core::Future<MethodOutput_T>(const Args...)> m_func,
                       uint64_t offset,
                       const binding::SerializedSample& serializedSample,
                       serializer::ArgumentDeserializerCarrier<sizeof...(Args), Args...>* deserializercarrierp));
};

} // namespace testing
} // namespace binding
} // namespace com

#endif // COM_BINDING_TESTING_CALLERCLASSSERIALIZED_HPP
