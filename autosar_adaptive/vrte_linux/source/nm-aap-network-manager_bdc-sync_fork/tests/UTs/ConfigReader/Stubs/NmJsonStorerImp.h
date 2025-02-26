#ifndef NMJSONSTORERIMP_H_INCLUDED
#define NMJSONSTORERIMP_H_INCLUDED

#include <LogManager.h>
#include <NmConfigDefaultValueProvider.h>
#include <NmConfigValidator.h>
#include <ara/core/map.h>
#include <ara/core/string.h>
#include <ara/core/vector.h>
#include <config_types.h>
#include <functional>

namespace nm
{
class CNmJsonStorerImp : public bosch::vrte::json::JsonStorerInterface
{
public:
    CNmJsonStorerImp(const CNmConfigValidator&,
                     const CNmConfigDefaultValueProvider&,
                     CMachineDesignConfig& f_machineDesign,
                     ara::core::Vector<CNmInstantiationConfig>& f_nmInstantiation,
                     ara::core::Vector<CUdpNmClusterConfig>& f_udpNmCluster,
                     CSystemConfig& f_system,
                     ara::core::Vector<CPncMappingConfig>& f_pncMapping):
                        JsonStorerInterface(),
                        m_machineDesignObject(f_machineDesign),
                        m_nmInstantiationObject(f_nmInstantiation),
                        m_udpNmClusterObject(f_udpNmCluster),
                        m_systemObject(f_system),
                        m_pncMappingObject(f_pncMapping)
    {
        dummy = f_system.dummy;
    }
    virtual ~CNmJsonStorerImp(){}

    bool complementUnspecifiedConfigs()
    {
        return (dummy != 3);
    }

public:
    CMachineDesignConfig& m_machineDesignObject;
    ara::core::Vector<CNmInstantiationConfig>& m_nmInstantiationObject;
    ara::core::Vector<CUdpNmClusterConfig>& m_udpNmClusterObject;
    CSystemConfig& m_systemObject;
    ara::core::Vector<CPncMappingConfig>& m_pncMappingObject;
};
} // namespace nm

// for Stub std::ifstream and std::istream
#define ifstream ifstreamNM
#define istream istreamNM
#endif