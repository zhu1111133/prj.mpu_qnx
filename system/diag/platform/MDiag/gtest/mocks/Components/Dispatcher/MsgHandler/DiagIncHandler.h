#ifndef _DIAG_INC_HANDLER_H_
#define _DIAG_INC_HANDLER_H_

#include "DiagType.h"
#include "Dispatcher.h"
#include "ara/core/future.h"
#include "ara/core/string.h"
#include "gmock/gmock.h"
#include <vector>

namespace Diag {
namespace MDiag {

enum SendIncStatus : uint8_t {
    POSITIVE_RESP = 0u,
    NEGATIVE_RESP,
    FAILURE
};

class DiagIncHandler
{
public:
    static DiagIncHandler& getInstance();

    MOCK_METHOD(SendIncStatus, sendIncMsg, (uint8_t, uint8_t, const std::vector<uint8_t>&, std::vector<uint8_t>&));
};
} // namespace MDiag
} // namespace Diag
#endif