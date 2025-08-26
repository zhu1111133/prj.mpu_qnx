/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.
#ifndef PIPC_FIELD_FIELDLOANPUBLISHER_HPP
#define PIPC_FIELD_FIELDLOANPUBLISHER_HPP

#include "LoanPublisherPtmpLayer.hpp"
#include "pipc/loan/AdjustStride.hpp"
#include "pipc/loan/SamplePool.hpp"
#include "pipc/protocol/Layer.hpp"
#include "pipc/pub_sub/LoanPublisher.hpp"

namespace pipc
{
namespace field
{
/**
 * @brief FieldPublisher for data of type T.
 *
 * @todo
 * Error handling for update functions.
 */
template<typename T,
         size_t NSubscribers = (PIPC_MAX_USERS_PER_PROVIDER - 1U),
         size_t MaxLoans     = PIPC_MAX_CONCURRENT_PUBLISHER_MSGS>
using LoanPublisher = pub_sub::LoanPublisher<T, NSubscribers, MaxLoans, field::LoanPublisherPtmpLayer<MaxLoans>>;

} // namespace field
} // namespace pipc

#endif // PIPC_FIELD_FIELDLOANPUBLISHER_HPP
