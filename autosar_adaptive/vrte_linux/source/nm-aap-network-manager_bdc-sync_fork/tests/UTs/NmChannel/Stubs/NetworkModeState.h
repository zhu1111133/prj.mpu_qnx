#ifndef NETWORKMODESTATE_H_INCLUDED
#define NETWORKMODESTATE_H_INCLUDED

#include "NmMessage.h"

#include <ConcreteState.h>

namespace nm
{
class CNetworkModeState : public CConcreteState
{
public:
    explicit CNetworkModeState(const CNmChannelConfig&, CNmMessage&)
    {
    }
    CNetworkModeState(const CNetworkModeState&)
    {
    }
};

} // namespace nm

#endif
