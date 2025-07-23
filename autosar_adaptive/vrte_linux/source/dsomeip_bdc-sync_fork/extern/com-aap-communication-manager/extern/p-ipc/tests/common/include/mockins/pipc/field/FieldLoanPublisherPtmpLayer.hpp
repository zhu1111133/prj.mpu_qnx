/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.
#ifndef PIPC_FIELD_LOANPUBLISHERPTMPLAYER_HPP
#define PIPC_FIELD_LOANPUBLISHERPTMPLAYER_HPP

#include "mocks/pipc/field/Mock_FieldLoanPublisherPtmpLayer.hpp"

namespace pipc
{
namespace field
{
template<size_t NLoans>
using FieldLoanPublisherPtmpLayer = mock::Mock_FieldLoanPublisherPtmpLayer<NLoans>;

} // namespace field
} // namespace pipc

#endif // PIPC_FIELD_LOANPUBLISHERPTMPLAYER_HPP
