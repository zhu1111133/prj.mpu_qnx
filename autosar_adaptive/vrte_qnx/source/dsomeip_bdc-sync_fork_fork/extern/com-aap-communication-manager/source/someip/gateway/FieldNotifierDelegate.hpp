/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.

#ifndef COM_SOMEIP_FIELDPUBLISHERDELEGATE_HPP
#define COM_SOMEIP_FIELDPUBLISHERDELEGATE_HPP

#include "EventPublisherDelegate.hpp"
#include "pipc/field/LoanPublisher.hpp"

namespace com
{
namespace someip
{
/**
 * @brief Field publisher delegate implementation.
 *
 * The Field publisher delegate acts as an Field publisher on the local machine
 * and as an Field subscriber on the network.
 */
using FieldNotifierDelegate = internal::PublisherDelegate<pipc::field::LoanPublisher<binding::SerializedSample>>;

} // namespace someip
} // namespace com

#endif // COM_SOMEIP_FIELDPUBLISHERDELEGATE_HPP
