#ifndef CONFIG_MANAGER_H_INCLUDED
#define CONFIG_MANAGER_H_INCLUDED

#include <ara/core/string.h>
#include <ara/core/vector.h>
#include <config_types.h>

#include "gmock/gmock.h"

namespace nm
{
class CConfigManager
{
public:
    MOCK_METHOD0(getMachineDesiginConfig, CMachineDesignConfig());
    MOCK_METHOD0(getNmInstantiation, ara::core::Vector<CNmInstantiationConfig>());
    MOCK_METHOD0(getUdpNmCluster, ara::core::Vector<CUdpNmClusterConfig>());
    MOCK_METHOD0(getSystemConfig, CSystemConfig());
    MOCK_METHOD0(getPncMapping, ara::core::Vector<CPncMappingConfig>());

};

extern CConfigManager s_configManager;
} // namespace nm

#endif