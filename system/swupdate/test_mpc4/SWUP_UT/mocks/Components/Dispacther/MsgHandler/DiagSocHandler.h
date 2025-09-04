#ifndef _DIAG_SOC_HANDLER_H_
#define _DIAG_SOC_HANDLER_H_

#include <vector>
#include "DiagType.h"

#include "gmock/gmock.h"


class DiagSocHandler
{
    friend void receiveSocIncMsg(DiagSocHandler* pDiagSocHandler);

public:
    static DiagSocHandler& getInstance();

    MOCK_METHOD4(sendSocIncMsg, void(uint8_t, uint8_t, uint16_t, std::vector<uint8_t>));
};

#endif