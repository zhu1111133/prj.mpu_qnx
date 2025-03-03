
#ifndef RAW_DATA_PROTOCOL_H_INCLUDED
#define RAW_DATA_PROTOCOL_H_INCLUDED

#include "inc/IMessage.hpp"

#include "inc/IProtocol.hpp"

#include <vector>

#pragma GCC diagnostic push /*PRQA S 1040*/
#pragma GCC diagnostic ignored "-Wunused-parameter" /*PRQA S 1040*/
#pragma GCC diagnostic ignored "-Wtype-limits"  /*PRQA S 1040*/

#include "CFdbRawMsgBuilder.h"
#include "CFdbSimpleSerializer.h"
#pragma GCC diagnostic pop  /*PRQA S 1040*/

#include "inc/msg_router/MessageRouter.h"

using ipc::fdbus::CFdbRawMsgBuilder;    /*PRQA S 2523*/
using ipc::fdbus::CFdbRawMsgParser; /*PRQA S 2523*/
using ipc::fdbus::CFdbSimpleSerializer; /*PRQA S 2523*/
namespace stm
{
namespace ipc
{

class RawDataProtocol : public Protocol
{
public:
    explicit RawDataProtocol(MessageRouter &router)
    : Protocol{}
    , _router{router}
    {

    }
    ~RawDataProtocol() noexcept override = default;

    bool Parse(uint8_t id, const std::vector<uint8_t> &raw_data) override;
    bool Serialize(IOutMessage &msg, std::vector<uint8_t> &out) override;
private:
    MessageRouter &_router;
};

}  // namespace inc
}  // namespace stm

#endif  // RawDataProtocol_H_INCLUDED
