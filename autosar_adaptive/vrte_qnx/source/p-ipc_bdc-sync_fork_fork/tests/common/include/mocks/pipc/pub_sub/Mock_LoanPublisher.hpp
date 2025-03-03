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
    using SamplePtr         = pipc::loan::mock::Mock_SamplePtr<T>;
    using HasSubscribersCmd = utils::Command<void(utils::Placeholder&, bool)>;

    Mock_LoanPublisher() = default;

    template<typename... TArgs>
    Mock_LoanPublisher(session::ProviderId, TArgs&&...)
    {
    }

    MOCK_METHOD1_T(send, ReturnCode(const T&));
    MOCK_METHOD1_T(send, ReturnCode(SamplePtr&&));
    MOCK_METHOD0_T(allocate, SamplePtr());
    MOCK_CONST_METHOD0(getPort, uint16_t());
    MOCK_CONST_METHOD0(hasFreeSamples, bool());
};
} // namespace mock
} // namespace pub_sub
} // namespace pipc

#endif // PIPC_PUB_SUB_MOCK_LOANPUBLISHER_HPP
