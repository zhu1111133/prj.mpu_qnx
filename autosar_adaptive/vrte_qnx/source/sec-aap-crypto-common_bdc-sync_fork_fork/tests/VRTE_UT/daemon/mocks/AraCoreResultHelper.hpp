//*********************************************************************************************************************
//
//   _   _____  __________        (C) All rights reserved by ROBERT BOSCH GMBH, STUTTGART
//  | | / / _ \/_  __/ __/
//  | |/ / , _/ / / / _/          The reproduction, distribution and utilization of this document as well as the
//  |___/_/|_| /_/ /___/          communication of its contents to others without explicit authorization is prohibited.
//                                Offenders will be held liable for the payment of damages.
//                                All rights reserved in the event of the grant of a patent, utility model or design.
//
//*********************************************************************************************************************
/// @file
/// @brief     GMock Helper for usage of ara::core::Result types
/// @author    VRTE security team
/// @copyright 2021
///

#ifndef UTILITIES_ARACORERESULTHELPER
#define UTILITIES_ARACORERESULTHELPER

#include "gmock/gmock.h"
#include <gtest/gtest.h>

#include "ara/crypto/common/crypto_error_domain.h"

namespace svc
{
namespace crypto
{
namespace test
{
ACTION_P(ReturnAraCoreResultError, errorCode)
{
    return return_type::FromError(errorCode);
}

ACTION_P(ReturnAraCoreResultValue, value)
{
    return return_type::FromValue(value);
}

ACTION(ReturnAraCoreResultValue)
{
    return return_type::FromValue();
}

} // namespace test
} // namespace crypto
} // namespace svc

#endif // UTILITIES_ARACORERESULTHELPER
