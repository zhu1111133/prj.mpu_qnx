#ifndef _EVM_INC_HANDLER_H_
#define _EVM_INC_HANDLER_H_

#include <vector>
#include "DiagType.h"
#include "gmock/gmock.h"

namespace Diag
{
namespace EvM
{

class evmIncHandler
{
public:
    static evmIncHandler& getInstance();
    
    MOCK_METHOD(bool, sendIncMsg, (bool async, uint8_t dest, uint8_t msg_id, std::vector<uint8_t> msg_data));
    // bool sendIncMsg(bool async, uint8_t dest, uint8_t msg_id, std::vector<uint8_t> msg_data, string channel = CHAN_NAME_DIAGNOSTIC);
    MOCK_METHOD0(stop,void());
};

}   // end of namespace EvM
}   // end of namespace Diag

#endif   // _EVM_INC_HANDLER_H_