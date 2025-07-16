//====================================================================================
// C O P Y R I G H T
//------------------------------------------------------------------------------------
// © 2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//====================================================================================
//
/// @file      FlatBufferParser.hpp
/// @brief     Definition of the Flatbuffer parser class
/// @copyright 2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation
/// @author    David Bogdan
//====================================================================================

#ifndef FBS_PARSER_HPP_INCLUDED
#define FBS_PARSER_HPP_INCLUDED

#include "cfgldr/IConfigLoaderDriver.hpp"
#include "cfgldr/IFlatBufferParser.hpp"
#include "utils/Mutex.hpp"
#include "utils/StdReturnType.hpp"
#include "utils/PmrTypes.hpp"

#include <map>
#include <string>

#include "flatcfg/flatcfg.h"
#include "cfgldr/ar-21-11/exm_flatcfg_generated.h"

namespace exm
{
namespace cfgldr
{

class FlatBufferParser : public IFlatBufferParser
{
public:
    FlatBufferParser();

    ~FlatBufferParser();

    // rule of five
    FlatBufferParser(const FlatBufferParser&) = delete;
    FlatBufferParser(FlatBufferParser&&) = delete;
    FlatBufferParser& operator=(const FlatBufferParser&) = delete;
    FlatBufferParser& operator=(FlatBufferParser&&) = delete;

    /// @brief Retrieves the machine node
    /// @return Machine*
    /// @retval NULL no node exists
    const EXMFlatBuffer::Machine* getMachineNode();

    /// @brief Retrieves the process node based on its shortname
    /// @param[in] processName The shortname of the process
    /// @return Process*
    /// @retval NULL no node with that shortname exists
    const EXMFlatBuffer::Process* getProcessNode(const IConfigLoaderDriver::ShortName& processName);

    /// @brief Retrieves the mode Group node based on its shortname
    /// @param[in] groupName The arpath of the mode group
    /// @return ModeGroup*
    /// @retval NULL no node with that arpath exists
    const EXMFlatBuffer::ModeGroup* getModeGroupNode(const IConfigLoaderDriver::AutosarArPath& groupName);

    /// @brief Retrieves the Execution Management process node
    /// @return Process*
    /// @retval NULL no node exists
    const EXMFlatBuffer::Process* getEmProcessNode();

    /// @brief Retrieves all the Process shortnames
    /// @param[out] container A container where to store the short names
    /// @return StdReturnType
    /// @retval OK OK
    /// @retval GENERAL_ERROR Parser is not operational
    StdReturnType getProcessShortNames(IConfigLoaderDriver::ShortNames& container);

    /// @brief Retrieves all the Mode Group AUTOSAR paths
    /// @param[out] container A container where to store the AR paths
    /// @return StdReturnType
    /// @retval OK OK
    /// @retval GENERAL_ERROR Parser is not operational
    StdReturnType getModeGroupARPaths(IConfigLoaderDriver::FGsArPathList& container);

    /// @brief Checks if the parser can be used
    /// @return bool
    /// @retval true true
    /// @retval false false
    StdReturnType isOperational();

    /// @brief Reloads the configuration after it has been modified
    /// @return StdReturnType
    /// @retval OK OK
    /// @retval FATAL_ERROR Could not load the new configuration
    StdReturnType reloadConfiguration();

private:
    /// @brief Loads the configuration of a specific software cluster
    /// @param[in] index The index of the software cluster
    /// @return StdReturnType
    /// @retval OK OK
    /// @retval FATAL_ERROR Could not instantiate configuration.
    StdReturnType loadConfiguration(unsigned index);

    /// @brief Loads all possible software clusters into memory
    /// @return StdReturnType
    /// @retval OK OK
    /// @retval FATAL_ERROR Could not retrieve the software clusters
    StdReturnType loadSWClusters();

    /// @brief Constructs the content of the maps
    ///
    /// The function loops through all software clusters and builds the clusterMap
    /// By adding all shortnames from the sw cluster as keys with the same value (the id of the cluster)
    ///
    /// @return StdReturnType
    /// @retval OK OK
    /// @retval GENERAL_ERROR Invalid SW Cluster
    StdReturnType buildClusterMap();

    /// @brief Constructs the process map
    ///
    /// Once a software cluster is loaded, this function is called to map all process
    /// shortnames to their respective nodes.
    ///
    /// @return StdReturnType
    /// @retval OK OK
    StdReturnType buildProcessMap();

    /// @brief Constructs the modeGroup map
    ///
    /// Once a software cluster is loaded, this function is called to map all mode groups
    /// shortnames to their respective nodes.
    ///
    /// @return StdReturnType
    /// @retval OK OK
    StdReturnType buildModeGroupMap();

    const EXMFlatBuffer::EXMEcuCfg* rootNode;

    std::unique_ptr<flatcfg::FlatCfg> flatCfg;
    // This is initialized by calling flatCfg->getSwClusterList() which returns ara::core::Vector
    utils::PmrVector<utils::PmrString> m_swClusters;

    /// @brief A mutex to prevent multiple threads deleting the internal maps (in case another thread is already reading it)
    exm::utils::Mutex m_mapAccessMutex{};

    utils::PmrMap<utils::PmrString, unsigned int> m_clusterMap;
    utils::PmrMap<utils::PmrString, const EXMFlatBuffer::Process*> m_processMap;
    utils::PmrMap<utils::PmrString, const EXMFlatBuffer::ModeGroup*> m_modeGroupMap;
    ara::core::Result<std::shared_ptr<void>> configResult{ara::core::Result<std::shared_ptr<void>>::FromValue(nullptr)};

    unsigned loadedCluster{};
};

} // namespace cfgldr
} // namespace exm

#endif
