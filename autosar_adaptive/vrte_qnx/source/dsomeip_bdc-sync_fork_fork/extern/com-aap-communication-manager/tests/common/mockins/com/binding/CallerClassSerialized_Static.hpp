/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.

#ifndef COM_BINDING_CALLERCLASSSERIALIZED_HPP
#define COM_BINDING_CALLERCLASSSERIALIZED_HPP

#include "mocks/com/binding/Mock_CallerClassSerialized.hpp"

namespace com
{
namespace binding
{
template<typename MethodOutput_T, typename... Args>
class CallerClassSerialized
{
public:
    /** @brief Pointer for redirection to the actual mock object. */
    static testing::Mock_CallerClassSerialized<MethodOutput_T, Args...>* MockCallerClass;

    /** @brief Method redirection. */
    ara::core::Future<MethodOutput_T> callerfunction(
        std::function<ara::core::Future<MethodOutput_T>(const Args...)> m_func,
        uint64_t offset,
        const binding::SerializedSample& serializedSample,
        serializer::ArgumentDeserializerCarrier<sizeof...(Args), Args...>* deserializercarrierp)
    {
        return MockCallerClass->callerfunction(m_func, offset, serializedSample, deserializercarrierp);
    }
};

} // namespace binding
} // namespace com

#endif // COM_BINDING_CALLERCLASSSERIALIZED_HPP
