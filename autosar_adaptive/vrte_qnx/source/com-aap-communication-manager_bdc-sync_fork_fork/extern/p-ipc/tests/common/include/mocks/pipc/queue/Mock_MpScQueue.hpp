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

#ifndef PIPC_QUEUE_MOCK_MPSCQUEUE_HPP
#define PIPC_QUEUE_MOCK_MPSCQUEUE_HPP

#include "pipc/ReturnCode.hpp"

#include <gmock/gmock.h>

namespace pipc
{
namespace mock
{
template<typename T, size_t N, bool CacheAligned = true>
class Mock_MpScQueue
{
public:
    MOCK_METHOD0(try_push_, ReturnCode());
    MOCK_METHOD1_T(try_pop, ReturnCode(T&));

    template<typename P>
    ReturnCode try_push(P&&)
    {
        return try_push_();
    }
};
} // namespace mock

} // namespace pipc

#endif // PIPC_QUEUE_MOCK_MPSCQUEUE_HPP
