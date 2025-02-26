#ifndef CONCRETESTATE_H_INCLUDED
#define CONCRETESTATE_H_INCLUDED
#include <ModeFsm.h>
#include <State.h>

namespace nm
{
class CConcreteState : public CState
{
public:
    void initialize() override
    {
    }
    void terminate() override
    {
    }
    ENetworkMode onEntry(const bool) override
    {
        return ENetworkMode::network;
    }
    ENetworkMode process(const bool, const bool) override
    {
        return ENetworkMode::network;
    }
    void onNmMessageSent() override
    {
    }
    void onNmPnRequestedStateUpdate(const bool) override
    {
    }
};

} // namespace nm

#endif
