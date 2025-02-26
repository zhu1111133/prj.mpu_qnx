/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.
#ifndef PIPC_FIELD_FIELDLOANSUBSCRIBER_HPP
#define PIPC_FIELD_FIELDLOANSUBSCRIBER_HPP

#include "pipc/pub_sub/LoanSubscriber.hpp"

namespace pipc
{
namespace field
{
/**
 * @brief FieldLoanSubscriberBase for all subscribers with loan-restitute messaging.
 */
template<typename T>
using LoanSubscriber = pub_sub::LoanSubscriber<T>;

} // namespace field
} // namespace pipc

#endif // PIPC_FIELD_FIELDLOANSUBSCRIBER_HPP
