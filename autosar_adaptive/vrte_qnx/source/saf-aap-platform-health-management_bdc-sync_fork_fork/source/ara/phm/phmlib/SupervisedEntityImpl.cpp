//==============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
/// @copyright (c) 2023 by Robert Bosch GmbH. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//==============================================================================

#include "ara/phm/phmlib/SupervisedEntityImpl.h"

#include <cstring>
#include <sstream>

#include "bosch/vrte/saf/timers/Timers_OsClock.hpp"
#include "flatc/phm_flatcfg_generated.h"
#include "flatcfg/flatcfg.h"

namespace ara
{
namespace phm
{

namespace
{
/// @brief Lookup the interface path for the given instance specifier in loaded flatcfg file
/// @param [in] f_ecuCfg_r Loaded flatcfg file
/// @param [in] f_InstanceSpecifierPath_r The target instance specifier path to find
/// @return Interface Path matching the instance specifier if found, else nullopt
ara::core::Optional<ara::core::String> findInterfacePath(const PHMFlatBuffer::PHMEcuCfg& f_ecuCfg_r,
                                                         const ara::core::String& f_InstanceSpecifierPath_r)
{
    ara::core::Optional<ara::core::String> result{ara::core::nullopt};
    if (nullptr != f_ecuCfg_r.PhmSupervisedEntityInterface())
    {
        for (const auto* element_p : *(f_ecuCfg_r.PhmSupervisedEntityInterface()))
        {
            // Check if the instance specifier of the PhmSupervisedEntityInterface node is the same as the instance
            // specifier of the SupervisedEntityInterface instance
            // NOTE: Tooling ensures that element_p->instanceSpecifier() is a valid pointer -> no check necessary!
            // coverity[cert_exp34_c_violation] PHM.ecucfgdsl PhmSupervisedEntityInterface.instanceSpecifier MANDATORY
            // coverity[dereference] PHM.ecucfgdsl PhmSupervisedEntityInterface.instanceSpecifier MANDATORY
            if (0 == f_InstanceSpecifierPath_r.compare(element_p->instanceSpecifier()->c_str()))
            {
                // coverity[cert_exp34_c_violation] PHM.ecucfgdsl PhmSupervisedEntityInterface.interfacePath MANDATORY
                // coverity[dereference] PHM.ecucfgdsl PhmSupervisedEntityInterface.interfacePath MANDATORY
                result = element_p->interfacePath()->c_str();
                // Only expect one element with the given instance specifier -> break loop immediately
                break;
            }
        }
    }
    return result;
}

}  // namespace

SupervisedEntityImpl::SupervisedEntityImpl(const ara::core::InstanceSpecifier& f_instanceSpecifier_r,
                                           std::unique_ptr<CheckpointIpcClient> f_ipcClient) noexcept(false) :
    k_instanceSpecifierPath(f_instanceSpecifier_r.ToString().data()),
    ipcClient(std::move(f_ipcClient)),
    logger_r(
        bosch::vrte::saf::logging::PhmLogger::getLogger(bosch::vrte::saf::logging::PhmLogger::EContext::supervision))
{
    // coverity[autosar_cpp14_a15_5_2_violation] This warning comes from pipc-sa(external library)
    connectToPhmDaemon();
}

void SupervisedEntityImpl::ReportCheckpoint(ara::phm::Checkpoint f_checkpointId) const noexcept(true)
{
    (void)ipcClient->sendEmplace(bosch::vrte::saf::timers::OsClock::getMonotonicSystemClock(), f_checkpointId);
}

void SupervisedEntityImpl::connectToPhmDaemon(void) noexcept(false)
{
    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] type auto shall not be initialized with {} AUTOSAR.8.5.3A
    const auto supEntityIpcPath = getIpcPath();  // throws exception in case of error getting ipc path
    if (!ipcClient->init(supEntityIpcPath))
    {
        logger_r.LogError() << "Connection to PHM daemon failed, for the SupervisedEntity (" << k_instanceSpecifierPath
                            << ")";
        logger_r.LogDebug() << "Connection to the IPC channel" << supEntityIpcPath
                            << "failed, for the SupervisedEntity (" << k_instanceSpecifierPath << ")";
    }
}

ara::core::String SupervisedEntityImpl::getIpcPath(void) noexcept(false)
{
    ara::core::String ifPath{};
    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] type auto shall not be initialized with {} AUTOSAR.8.5.3A
    const auto resultPair = readConfig(ifPath);
    const bool readingSuccessful{resultPair.first};
    if (readingSuccessful)
    {
        return ifPath;
    }

    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] type auto shall not be initialized with {} AUTOSAR.8.5.3A
    const auto errorMsg = resultPair.second;
    logger_r.LogError() << "Failed to load configuration data for SupervisedEntity (" << k_instanceSpecifierPath
                        << ") with error:" << errorMsg;

    // Prevent construction of SupervisedEntity if failed to load configuration
    throw std::runtime_error(errorMsg.c_str());
}

std::pair<bool, ara::core::String> SupervisedEntityImpl::readConfig(ara::core::String& f_returnIfPath_r) const
    noexcept(false)
{
    flatcfg::FlatCfg flatCfg{flatbuffers::vrte::PHM{}};
    ara::core::Result<ara::core::Vector<ara::core::String>> swClusters{flatCfg.getSwClusterList()};
    if (!swClusters.HasValue())
    {
        // Failed to retrieve list of Software Clusters
        return {false, ara::core::String(swClusters.Error().Message())};
    }
    if (swClusters.Value().empty())
    {
        return {false, "No software cluster found"};
    }
    if (swClusters.Value().size() > 1U)
    {
        // Only 1 Software Cluster needs to be found, as the process should only have access to 1
        // PHM process specific configuration.
        // If more than 1 Software Cluster is found the loaded configuration is ambiguous and might
        // include a configuration for another process, which can use the same instance specifier.
        // This can lead to wrong interface paths, therefore =! 1 is treated as error!
        return {false, "Found more software cluster configurations than expected"};
    }

    // NOTE: No out-of-bounds access possible because it was checked before!
    ara::core::Result<std::shared_ptr<void>> swclusterLoaded{flatCfg.load(swClusters.Value()[0U])};
    if (!swclusterLoaded.HasValue())
    {
        return {false, ara::core::String(swclusterLoaded.Error().Message())};
    }

    std::shared_ptr<void> loadedBuffer_p{swclusterLoaded.Value()};
    const PHMFlatBuffer::PHMEcuCfg* ecuCfg_p{PHMFlatBuffer::GetPHMEcuCfg(loadedBuffer_p.get())};
    if (ecuCfg_p == nullptr)
    {
        return {false, "Failed to allocate flatcfg buffer"};
    }

    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] type auto shall not be initialized with {} AUTOSAR.8.5.3A
    const auto foundInterfacePath = findInterfacePath(*ecuCfg_p, k_instanceSpecifierPath);
    if (!foundInterfacePath)
    {
        f_returnIfPath_r = "";
        return {false, "Could not find Supervised Entity instance specifier in the configuration file"};
    }

    f_returnIfPath_r = *foundInterfacePath;
    return {true, {}};
}

}  // namespace phm
}  // namespace ara
