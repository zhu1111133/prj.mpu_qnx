/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.

#ifndef COM_SOMEIP_EVENTSUBSCRIBERDELEGATE_HPP
#define COM_SOMEIP_EVENTSUBSCRIBERDELEGATE_HPP

#include "binding/SerializedSample.hpp"
#include "pipc/pub_sub/LoanSubscriber.hpp"

namespace com
{
namespace someip
{
inline namespace stub
{
namespace internal
{
template<typename Subscriber = pipc::pub_sub::LoanSubscriber<const binding::SerializedSample>>
class SubscriberDelegate
{
public:
    template<typename... TArgs>
    SubscriberDelegate(TArgs&&...)
    {
    }

    void deinit()
    {
    }
};
} // namespace internal

using EventSubscriberDelegate
    = internal::SubscriberDelegate<pipc::pub_sub::LoanSubscriber<const binding::SerializedSample>>;

} // namespace stub
} // namespace someip
} // namespace com

#endif // COM_SOMEIP_EVENTSUBSCRIBERDELEGATE_HPP
