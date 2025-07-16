/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.
#ifndef PIPC_PUB_SUB_MOCK_LOAN_PUBLISHER_PTMP_LAYER_HPP
#define PIPC_PUB_SUB_MOCK_LOAN_PUBLISHER_PTMP_LAYER_HPP

#include "mocks/pipc/protocol/Mock_DefaultLayer.hpp"
#include "pipc/loan/LoanId.hpp"
#include "pipc/loan/SamplePtr.hpp"
#include "pipc/protocol/PtmpEndpoint.hpp"

#include <gmock/gmock.h>

namespace pipc
{
namespace pub_sub
{
namespace mock
{
using LoanId = loan::LoanId;

template<size_t NLoans>
class Mock_LoanPublisherPtmpLayer : public protocol::mock::Mock_DefaultLayer
{

public:
    Mock_LoanPublisherPtmpLayer()
    {
    }

    template<typename TMsg,
             size_t NEndpoints,
             typename T0,
             typename T1,
             typename T2,
             typename T3,
             typename T4,
             typename T5,
             typename T6,
             typename T7>
    void sendData(protocol::PtmpEndpoint<NEndpoints, T0, T1, T2, T3, T4, T5, T6, T7>& endpoint,
                  loan::SamplePtr<TMsg>& samplePtr,
                  bool isOfferingSubscription)
    {
        sendData_(&endpoint, &samplePtr, isOfferingSubscription);
    }
    MOCK_METHOD3(sendData_, void(const void*, const void*, bool));

    MOCK_METHOD1(restitute, ReturnCode(LoanId));
};

} // namespace mock
} // namespace pub_sub
} // namespace pipc

#endif // PIPC_PUB_SUB_MOCK_LOAN_PUBLISHER_PTMP_LAYER_HPP
