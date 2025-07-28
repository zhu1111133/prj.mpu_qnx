/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.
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
