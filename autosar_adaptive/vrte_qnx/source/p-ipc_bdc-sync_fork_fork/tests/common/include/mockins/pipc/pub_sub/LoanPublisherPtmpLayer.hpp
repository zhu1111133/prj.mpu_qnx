//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// @copyright (c) 2023 Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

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
