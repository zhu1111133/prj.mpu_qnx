#ifndef MESSAGEID_HPP
#define MESSAGEID_HPP
#include <sstream>

#include <memory>
#include <iostream>
#include <array>
#include <utility>
#include <cstdint>
#include "EventId.hpp"

namespace stm
{
namespace msg_loop
{

enum class MsgId : uint16_t
{
    kOsmState = 0x0092,
    kInitialMachineStsReq = 0x00C0,
    kInitialMachineStsRsp = 0x00C1,
    kStartUpFinishSts = 0x00C2,
    kPmShutdownPrepare,
    kFgmExecutionError = 0x00D1,
    kFgmSetFGState = 0x00E0,
    kFgmFGStateSetResult = 0x00E1,
    kSmFGStateChange = 0x00F0,
    kAliveTokenReq = 0x2202,
    kAliveTokenRsp = 0x2203,
    Count
};

constexpr std::array<std::pair<MsgId, const char*>, static_cast<size_t>(MsgId::Count)> msgidArray = {{
    {MsgId::kOsmState, "kOsmState"},
    {MsgId::kInitialMachineStsReq, "kInitialMachineStsReq"},
    {MsgId::kInitialMachineStsRsp, "kInitialMachineStsRsp"},
    {MsgId::kStartUpFinishSts, "kStartUpFinishSts"},
    {MsgId::kPmShutdownPrepare, "kPmShutdownPrepare"},
    {MsgId::kFgmExecutionError, "kFgmExecutionError"},
    {MsgId::kFgmSetFGState, "kFgmSetFGState"},
    {MsgId::kFgmFGStateSetResult, "kFgmFGStateSetResult"},
    {MsgId::kSmFGStateChange, "kSmFGStateChange"},
    {MsgId::kAliveTokenReq, "kAliveTokenReq"},
    {MsgId::kAliveTokenRsp, "kAliveTokenRsp"},
}};

inline std::ostringstream& operator<<(std::ostringstream& out, const MsgId& msgId)
{
    const std::ios::fmtflags ostFlag(out.flags());

    for (const auto& pair : msgidArray) {
        if (pair.first == msgId) {
            out << pair.second;
            out.flags(ostFlag);  // Restore original flags
            return out;
        }
    }

    out << std::hex << static_cast<uint32_t>(msgId) << " : need defined in " << __builtin_FILE();
    out.flags(ostFlag);  // Restore original flags
    return out;
}

}  // namespace msg_loop
}  // namespace stm


#endif  //MESSAGEID_HPP
