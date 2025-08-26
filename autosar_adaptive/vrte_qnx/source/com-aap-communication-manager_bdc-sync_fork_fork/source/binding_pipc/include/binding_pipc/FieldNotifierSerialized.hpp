/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.

#ifndef COM_BINDING_PIPC_FIELD_NOTIFIER_SERIALIZED_HPP
#define COM_BINDING_PIPC_FIELD_NOTIFIER_SERIALIZED_HPP

#include "EventPublisherSerialized.hpp"
#include "pipc/field/LoanPublisher.hpp"

namespace com
{
namespace binding_pipc
{
template<size_t N, typename SampleType, typename Publisher = pipc::field::LoanPublisher<binding::SerializedSample>>
using FieldNotifierSerialized = EventPublisherSerialized<N, SampleType, Publisher>;
}
} // namespace com

#endif
