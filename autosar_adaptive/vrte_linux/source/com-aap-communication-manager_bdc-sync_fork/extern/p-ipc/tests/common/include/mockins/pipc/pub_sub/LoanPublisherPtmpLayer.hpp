/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.
#ifndef PIPC_PUB_SUB_LOANPUBLISHERPTMPLAYER_HPP
#define PIPC_PUB_SUB_LOANPUBLISHERPTMPLAYER_HPP

#include "mocks/pipc/pub_sub/Mock_LoanPublisherPtmpLayer.hpp"

namespace pipc
{
namespace pub_sub
{
template<size_t NLoans>
using LoanPublisherPtmpLayer = mock::Mock_LoanPublisherPtmpLayer<NLoans>;

} // namespace pub_sub
} // namespace pipc

#endif // PIPC_PUB_SUB_LOANPUBLISHERPTMPLAYER_HPP
