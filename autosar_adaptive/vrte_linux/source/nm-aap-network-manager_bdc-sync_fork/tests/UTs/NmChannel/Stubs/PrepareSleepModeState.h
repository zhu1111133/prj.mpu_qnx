#ifndef PREPARESLEEPMODESTATE_H_INCLUDED
#define PREPARESLEEPMODESTATE_H_INCLUDED

#include <ConcreteState.h>

namespace nm
{
class CPrepareSleepModeState : public CConcreteState
{
public:
    explicit CPrepareSleepModeState(const double)
    {
    }
    CPrepareSleepModeState(const CPrepareSleepModeState&)
    {
    }
};

} // namespace nm

#endif
