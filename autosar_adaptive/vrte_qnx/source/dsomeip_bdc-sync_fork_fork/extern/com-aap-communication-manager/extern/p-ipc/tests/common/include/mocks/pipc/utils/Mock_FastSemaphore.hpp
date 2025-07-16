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

#ifndef PIPC_UTILS_MOCK_MOCK_FAST_SEMAPHORE_HPP
#define PIPC_UTILS_MOCK_MOCK_FAST_SEMAPHORE_HPP

#include "Mock_Semaphore.hpp"

#include <gmock/gmock.h>

namespace pipc
{
namespace utils
{
namespace mock
{
using Mock_FastSemaphore = Mock_Semaphore;

} // namespace mock
} // namespace utils
} // namespace pipc

#endif // PIPC_UTILS_MOCK_MOCK_FAST_SEMAPHORE_HPP
