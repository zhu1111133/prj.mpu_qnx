#ifndef _DIAG_FSI_HANDLER_H_
#define _DIAG_FSI_HANDLER_H_

#include <vector>
#include "DiagType.h"

#include "gmock/gmock.h"

typedef struct fsiData
{
    uint8_t src;
    uint8_t msg_id;
    std::vector<uint8_t> data;
} FsiData;

class DiagFsiHandler
{
public:
    static DiagFsiHandler& getInstance();
    MOCK_METHOD1(processFsiMsg, void(FsiData));
    MOCK_METHOD2(sendFsiMsg, void(uint8_t, std::vector<uint8_t>));
};

#endif   // _DIAG_FSI_HANDLER_H_