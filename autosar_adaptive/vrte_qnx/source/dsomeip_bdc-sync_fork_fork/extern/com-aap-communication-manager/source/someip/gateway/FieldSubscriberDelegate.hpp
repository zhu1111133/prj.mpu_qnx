/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.

#ifndef COM_SOMEIP_FIELDSUBSCRIBERDELEGATE_HPP
#define COM_SOMEIP_FIELDSUBSCRIBERDELEGATE_HPP

#include "EventSubscriberDelegate.hpp"
#include "pipc/field/LoanSubscriber.hpp"

namespace com
{
namespace someip
{
/**
 * @brief Field subscriber delegate implementation.
 *
 * The Field subscriber delegate acts as an Field subscriber on the local machine
 * and as an Field publisher on the network.
 */
using FieldSubscriberDelegate
    = internal::SubscriberDelegate<pipc::field::LoanSubscriber<const binding::SerializedSample>>;

} // namespace someip
} // namespace com

#endif // COM_SOMEIP_FIELDSUBSCRIBERDELEGATE_HPP
