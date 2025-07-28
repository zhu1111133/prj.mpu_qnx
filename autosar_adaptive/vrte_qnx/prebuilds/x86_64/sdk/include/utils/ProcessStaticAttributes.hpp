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
/// @file      ProcessStaticAttributes.hpp
/// @brief     attributes of a process
/// @author    Anjana Devi Narayanan
//====================================================================================
#ifndef PROCESSSTATICATTRIBUTES_HPP_INCLUDED
#define PROCESSSTATICATTRIBUTES_HPP_INCLUDED

#include "PrimaryConfig.hpp"
#include "StdReturnType.hpp"
#include "String.hpp"
#include "vector.hpp"
#include "ExecInstanceAttr.hpp"

namespace exm
{
namespace utils
{
using exeString = utils::String<utils::MAX_LENGTH_OF_PATH>;
using wdString = utils::String<utils::MAX_DIR_SIZE>;
/// @brief Contains all necessary attributes to spawn a Process.
class ProcessStaticAttributes
{
public:
    AppInstId appId{};                   ///< app inst ID
    exeString execName{};                ///< process name
    exeString execPath{};                ///< process path
    wdString execCwd{};                  ///< process working directory
    const char** execArgv{};             ///< process arguments list
    uint32_t argvCount{};                ///< arguments count
    const char** execEnvVars{};          ///< environment variable list
    uint32_t envCount{};                 ///< environment variable count
    ExecInstanceAttr execInstAttrinfo{}; ///< process attributes
};

} // namespace utils
} // namespace exm

#endif