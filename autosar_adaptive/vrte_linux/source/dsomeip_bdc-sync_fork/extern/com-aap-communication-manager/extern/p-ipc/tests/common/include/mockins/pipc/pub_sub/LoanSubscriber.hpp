/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.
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
