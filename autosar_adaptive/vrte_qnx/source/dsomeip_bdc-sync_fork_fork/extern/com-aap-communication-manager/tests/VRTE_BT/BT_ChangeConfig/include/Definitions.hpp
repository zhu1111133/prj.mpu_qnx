//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2023 by DENSO CORPORATION and Robert Bosch GmbH.
// All rights reserved.
//
// This file is property of DENSO CORPORATION and Robert Bosch GmbH. Any
// unauthorized copy, use or distribution is an offensive act against
// international law and may be prosecuted under federal law. Its content is
// company confidential.
//=============================================================================

#ifndef BT_CHANGECONFIG_SCAPY_DEFINITIONS_HPP
#define BT_CHANGECONFIG_SCAPY_DEFINITIONS_HPP

#include "ara/com/types.h"

const ara::com::InstanceIdentifier changeConfigProxyInstance("SOMEIP:17");
const ara::com::InstanceIdentifier changeConfigSkeletonInstance("SOMEIP:16");

/**
 * @brief Requests that can be send to the scapy machine.
 */
enum RequestType : uint8_t
{
    OFFER_SERVICE          = 1,
    EXPECT_EVENT_SUBSCRIBE = 2,
    SEND_EVENT             = 3,
    EXPECT_METHOD_CALL     = 4,
    STOP_OFFER_SERVICE     = 5,
    EXPECT_OFFER_SERVICE   = 6,
    SEND_EVENT_SUBSCRIBE   = 7,
    EXPECT_SEND_EVENT      = 8,
    SEND_METHOD            = 9
};

#endif
