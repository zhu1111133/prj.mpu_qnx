#ifndef SHUTDOWN_P1_REQ_MSG_H_INCLUDED
#define SHUTDOWN_P1_REQ_MSG_H_INCLUDED

#include "inc/IMessage.hpp"
#include "inc/msg_protocol/rawdata/RawDataProtocol.h"

namespace stm
{
namespace ipc
{

class ShutdownP1ReqMsg : public InEIncMessage
{
public:
    ShutdownP1ReqMsg()
    :InEIncMessage{MessageId::SHUTDOWN_P1_REQ}
    {}
    ~ShutdownP1ReqMsg() noexcept = default; /*PRQA S 2135*/
    void deserialize(IFdbMsgParser &parser) override
    {
        auto& raw_parser = static_cast<CFdbRawMsgParser&>(parser);  /*PRQA S 3076*/
        raw_parser.deserializer()
            >> _sub_id;
    }
private:
    uint8_t _sub_id{0xFF};
};

}  // namespace inc
}  // namespace stm


#endif  // PINGREPLYMSG_H_INCLUDED
