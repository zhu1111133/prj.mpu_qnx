/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.

#ifndef COM_BINDING_CALLERCLASSFIREFORGETSERIALIZED_HPP
#define COM_BINDING_CALLERCLASSFIREFORGETSERIALIZED_HPP

#include "mocks/com/binding/Mock_CallerClassFireForgetSerialized.hpp"

namespace com
{
namespace binding
{
template<typename... Args>
class CallerClassFireForgetSerialized
{
public:
    /** @brief Pointer for redirection to the actual mock object. */
    static testing::Mock_CallerClassFireForgetSerialized<Args...>* MockCallerClass;

    /** @brief Method redirection. */
    void callerfunction(
        std::function<void(const Args...)> m_func,
        uint64_t offset,
        const binding::SerializedSample& serializedSample,
        serializer::ArgumentDeserializerCarrier<sizeof...(Args), Args...>* deserializercarrierp)
    {
        return MockCallerClass->callerfunction(m_func, offset, serializedSample, deserializercarrierp);
    }
};

} // namespace binding
} // namespace com

#endif // COM_BINDING_CALLERCLASSFIREFORGETSERIALIZED_HPP
