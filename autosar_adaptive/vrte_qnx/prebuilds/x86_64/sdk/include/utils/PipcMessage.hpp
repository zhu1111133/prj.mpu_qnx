//====================================================================================
// C O P Y R I G H T
//------------------------------------------------------------------------------------
// © 2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//====================================================================================

/// @file      PipcMessage.hpp
/// @brief     Pipc Message
/// @copyright 2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation
/// @author    Andreea Matis

#ifndef UTILS_PIPC_MESSAGE_HPP_INCLUDED
#define UTILS_PIPC_MESSAGE_HPP_INCLUDED

#include "StdReturnType.hpp"

namespace exm
{
/// @brief Representation of data sent via pipc
/* RULECHECKER_comment(2, 1, check_incomplete_data_member_construction, "wi 45913 - The coding rule mentions a constructor of a class, not
 * mentioning struct.", false); */
struct PipcMessage
{
    int32_t messageType;
    int8_t transactionId;
    int32_t anotherData;
    int64_t messageType2;
    int8_t transactionId2;
    int64_t anotherData2;
    int16_t anotherData3;
};

} /* namespace exm */

#endif // end UTILS_PIPC_MESSAGE_HPP_INCLUDED
