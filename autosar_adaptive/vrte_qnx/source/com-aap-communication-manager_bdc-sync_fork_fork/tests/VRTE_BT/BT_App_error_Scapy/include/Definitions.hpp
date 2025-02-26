//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// @copyright (c) 2023-2024 ETAS GmbH. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

#ifndef BT_IPC_DEFINITIONS_HPP
#define BT_IPC_DEFINITIONS_HPP

#include "ara/com/types.h"

ara::com::InstanceIdentifier app2MethodInstance("32500");
ara::com::InstanceIdentifier app3MethodInstance("SOMEIP:255");

/**
 * @brief Requests that can be send to the scapy machine.
 */
enum RequestType : uint8_t
{
    OFFER_SERVICE                                = 1,
    WAIT_FOR_OFFER_SERVICE                       = 2,
    EXPECT_SINGLE_DOMAIN_METHOD_REPLY_VALUE      = 3,
    EXPECT_SINGLE_DOMAIN_METHOD_REPLY_BAD        = 4,
    EXPECT_SINGLE_DOMAIN_METHOD_REPLY_WORSE      = 5,
    EXPECT_SINGLE_DOMAIN_METHOD_REPLY_UNMODELLED = 6,
    EXPECT_SINGLE_DOMAIN_METHOD_REPLY_INVALID    = 7,
    EXPECT_MULTI_DOMAIN_METHOD_REPLY_VALUE       = 8,
    EXPECT_MULTI_DOMAIN_METHOD_REPLY_BAD         = 9,
    EXPECT_MULTI_DOMAIN_METHOD_REPLY_WORSE       = 10,
    EXPECT_MULTI_DOMAIN_METHOD_REPLY_UNMODELLED  = 11,
    EXPECT_MULTI_DOMAIN_METHOD_REPLY_OLD_STYLE   = 12,
    EXPECT_E2E_METHOD_REPLY_VALUE                = 13,
    EXPECT_E2E_METHOD_REPLY_BAD                  = 14,
    EXPECT_E2E_METHOD_REPLY_UNMODELLED           = 15,
    CALL_SINGLE_DOMAIN_METHO_EXPECT_VALUE        = 16,
    CALL_SINGLE_DOMAIN_METHO_EXPECT_BAD          = 17,
    CALL_SINGLE_DOMAIN_METHO_EXPECT_WORSE        = 18,
    CALL_MULTI_DOMAIN_METHOD_EXPECT_VALUE        = 19,
    CALL_MULTI_DOMAIN_METHOD_EXPECT_BAD          = 20,
    CALL_MULTI_DOMAIN_METHOD_EXPECT_WORSE        = 21,
    CALL_E2E_METHOD_EXPECT_VALUE                 = 22,
    CALL_E2E_METHOD_EXPECT_BAD                   = 23,
    EXPECT_E2E_METHOD_REPLY_CRC_ERROR            = 24
};

#endif
