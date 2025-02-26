//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2021-2022 by DENSO CORPORATION. All rights reserved.
//
// This file is property of DENSO CORPORATION. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

#include "ara/core/array.h"
#include "flatcfg/flatcfg.h"

#include <NmFlatConfigReader.h>
#include <config_reader.h>
#include <fstream>

namespace nm
{
EErrorCode CConfigReader::loadConfig(CMachineDesignConfig& f_machineDesign,
                                     ara::core::Vector<CNmInstantiationConfig>& f_nmInstantiation,
                                     ara::core::Vector<CUdpNmClusterConfig>& f_udpNmCluster,
                                     CSystemConfig& f_system,
                                     ara::core::Vector<CPncMappingConfig>& f_pncMapping)
{
    // Load flatbuffers::vrte::NM
    flatcfg::FlatCfg nmFlatCfg(flatbuffers::vrte::NM{});

    // Get Machines(root entry points) for NM
    ara::core::Result<ara::core::Vector<ara::core::String>> listMachines = nmFlatCfg.getSwClusterList();

    // Check Machines
    if (!listMachines)
    {
        nm::s_logManager.getLogger()->LogFatal()
            << CLogPrefix{__func__, __FILE__, __LINE__} << "Could not get machine list!";
        return EErrorCode::cannotOpen;
    }

    if (listMachines.Value().empty())
    {
        nm::s_logManager.getLogger()->LogFatal()
            << CLogPrefix{__func__, __FILE__, __LINE__} << "Machine list is empty!";
        return EErrorCode::cannotStartParsing;
    }

    ara::core::String machinesToLoad                      = listMachines.Value()[0UL];
    ara::core::Result<std::shared_ptr<void>> configResult = nmFlatCfg.load(machinesToLoad);
    if (!configResult)
    {
        nm::s_logManager.getLogger()->LogFatal()
            << CLogPrefix{__func__, __FILE__, __LINE__} << "Error loading machine!";
        return EErrorCode::cannotStartParsing;
    }

    // Convert the loaded data to a usable flatbuffers-structure
    const NMFlatBuffer::NMEcuCfg* nmFb = NMFlatBuffer::GetNMEcuCfg(configResult.Value().get());

    if (nmFb == nullptr)
    {
        nm::s_logManager.getLogger()->LogFatal() << CLogPrefix{__func__, __FILE__, __LINE__} << "Error GetNMEcuCfg()!";
        return EErrorCode::cannotStartParsing;
    }

    // Collect loaded data for NM Config
    CNmFlatConfigReader nmFlatCfgReader(f_machineDesign, f_nmInstantiation, f_udpNmCluster, f_system, f_pncMapping);
    if (!nmFlatCfgReader.collectNmConfig(nmFb))
    {
        return EErrorCode::invalidFormat;
    }

    nm::s_logManager.getLogger()->LogDebug()
        << CLogPrefix{__func__, __FILE__, __LINE__} << "NM configuration file successfully loaded.";
    return EErrorCode::ok;
}

} // namespace nm
