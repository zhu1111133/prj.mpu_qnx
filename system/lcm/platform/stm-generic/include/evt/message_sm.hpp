#ifndef MESSAGE_SM_HPP
#define MESSAGE_SM_HPP

#include "message.hpp"

namespace stm
{
using msg_loop::MessageOneWayBase;

namespace evt
{

class FGStateChange : public MessageOneWayBase
{
public:
    FGStateChange(const std::string& fgName,const std::string& fgSts)
    : MessageOneWayBase{MsgId::kSmFGStateChange}
    , m_FGState{fgSts}
    , m_FGName{fgName}
    {
    }

    ~FGStateChange() noexcept = default;    /*PRQA S 2135*/

    std::string getFGName() const
    {
        return m_FGName;
    }

    std::string getFGState() const
    {
        return m_FGState;
    }

private:
    std::string m_FGState{};
    std::string m_FGName{};
};


}  // namespace evt
}  // namespace stm
#endif  //MESSAGE_ETH_HPP
