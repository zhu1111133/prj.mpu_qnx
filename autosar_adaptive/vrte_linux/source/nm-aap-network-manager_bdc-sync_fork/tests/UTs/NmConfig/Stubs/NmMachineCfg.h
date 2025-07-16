#ifndef NMMACHINECFG_H_INCLUDED
#define NMMACHINECFG_H_INCLUDED

#include "NmChannelConfig.h"
#include <NmConfig.h>
#include "NmNetworkHandleConfig.h"
#include "NmPartialStateMachineConfig.h"

namespace nm
{
class CNmMachineCfg
{
public:
    static void loadNmConfig(NmChannelConfigs& f_nmChannelConfigs,
                             NmPnStateMachineConfigs& f_nmPnStateMachineConfigs,
                             NmNetworkHandleConfigs& f_nmNetworkHandleConfigs)
    {

        f_nmChannelConfigs.emplace_back(
            std::make_shared<CNmChannelConfig>(CNmChannelConfig{
                "192.168.1.10",
            })
        );
        f_nmChannelConfigs.emplace_back(
            std::make_shared<CNmChannelConfig>(CNmChannelConfig{
                "192.168.1.11",
            })
        );
        f_nmPnStateMachineConfigs.emplace_back(
            std::make_shared<CNmPartialStateMachineConfig>(CNmPartialStateMachineConfig{"PN1"})
        );
        f_nmPnStateMachineConfigs.emplace_back(
            std::make_shared<CNmPartialStateMachineConfig>(CNmPartialStateMachineConfig{"PN2"})
        );
        f_nmPnStateMachineConfigs.emplace_back(
            std::make_shared<CNmPartialStateMachineConfig>(CNmPartialStateMachineConfig{"PN3"})
        );

        f_nmNetworkHandleConfigs.emplace_back(
            std::make_shared<CNmNetworkHandleConfig>(CNmNetworkHandleConfig{1})
        );
        f_nmNetworkHandleConfigs.emplace_back(
            std::make_shared<CNmNetworkHandleConfig>(CNmNetworkHandleConfig{2})
        );
        f_nmNetworkHandleConfigs.emplace_back(
            std::make_shared<CNmNetworkHandleConfig>(CNmNetworkHandleConfig{3})
        );
        f_nmNetworkHandleConfigs.emplace_back(
            std::make_shared<CNmNetworkHandleConfig>(CNmNetworkHandleConfig{4})
        );
    }

};
} // namespace nm

#endif // NMMACHINECFG_H
