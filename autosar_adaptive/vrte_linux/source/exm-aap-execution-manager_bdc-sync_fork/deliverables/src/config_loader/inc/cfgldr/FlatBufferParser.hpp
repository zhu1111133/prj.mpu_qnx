//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2022 by DENSO Corporation. All rights reserved.
//
// This file is property of DENSO Corporation. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
//
/// @file      FlatBufferParser.hpp
/// @brief     Definition of the Flatbuffer parser class
/// @copyright DENSO Corporation 2022
/// @author    David Bogdan
//=============================================================================

#ifndef FBS_PARSER_HPP_INCLUDED
#define FBS_PARSER_HPP_INCLUDED

#include "cfgldr/IConfigLoaderDriver.hpp"
#include "utils/StdReturnType.hpp"

#include <map>
#include <string>

#include "flatcfg/flatcfg.h"
#include "cfgldr/ar-21-11/exm_flatcfg_generated.h"


namespace exm
{
namespace cfgldr
{

class FlatBufferParser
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
    /// @param[in] groupName The shortname of the mode group
    /// @return ModeGroup*
    /// @retval NULL no node with that shortname exists
    const EXMFlatBuffer::ModeGroup* getModeGroupNode(const IConfigLoaderDriver::ShortName& groupName);

    /// @brief Retrieves all the Process shortnames
    /// @param[out] container A container where to store the short names
    /// @return StdReturnType
    /// @retval OK OK
    /// @retval GENERAL_ERROR Parser is not operational
    StdReturnType getProcessShortNames(IConfigLoaderDriver::ShortNames& container);

    /// @brief Retrieves all the Mode Group shortnames
    /// @param[out] container A container where to store the short names
    /// @return StdReturnType
    /// @retval OK OK
    /// @retval GENERAL_ERROR Parser is not operational
    StdReturnType getModeGroupShortNames(IConfigLoaderDriver::ShortNames& container);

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

    std::unique_ptr<flatcfg::FlatCfg>  flatCfg;
    ara::core::Vector<ara::core::String> swClusters;

    std::map < std::string, unsigned > clusterMap;
    std::map < std::string, const EXMFlatBuffer::Process* > processMap;
    std::map < std::string, const EXMFlatBuffer::ModeGroup* > modeGroupMap;

    unsigned loadedCluster;
};

}
}

#endif