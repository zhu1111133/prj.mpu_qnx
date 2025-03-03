#ifndef MESSAGEID_HPP
#define MESSAGEID_HPP
#include <sstream>

#include <cstdint>
#include "EventId.hpp"

namespace stm
{
namespace msg_loop
{

/// Enumeration with all message IDs
enum class MsgId : uint16_t
{


    kOsmState = 0x0092,

    kInitialMachineStsReq = 0x00C0,
    kInitialMachineStsRsp = 0x00C1,
    kStartUpFinishSts  = 0x00C2,

    kPmShutdownPrepare,
    kFgmExecutionError = 0x00D1,

    kFgmSetFGState = 0x00E0,
    kFgmFGStateSetResult = 0x00E1,

    kSmFGStateChange = 0x00F0,

    kAliveTokenReq = 0x2202,
    kAliveTokenRsp = 0x2203,
};

inline std::ostringstream& operator<<(std::ostringstream& out, const MsgId& msgId)
{
    const std::ios::fmtflags ostFlag(out.flags());  /*PRQA S 3840*/
    static std::map<MsgId, std::string> msgidStr =       /*PRQA S 2328*/
        {
            {MsgId::kOsmState,"kOsmState"},
            {MsgId::kInitialMachineStsReq, "kInitialMachineStsReq"},
            {MsgId::kInitialMachineStsRsp, "kInitialMachineStsRsp"},
            {MsgId::kAliveTokenReq, "kAliveTokenReq"},
            {MsgId::kAliveTokenRsp, "kAliveTokenRsp"},
            {MsgId::kStartUpFinishSts, "kStartUpFinishSts"},
            {MsgId::kFgmExecutionError, "kFgmExecutionError"},
            {MsgId::kFgmFGStateSetResult, "kFgmFGStateSetResult"},
            {MsgId::kSmFGStateChange, "kSmFGStateChange"},
            {MsgId::kFgmSetFGState, "kFgmSetFGState"},
        };

    if (msgidStr.count(msgId) != 0) {
        out << msgidStr[msgId];
    }
    else {
        out << std::hex << uint32_t(msgId) << " :need defined in " << __builtin_FILE(); /*PRQA S 3082*/
    }

    std::ignore = out.flags(ostFlag);
    return out;
}

}  // namespace msg_loop
}  // namespace stm


#endif  //MESSAGEID_HPP
