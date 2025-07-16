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
/// @file      ConfigLoader.cpp
/// @brief     Definition of ConfigLoader
/// @copyright 2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation
/// @author    Arnaud Riess

#ifndef CFGLDR_PROCESSCONFIG_HPP_INCLUDED
#define CFGLDR_PROCESSCONFIG_HPP_INCLUDED

#include "utils/PrimaryConfig.hpp"
#include "utils/StdReturnType.hpp"
#include "utils/String.hpp"
#include "utils/vector.hpp"

namespace exm
{
namespace cfgldr
{

class ProcessConfig
{
public:
    uint32_t coreMask = 0U; ///< core mask

    utils::String<utils::MAX_LENGTH_OF_PATH> exeArPath{}; ///< executable path
    utils::String<utils::MAX_LENGTH_OF_PATH> exeName{};   ///< executable name
    utils::String<100> exeVersion{};                      ///< executable version
    utils::String<utils::MAX_LENGTH_OF_PATH> ArPath{};    ///< ar path

    utils::String<utils::MAXSIZE_SECPOL_TYPE_NAME> secPolTypeName{}; ///< security policy type name

    utils::String<100> processFCAffiliation{}; ///< process role

    uid_t uid = 0U; ///< uid
    gid_t gid = 0U; ///< gid

    utils::vector<gid_t, utils::MAX_SUPPLEMENTARY_GROUPS> sgids{}; ///< supplementary group ids

    bool reportsProcessState = true; ///< reports process state
    bool isOneShot = false;          ///< is oneshot
    bool isSetUid = false;           ///< is set uid
    bool isSetGid = false;           ///< is set gid
};

} /* namespace cfgldr */
} /* namespace exm */
#endif
