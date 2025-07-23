//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2021-2022 by DENSO CORPORATION. All rights reserved.
//
// This file is property of DENSO CORPORATION. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

#ifndef CONFIG_READER_H_INCLUDED
#define CONFIG_READER_H_INCLUDED

#include <LogManager.h>
#include <ara/core/string.h>
#include <ara/core/vector.h>
#include <config_types.h>

namespace nm
{
/// \defgroup Enumerations Enum classes
/// @{
//=================================================================================================
/// EErrorCode enum class for config file error codes
///
/// EErrorCode returned by methods of the CConfigReader class.
//-------------------------------------------------------------------------------------------------
enum class EErrorCode : uint8_t
{
    ok = 0x00U,         ///< The config file is valid and can be opened, or can be loaded.
    cannotOpen,         ///< The config file cannot be opened.
    cannotStartParsing, ///< Cannot start parsing.
    invalidFormat,      ///< The config file is in invalid format.
};
/// @}

//=================================================================================================
/// CConfigReader class for reading config file and each config parameter values.
///
/// CConfigReader attempts to load the config parameters in the .bin config file. Config parameters
/// are read and loaded in load_* functions. Range checks and data validation are performed before
/// storing the values in their corresponding structs.
//-------------------------------------------------------------------------------------------------
class CConfigReader
{
public:
    constexpr CConfigReader() = default; ///< Constructor of CConfigReader class
    ~CConfigReader()          = default; ///< Destructor of CConfigReader class

    // rule of five
    CConfigReader(const CConfigReader&)            = delete;
    CConfigReader(CConfigReader&&)                 = delete;
    CConfigReader& operator=(const CConfigReader&) = delete;
    CConfigReader& operator=(CConfigReader&&)      = delete;

    //=============================================================================================
    /// Loads the parameters from the config file
    ///
    /// \param[out] f_machineDesign struct of MachineDesign
    /// \param[out] f_nmInstantiation struct vector of NmInstantiation
    /// \param[out] f_udpNmCluster struct vector of UdpNmCluster
    /// \param[out] f_system struct of System
    /// \param[out] f_pncMapping struct vector of PncMapping
    /// \return ok if the config file was loaded, otherwise the config file could not be loaded
    ///
    /// Read the configuration file.
    /// If the read fails or the data in the configuration file is not valid, NM execution will not continue.
    //---------------------------------------------------------------------------------------------
    static EErrorCode loadConfig(CMachineDesignConfig& f_machineDesign,
                                 ara::core::Vector<CNmInstantiationConfig>& f_nmInstantiation,
                                 ara::core::Vector<CUdpNmClusterConfig>& f_udpNmCluster,
                                 CSystemConfig& f_system,
                                 ara::core::Vector<CPncMappingConfig>& f_pncMapping);
};
extern CConfigReader configReader;
} // namespace nm

#endif