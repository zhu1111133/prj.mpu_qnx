#ifndef SLEEPMODESTATE_H_INCLUDED
#define SLEEPMODESTATE_H_INCLUDED
#include "gmock/gmock.h"
#include <ConcreteState.h>

namespace nm
{
class CSleepModeState : public CConcreteState
{
public:
    CSleepModeState()
    {
    }
    CSleepModeState(const CSleepModeState&)
    {
    }
};

} // namespace nm

#endif
