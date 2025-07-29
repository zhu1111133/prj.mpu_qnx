#ifndef NMCONFIGVALIDATOR_H_INCLUDED
#define NMCONFIGVALIDATOR_H_INCLUDED

#include <gmock/gmock.h>
#include <ara/core/string.h>
#include <ara/core/vector.h>
#include <config_types.h>
#include <functional>

namespace nm
{

///@brief Class for checking NM configuration according to Autosar specifications.
class CNmConfigValidator
{
public:
    CNmConfigValidator(){}

    MOCK_CONST_METHOD2(checkValidation, bool(const ara::core::String&, const int32_t));
    MOCK_CONST_METHOD2(checkValidation, bool(const ara::core::String&, const uint32_t));
    MOCK_CONST_METHOD2(checkValidation, bool(const ara::core::String&, const double));
    MOCK_CONST_METHOD2(checkValidation, bool(const ara::core::String&, const ara::core::String&));
    MOCK_CONST_METHOD2(checkValidation, bool(const ara::core::String&, const bool));
    MOCK_CONST_METHOD5(checkValidation, bool(CMachineDesignConfig&,
                                        ara::core::Vector<CNmInstantiationConfig>&,
                                        ara::core::Vector<CUdpNmClusterConfig>&,
                                        CSystemConfig&,
                                        ara::core::Vector<CPncMappingConfig>&));

};

///@brief Classes to customize checks for the Autosar specification
class CNmConfigValidatorExt : public CNmConfigValidator
{
public:
    CNmConfigValidatorExt() : CNmConfigValidator()
    {
    }
    template<typename T>
    bool checkValidation(const ara::core::String f_path, T f_value) const
    {
        if(m_checkValidator){
            return m_checkValidator->checkValidation(f_path, f_value);
        }
        return true;
    }
    bool checkValidation(CMachineDesignConfig& f_machineDesign,
                            ara::core::Vector<CNmInstantiationConfig>& f_nmInstantiation,
                            ara::core::Vector<CUdpNmClusterConfig>& f_udpNmCluster,
                            CSystemConfig& f_system,
                            ara::core::Vector<CPncMappingConfig>& f_pncMapping) const
    {
        if(m_checkValidator){
            return m_checkValidator->checkValidation(f_machineDesign, f_nmInstantiation, f_udpNmCluster,
                                        f_system, f_pncMapping);
        }
        return true;
    }
    static std::unique_ptr<CNmConfigValidator> m_checkValidator;
};

} // namespace nm

#endif
