//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// @copyright (c) 2024 ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

#ifndef PIPC_SD_THREADPOOL_HPP
#define PIPC_SD_THREADPOOL_HPP

#include "mocks/pipc/sd/Mock_SdThreadPool.hpp"

namespace pipc
{
namespace sd
{
inline namespace mockin
{
template<size_t N>
using SdThreadPool = testing::NiceMock<mock::Mock_SdThreadPool<N>>;
} // namespace mockin
} // namespace sd
} // namespace pipc

#endif // PIPC_SD_THREADPOOL_HPP