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

#ifndef PIPC_QUEUE_MPSCQUEUE_HPP
#define PIPC_QUEUE_MPSCQUEUE_HPP

#include "mocks/pipc/queue/Mock_MpScQueue.hpp"

namespace pipc
{
namespace queue
{
template<typename T, size_t N, bool CacheAligned = true>
using MpScQueue = mock::Mock_MpScQueue<T, N, CacheAligned>;
}
}

#endif // PIPC_QUEUE_MPSCQUEUE_HPP
