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
