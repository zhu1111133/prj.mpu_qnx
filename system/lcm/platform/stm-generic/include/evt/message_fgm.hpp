#ifndef MESSAGE_FGM_HPP
#define MESSAGE_FGM_HPP

#include "message.hpp"

namespace stm
{
using msg_loop::MessageOneWayBase;
using msg_loop::MessageAsyncRequestBase;
namespace evt
{

constexpr const uint64_t  EV_FGM_SET_FG_STATE_SUCCESS     = 0;
constexpr const uint64_t  EV_FGM_SET_FG_STATE_FAIL        = 1;
constexpr const uint64_t  EV_FGM_SET_FG_STATE_INVALID     = 2;
constexpr const uint64_t  EV_EH_SET_FG_STATE     = 3;

class FgmFGStateSetResult : public MessageOneWayBase
{
public:
    FgmFGStateSetResult(uint64_t result, const std::string& fgVal)
    : MessageOneWayBase{MsgId::kFgmFGStateSetResult}
    , m_fgmFailedInfo{fgVal}
    , m_fgmFailedType{result}
    {
    }

    ~FgmFGStateSetResult() noexcept = default;  /*PRQA S 2135*/

    uint64_t getFgmResultType() const
    {
        return m_fgmFailedType;
    }

    std::string getFgmResultInfo() const
    {
        return m_fgmFailedInfo;
    }

private:
    std::string  m_fgmFailedInfo{std::string()};
    uint64_t m_fgmFailedType{EV_FGM_SET_FG_STATE_FAIL};
};

class FgmSetFGState : public MessageOneWayBase
{
public:
    explicit FgmSetFGState(const std::string& fgVal)
    : MessageOneWayBase{MsgId::kFgmSetFGState}
    , m_fgSetVal{fgVal}
    {
    }

    ~FgmSetFGState() noexcept = default;    /*PRQA S 2135*/

    std::string getFGSetInfo() const
    {
        return m_fgSetVal;
    }

private:
    std::string m_fgSetVal{std::string()};
};

enum class MachineInitStatus : std::uint8_t {
    MACHINESTATE_TRANSITION_FAIL = 0x00u,
    MACHINESTATE_TRANSITION_SUCCESS = 0x01u,
};

class InitialMachineStateReq : public MessageAsyncRequestBase
{
public:
    InitialMachineStateReq()
    : MessageAsyncRequestBase{MsgId::kInitialMachineStsReq}
    {
    }

    ~InitialMachineStateReq() noexcept = default;   /*PRQA S 2135*/
};

class InitialMachineStateRsp : public MessageOneWayBase
{
public:
    explicit InitialMachineStateRsp(MachineInitStatus sts)
    : MessageOneWayBase{MsgId::kInitialMachineStsRsp}
    , m_initStatus{sts}
    {
    }

    ~InitialMachineStateRsp() noexcept = default;   /*PRQA S 2135*/

    MachineInitStatus getMachineInitStatus() const
    {   
        return m_initStatus;
    }   
private:
    MachineInitStatus m_initStatus{MachineInitStatus::MACHINESTATE_TRANSITION_FAIL};
};

class StartUpFinishSts : public MessageOneWayBase
{
public:
    StartUpFinishSts()
    : MessageOneWayBase{MsgId::kStartUpFinishSts}
    {
    }

    ~StartUpFinishSts() noexcept = default; /*PRQA S 2135*/
};


}  // namespace evt
}  // namespace stm
#endif  //MESSAGE_ETH_HPP
