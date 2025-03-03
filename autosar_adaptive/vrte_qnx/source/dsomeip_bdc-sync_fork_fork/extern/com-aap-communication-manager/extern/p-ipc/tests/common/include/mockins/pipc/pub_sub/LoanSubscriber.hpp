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

#ifndef PIPC_PUB_SUB_LOANSUBSCRIBER_HPP
#define PIPC_PUB_SUB_LOANSUBSCRIBER_HPP

#include "mocks/pipc/pub_sub/Mock_LoanSubscriber.hpp"

namespace pipc
{
namespace pub_sub
{
template<typename T>
class LoanSubscriber : public testing::NiceMock<mock::Mock_LoanSubscriber<T>>
{
public:
    template<typename... TArgs>
    LoanSubscriber(session::ProviderId, TArgs&&...)
    {
    }
};
} // namespace pub_sub
} // namespace pipc

#endif
