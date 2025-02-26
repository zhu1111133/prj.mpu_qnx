//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2021-2023 by DENSO CORPORATION. All rights reserved.
//
// This file is property of DENSO CORPORATION. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

#ifndef NM_FLAT_CONFIG_READER_H_INCLUDED
#define NM_FLAT_CONFIG_READER_H_INCLUDED

#include "NMFlatBuffer/nm_flatcfg_generated.h"

#include <LogManager.h>
#include <NmConfigValidator.h>
#include <ara/core/string.h>
#include <ara/core/vector.h>
#include <config_types.h>

namespace nm
{
/// @brief: Reading FlatConfig file for NM
class CNmFlatConfigReader
{
public:
    explicit CNmFlatConfigReader(CMachineDesignConfig& f_machineDesign,
                                 ara::core::Vector<CNmInstantiationConfig>& f_nmInstantiation,
                                 ara::core::Vector<CUdpNmClusterConfig>& f_udpNmCluster,
                                 CSystemConfig& f_system,
                                 ara::core::Vector<CPncMappingConfig>& f_pncMapping);
    ~CNmFlatConfigReader()
    {
    }
    // rule of five
    CNmFlatConfigReader()                                      = delete;
    CNmFlatConfigReader(const CNmFlatConfigReader&)            = delete;
    CNmFlatConfigReader(CNmFlatConfigReader&&)                 = delete;
    CNmFlatConfigReader& operator=(const CNmFlatConfigReader&) = delete;
    CNmFlatConfigReader& operator=(CNmFlatConfigReader&&)      = delete;

    //=============================================================================================
    /// Collect NmConfig data from NMFlatBuffer::NMEcuCfg
    ///
    /// \param[in] f_nmFb pointer to struct of NMEcuCfg
    /// \return result (true: success, false: failure)
    //---------------------------------------------------------------------------------------------
    bool collectNmConfig(const NMFlatBuffer::NMEcuCfg* f_nmFb);

private:
    bool collectMachineDesign(const NMFlatBuffer::NMEcuCfg* f_nmFb);
    bool collectNmInstantiation(const NMFlatBuffer::NMEcuCfg* f_nmFb);
    bool collectUdpNmCluster(const NMFlatBuffer::NMEcuCfg* f_nmFb);
    bool collectSystem(const NMFlatBuffer::NMEcuCfg* f_nmFb);
    // check validation and set value(if it is invalid value, set default value)
    template<typename T>
    void setValue(const ara::core::String& f_path, T& f_dst, const T f_value, const T f_defaultValue);
    // check validation and set value
    template<typename T>
    bool setValue(const ara::core::String& f_path, T& f_dst, const T f_value);
    // check validation
    template<typename T>
    bool checkValidation(const ara::core::String& f_path, const T f_target);
    // check nullptr(if target is null, output Fatal log)
    template<typename T>
    static inline bool isNullPtrFatal(const T* f_target, const char* f_path);

private:
    CMachineDesignConfig& m_machineDesignObject;
    ara::core::Vector<CNmInstantiationConfig>& m_nmInstantiationObject;
    ara::core::Vector<CUdpNmClusterConfig>& m_udpNmClusterObject;
    CSystemConfig& m_systemObject;
    ara::core::Vector<CPncMappingConfig>& m_pncMappingObject;
    const CNmConfigValidatorExt m_configValidator;
};

} // namespace nm

#endif