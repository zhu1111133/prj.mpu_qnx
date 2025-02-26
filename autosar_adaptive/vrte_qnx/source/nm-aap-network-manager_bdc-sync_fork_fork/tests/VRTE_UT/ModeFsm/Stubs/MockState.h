#ifndef NM_MOCKSTATE_H_INCLUDED
#define NM_MOCKSTATE_H_INCLUDED
#include <State.h>
#include <gmock/gmock.h>

namespace nm
{
class CMockState : public CState
{
public:
    MOCK_METHOD0(initialize, void());
    MOCK_METHOD0(terminate, void());
    MOCK_METHOD1(onEntry, ENetworkMode(const bool));
    MOCK_METHOD2(process, ENetworkMode(const bool, const bool));
    MOCK_METHOD0(onNmMessageSent, void());
    MOCK_METHOD1(onNmPnRequestedStateUpdate, void(const bool));
};

} // namespace nm

#endif
