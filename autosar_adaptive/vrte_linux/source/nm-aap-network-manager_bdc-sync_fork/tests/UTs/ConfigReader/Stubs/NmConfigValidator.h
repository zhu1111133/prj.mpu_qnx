#ifndef NMCONFIGVALIDATOR_H_INCLUDED
#define NMCONFIGVALIDATOR_H_INCLUDED

#include <ara/core/map.h>
#include <ara/core/string.h>
#include <ara/core/vector.h>
#include <config_types.h>

namespace nm
{
class CNmConfigValidator
{
public:
    CNmConfigValidator(){}
    virtual ~CNmConfigValidator(){}
    bool checkValidation(CMachineDesignConfig& ,
                        ara::core::Vector<CNmInstantiationConfig>& ,
                        ara::core::Vector<CUdpNmClusterConfig>& ,
                        CSystemConfig& f_system,
                        ara::core::Vector<CPncMappingConfig>& ) const
    {
        // m_system.dummy = 4
        return (f_system.dummy != 4);
    }
};

class CNmConfigValidatorExt : public CNmConfigValidator
{
public:
    CNmConfigValidatorExt() : CNmConfigValidator(){}
    ~CNmConfigValidatorExt(){}
};

} // namespace nm

#endif