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
/// @file      IFlatBufferParser.hpp
/// @brief     Interface for flat buffer parser
/// @copyright 2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation
/// @author    Adrian Pass

#ifndef IFBS_PARSER_HPP_INCLUDED
#define IFBS_PARSER_HPP_INCLUDED

#include "cfgldr/IConfigLoaderDriver.hpp"
#include "utils/StdReturnType.hpp"

#include "flatcfg/flatcfg.h"
#include "cfgldr/ar-21-11/exm_flatcfg_generated.h"

namespace exm
{
namespace cfgldr
{

class IFlatBufferParser
{
public:
    IFlatBufferParser() = default;

    virtual ~IFlatBufferParser() = default;

    // rule of five
    IFlatBufferParser(const IFlatBufferParser&) = delete;
    IFlatBufferParser(IFlatBufferParser&&) = delete;
    IFlatBufferParser& operator=(const IFlatBufferParser&) = delete;
    IFlatBufferParser& operator=(IFlatBufferParser&&) = delete;

    /// @brief Retrieves the machine node
    /// @return Machine*
    /// @retval NULL no node exists
    virtual const EXMFlatBuffer::Machine* getMachineNode() = 0;

    /// @brief Retrieves the process node based on its shortname
    /// @param[in] processName The shortname of the process
    /// @return Process*
    /// @retval NULL no node with that shortname exists
    virtual const EXMFlatBuffer::Process* getProcessNode(const IConfigLoaderDriver::ShortName& processName) = 0;

    /// @brief Retrieves the mode Group node based on its shortname
    /// @param[in] groupName The arpath of the mode group
    /// @return ModeGroup*
    /// @retval NULL no node with that arpath exists
    virtual const EXMFlatBuffer::ModeGroup* getModeGroupNode(const IConfigLoaderDriver::AutosarArPath& groupName) = 0;

    /// @brief Retrieves the Execution Management process node
    /// @return Process*
    /// @retval NULL no node exists
    virtual const EXMFlatBuffer::Process* getEmProcessNode() = 0;

    /// @brief Retrieves all the Process shortnames
    /// @param[out] container A container where to store the short names
    /// @return StdReturnType
    /// @retval OK OK
    /// @retval GENERAL_ERROR Parser is not operational
    virtual StdReturnType getProcessShortNames(IConfigLoaderDriver::ShortNames& container) = 0;

    /// @brief Retrieves all the Mode Group AUTOSAR paths
    /// @param[out] container A container where to store the AR paths
    /// @return StdReturnType
    /// @retval OK OK
    /// @retval GENERAL_ERROR Parser is not operational
    virtual StdReturnType getModeGroupARPaths(IConfigLoaderDriver::FGsArPathList& container) = 0;

    /// @brief Checks if the parser can be used
    /// @return bool
    /// @retval true true
    /// @retval false false
    virtual StdReturnType isOperational() = 0;

    /// @brief Reloads the configuration after it has been modified
    /// @return StdReturnType
    /// @retval OK OK
    /// @retval FATAL_ERROR Could not load the new configuration
    virtual StdReturnType reloadConfiguration() = 0;
};

} // namespace cfgldr

} // namespace exm
#endif