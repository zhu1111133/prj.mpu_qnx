#ifndef _DIAG_INC_HANDLER_H_
#define _DIAG_INC_HANDLER_H_

#include <vector>
#include "DiagType.h"

#include "gmock/gmock.h"

class DiagIncHandler
{
public:
    static DiagIncHandler& getInstance();

    MOCK_METHOD4(sendIncMsg, bool(bool, uint8_t, uint8_t, std::vector<uint8_t>));
    // bool sendIncMsg(bool async, uint8_t dest, uint8_t msg_id, std::vector<uint8_t> msg_data, string channel = CHAN_NAME_DIAGNOSTIC);
};

#endif