#ifndef SHUTDOWN_RSP_P2_DONE_MSG_H_INCLUDED
#define SHUTDOWN_RSP_P2_DONE_MSG_H_INCLUDED

#include "inc/IMessage.hpp"
#include "inc/msg_protocol/rawdata/RawDataProtocol.h"

namespace stm
{
namespace ipc
{

class GetProxyMCUModeRspMsg : public InEIncMessage
{
public:
    uint8_t GetSysMode() const
    {
        return _proxy_mode;
    }
    GetProxyMCUModeRspMsg()
    :InEIncMessage{MessageId::GET_PROXY_MCU_MODE_RSP}
    {}
    ~GetProxyMCUModeRspMsg() noexcept = default; /*PRQA S 2135*/
    void deserialize(IFdbMsgParser &parser) override
    {
        auto& raw_parser = static_cast<CFdbRawMsgParser&>(parser);  /*PRQA S 3076*/
        raw_parser.deserializer()
            >> _proxy_mode;
    }
private:
    uint8_t _proxy_mode{0xFF};
};

}  // namespace inc
}  // namespace stm

#endif  // SHUTDOWN_RSP_P2_DONE_MSG_H_INCLUDED
