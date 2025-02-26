//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
/// @copyright (c) 2018 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
//
/// @file      FuncGroupChecker.hpp
/// @brief     Definition of FuncGroupChecker
/// @copyright Robert Bosch GmbH  2018
/// @author    Arnaud Riess

#ifndef FuncGroupChecker_HPP_INCLUDED
#define FuncGroupChecker_HPP_INCLUDED

#include "cfgldr/IConfigLoaderDriver.hpp"

namespace exm
{
namespace cfgldr
{
/// @brief Class FuncGroupChecker
class FuncGroupChecker
{
public:
    /// @brief Constructor
    /// @param cfgDrv ConfigLoaderDriver to access ecucfg ModeGroup content.
    FuncGroupChecker(cfgldr::IConfigLoaderDriver& cfgDrv);

    /// @brief Destructor
    ~FuncGroupChecker();

    /// @brief copy construction not needed
    FuncGroupChecker(const FuncGroupChecker&) = delete;

    /// @brief copy assignment not needed
    FuncGroupChecker& operator=(const FuncGroupChecker&) = delete;

    /// @brief move constructor not needed
    FuncGroupChecker( FuncGroupChecker&&) = delete;

    /// @brief move assignment not needed
    FuncGroupChecker& operator=( FuncGroupChecker&&) = delete;

    /// @brief Tries to extract the function group name if it exists.
    /// @param[in] fg_path Path of the function group.
    /// @param[out] short_name Extracted function group name
    /// @return StdReturnType
    /// @retval StdReturnType::OK path is existing
    /// @retval Any other values: path was not existing or some errors occured
    StdReturnType TryExtractFgNameIfExists(const char* fg_path, IConfigLoaderDriver::ShortName& short_name);

    /// @brief Tries to extract the function group state name if it exists.
    /// @param[in] metaModelIdStr function group state name as per provided metalmodelidentifier
    /// @param[in] fgName the fnction group name as passed through FunctionGroup Instance
    /// @param[out] state_name Extracted function group state name.
    /// @return StdReturnType
    /// @retval StdReturnType::OK function group state is valid
    /// @retval Any other values: function group state is invalid or some errors occured
    StdReturnType TryValidateFGStateForGrp(const char* metaModelIdStr, IConfigLoaderDriver::ShortName& state_name, const char* fgName);

private:
    cfgldr::IConfigLoaderDriver& cfgDrv;

    /// @brief Tries to extract the short name(function group name/function group state name) from the provided [autosar] path.
    /// @param[in] fg_path Path of the function group.
    /// @param[out] short_name Extracted function group name.
    /// @return StdReturnType
    /// @retval StdReturnType::OK path is existing
    /// @retval Any other values: path was not existing or some errors occured
    static StdReturnType TryExtractNameFromPath(const char* fg_path, IConfigLoaderDriver::ShortName& short_name);


    /// @brief Tries to look for the extracted function group name in the ModeGroup list from the model
    /// @param[in] short_name extracted function name.
    /// @param[out] short_names Vector of modegroup short names.
    /// @return StdReturnType
    /// @retval StdReturnType::OK function group is existing in the modegroup list
    /// @retval Any other values: function group was not existing in the modegroup list or some errors occured
    static StdReturnType TrySearchInShortNames(IConfigLoaderDriver::ShortName& short_name, IConfigLoaderDriver::ShortNames& short_names);

}; // class FuncGroupChecker
} // namespace cfgldr
} // namespace exm
#endif
