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

#include "mocks/pipc/utils/Mock_ErrorHandler.hpp"

namespace pipc
{
namespace utils
{
namespace mock
{
// Global mock for the error handler
Mock_ErrorHandler* ErrorHandler = nullptr;
bool CallExitInCriticalError    = true;

} // namespace mock
} // namespace utils
} // namespace pipc
