/**
 **********************************************************************************************************************
 *
 * COPYRIGHT RESERVED, Robert Bosch GmbH, 2019. All rights reserved.
 * The reproduction, distribution and utilization of this document as well as the communication of its contents to
 * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
 * All rights reserved in the event of the grant of a patent, utility model or design.
 *
 **********************************************************************************************************************
 */

#ifndef _DISPACTHER_H_
#define _DISPACTHER_H_

#include "gmock/gmock.h"

class Dispacther
{
public:
    static Dispacther &getInstance();

    MOCK_METHOD(bool, dispatchIncMsg, (uint8_t src, uint8_t msg_id, uint16_t id, std::vector<uint8_t> data));
    MOCK_METHOD(bool, sendIncMsg, (bool async, uint8_t dest, uint8_t msg_id, uint16_t id, std::vector<uint8_t> msg_data));
    MOCK_METHOD(void, registerCallback, (uint8_t src, uint8_t msg_id, uint16_t id, void *refPtr, std::function<bool(void *, uint8_t, std::vector<uint8_t>)> cbk));
};

#endif
