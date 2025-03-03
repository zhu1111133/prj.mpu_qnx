#ifndef _EVM_FSI_HANDLER_H_
#define _EVM_FSI_HANDLER_H_

#include <vector>
#include "DiagType.h"

#include "gmock/gmock.h"

namespace Diag
{
namespace EvM
{

const uint16_t EVM_FSI_FRAME_SIZE = 128;
const uint16_t EVM_FSI_EVENT_REPORT_SIZE = 3;

class evmFsiHandler
{
public:
    static evmFsiHandler& getInstance();

    MOCK_METHOD(int32_t, init, ());   // called in PRE_INIT
    MOCK_METHOD(void, start, ());     // called in OPTIONAL
    MOCK_METHOD(void, stop, ());      // called in PRE_DEINIT
    MOCK_METHOD(void, join, ());
};

}   // end of namespace EvM
}   // end of namespace Diag

#endif   // _EVM_FSI_HANDLER_H_