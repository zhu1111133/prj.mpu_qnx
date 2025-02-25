#ifndef MESSAGE_SH_HPP
#define MESSAGE_SH_HPP

#include "message.hpp"

namespace stm
{

using msg_loop::MessageOneWayBase;
namespace evt
{

class AliveTokenReq : public MessageOneWayBase
{
public:
    AliveTokenReq()
    : MessageOneWayBase{MsgId::kAliveTokenReq}
    {
    }

    ~AliveTokenReq() noexcept = default;    /*PRQA S 2135*/
};

class AliveTokenRsp : public MessageOneWayBase
{
public:
    explicit AliveTokenRsp(const std::string& f_name)
    : MessageOneWayBase{MsgId::kAliveTokenRsp}
    , _name{f_name}
    {
    }

    ~AliveTokenRsp() noexcept = default;    /*PRQA S 2135*/

    std::string getReponseCompoentName() const
    {   
        return _name;
    }
private:
    std::string _name;
};


}  // namespace evt
}  // namespace stm
#endif  //MESSAGE_ETH_HPP
