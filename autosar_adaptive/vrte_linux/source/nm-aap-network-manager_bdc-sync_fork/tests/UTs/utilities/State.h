#ifndef NMSTATE_H
#define NMSTATE_H

namespace nm
{
enum class ENetworkMode
{
    busSleep = 0,
    prepareBusSleep,
    network,
    size
};

/// @brief: CState Interface
class CState
{
public:
    virtual void initialize() = 0;
    virtual void terminate() = 0;
    virtual ENetworkMode onEntry(const bool networkRequested = false)                    = 0;
    virtual ENetworkMode process(const bool, const bool) = 0;
    virtual void onNmMessageSent() = 0;
    virtual void onNmPnRequestedStateUpdate(const bool) = 0;
    virtual ~CState()                                                                    = default;
};

} // namespace nm

#endif
