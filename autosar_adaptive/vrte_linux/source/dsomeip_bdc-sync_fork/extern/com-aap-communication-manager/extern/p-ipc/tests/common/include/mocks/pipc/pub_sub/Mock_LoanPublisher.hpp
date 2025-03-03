/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.

#ifndef PIPC_PUB_SUB_MOCK_LOANPUBLISHER_HPP
#define PIPC_PUB_SUB_MOCK_LOANPUBLISHER_HPP

#include "Mock_PublisherBase.hpp"
#include "mocks/pipc/loan/Mock_SamplePtr.hpp"
#include "pipc/ReturnCode.hpp"
#include "pipc/session/ProviderId.hpp"
#include "pipc/utils/Command.hpp"

namespace pipc
{
namespace pub_sub
{
namespace mock
{
template<typename T>
class Mock_LoanPublisher : public Mock_PublisherBase
{
public:
    using SamplePtr        = pipc::loan::mock::Mock_SamplePtr<T>;
    using HasSubscribersCmd = utils::Command<void*, void(void*, bool)>;

    Mock_LoanPublisher() = default;

    template<typename... TArgs>
    Mock_LoanPublisher(session::ProviderId, TArgs&&...)
    {
    }

    MOCK_METHOD1_T(send, void(const T&));
    MOCK_METHOD1_T(send, void(SamplePtr&&));
    MOCK_METHOD0_T(allocate, SamplePtr());
    MOCK_METHOD0(startOffer, ReturnCode());
    MOCK_METHOD0(stopOffer, void());
    MOCK_CONST_METHOD0(getPort, uint16_t());
    MOCK_CONST_METHOD0(hasFreeSamples, bool());
};
} // namespace mock
} // namespace pub_sub
} // namespace pipc

#endif // PIPC_PUB_SUB_MOCK_LOANPUBLISHER_HPP
