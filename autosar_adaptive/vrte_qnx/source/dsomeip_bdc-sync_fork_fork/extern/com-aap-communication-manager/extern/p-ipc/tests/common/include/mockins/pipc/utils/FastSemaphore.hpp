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

#ifndef PIPC_UTILS_FASTSEMAPHORE_HPP
#define PIPC_UTILS_FASTSEMAPHORE_HPP

#include "mocks/pipc/utils/Mock_FastSemaphore.hpp"

namespace pipc
{
namespace utils
{
inline namespace mockin
{
using FastSemaphore = mock::Mock_FastSemaphore;
}
} // namespace utils
} // namespace pipc

#endif // PIPC_UTILS_FASTSEMAPHORE_HPP
