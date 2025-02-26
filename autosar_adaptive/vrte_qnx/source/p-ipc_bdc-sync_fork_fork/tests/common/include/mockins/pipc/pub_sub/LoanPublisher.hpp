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

#ifndef PIPC_PUB_SUB_LOANPUBLISHER_HPP
#define PIPC_PUB_SUB_LOANPUBLISHER_HPP

#include "mocks/pipc/pub_sub/Mock_LoanPublisher.hpp"

namespace pipc
{
namespace pub_sub
{
template<typename T>
class LoanPublisher : public testing::NiceMock<mock::Mock_LoanPublisher<T>>
{
public:
    template<typename... TArgs>
    LoanPublisher(session::ProviderId, TArgs&&...)
    {
    }
};
} // namespace pub_sub
} // namespace pipc

#endif
