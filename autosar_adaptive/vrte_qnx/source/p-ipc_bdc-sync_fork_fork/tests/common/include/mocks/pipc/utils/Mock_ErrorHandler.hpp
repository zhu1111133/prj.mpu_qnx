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

#ifndef PIPC_UTILS_TESTING_MOCK_ERROR_HANDLER_HPP
#define PIPC_UTILS_TESTING_MOCK_ERROR_HANDLER_HPP

#include "pipc/ReturnCode.hpp"
#include "pipc/utils/ErrorType.hpp"

#include <gmock/gmock.h>

namespace pipc
{
namespace utils
{
namespace mock
{
class Mock_ErrorHandler
{
public:
    MOCK_METHOD3(CriticalError, void(ErrorType, const char*, ReturnCode));
    MOCK_METHOD2(Error, void(ErrorType, const char*));
};

} // namespace mock
} // namespace utils
} // namespace pipc

#endif // PIPC_UTILS_TESTING_MOCK_ERROR_HANDLER_HPP
