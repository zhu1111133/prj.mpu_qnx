#ifndef REPEATMESSAGESUBSTATE_H_INCLUDED
#define REPEATMESSAGESUBSTATE_H_INCLUDED

#include <NmMessage.h>
#include <SubState.h>
#include <gmock/gmock.h>

namespace nm
{
class CRepeatMsgSubState
{
public:
    CRepeatMsgSubState(const double&, const double&, const uint32_t&, CNmMessage&)
    {
    }
    MOCK_METHOD0(initialize, void());
    MOCK_METHOD0(terminate, void());
    MOCK_METHOD0(onEntry, void());
    MOCK_METHOD0(onTimeOutExpiry, void());
    MOCK_METHOD1(process, bool(const bool));
    MOCK_METHOD0(isImmediateSendingCompleted, bool());
    MOCK_CONST_METHOD0(getImmediateSendCounts, uint32_t());
};
} // namespace nm

#endif
