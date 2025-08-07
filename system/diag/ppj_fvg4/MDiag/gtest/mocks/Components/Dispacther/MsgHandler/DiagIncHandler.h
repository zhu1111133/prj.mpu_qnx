#ifndef _DIAG_INC_HANDLER_H_
#define _DIAG_INC_HANDLER_H_

#include <vector>
#include "DiagType.h"
#include "ara/core/future.h"
#include "Dispacther.h"
#include "gmock/gmock.h"

class DiagIncHandler
{
public:
    static DiagIncHandler& getInstance();

    MOCK_METHOD(bool, sendIncMsg, (int, uint8_t, const std::vector<uint8_t>&, std::vector<uint8_t>&));
};

#endif