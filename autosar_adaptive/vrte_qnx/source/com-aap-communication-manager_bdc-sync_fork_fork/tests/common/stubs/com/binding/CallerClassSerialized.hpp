/// @copyright : 2023 Robert Bosch GmbH. All rights reserved.

#ifndef COM_BINDING_CALLERCLASSSERIALIZED_HPP
#define COM_BINDING_CALLERCLASSSERIALIZED_HPP

#include "binding/SerializedSample.hpp"
#include "serializer/ArgumentDeserializerCarrier.hpp"

#include <functional>

namespace com
{
namespace binding
{
template<typename MethodOutput_T, typename... Args>
class CallerClassSerialized
{
public:
    ara::core::Future<MethodOutput_T> callerfunction(
                       std::function<ara::core::Future<MethodOutput_T>(const Args...)>,
                       uint64_t,
                       const binding::SerializedSample&,
                       serializer::ArgumentDeserializerCarrier<sizeof...(Args), Args...>*)
    {
        ara::core::Promise<MethodOutput_T> promise;
        return promise.get_future();
    }
};

} // namespace binding
} // namespace com

#endif // COM_BINDING_CALLERCLASSSERIALIZED_HPP
