/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.

#ifndef COM_BINDING_CALLERCLASSFIREFORGETSERIALIZED_HPP
#define COM_BINDING_CALLERCLASSFIREFORGETSERIALIZED_HPP

#include "binding/SerializedSample.hpp"
#include "serializer/ArgumentDeserializerCarrier.hpp"

#include "gmock/gmock.h"
#include <functional>

namespace com
{
namespace binding
{

template<typename... Args>
class CallerClassFireForgetSerialized
{
public:
    CallerClassFireForgetSerialized()
    {
        using namespace ::testing;
        EXPECT_CALL(*this, callerfunction).WillOnce(Return());
    }

    MOCK_METHOD4_T(callerfunction,
                 void(std::function<void(const Args...)> m_func,
                      uint64_t offset,
                      const binding::SerializedSample& serializedSample,
                      serializer::ArgumentDeserializerCarrier<sizeof...(Args), Args...>* deserializercarrierp));
};

} // namespace binding
} // namespace com

#endif // COM_BINDING_CALLERCLASSFIREFORGETSERIALIZED_HPP
