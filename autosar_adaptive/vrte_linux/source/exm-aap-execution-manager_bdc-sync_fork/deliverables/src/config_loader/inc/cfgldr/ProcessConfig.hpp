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
/// @file      ConfigLoader.cpp
/// @brief     Definition of ConfigLoader
/// @copyright Robert Bosch GmbH  2018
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

    utils::String<utils::MAX_LENGTH_OF_PATH> exeArPath; ///< executable path
    utils::String<utils::MAX_LENGTH_OF_PATH> exeName;   ///< executable name
    utils::String<100> exeVersion;                      ///< executable version
    utils::String<utils::MAX_LENGTH_OF_PATH> ArPath; ///< ar path

    utils::String<utils::MAXSIZE_SECPOL_TYPE_NAME> secPolTypeName; ///< security policy type name

    utils::String<100> processFCAffiliation; ///< process role

    uid_t uid = 0U; ///< uid
    gid_t gid = 0U; ///< gid

    utils::vector<gid_t, utils::MAX_SUPPLEMENTARY_GROUPS> sgids; ///< supplementary group ids

    bool reportsProcessState = true; ///< reports process state
    bool isOneShot = false;          ///< is oneshot

};

} /* namespace cfgldr */
} /* namespace exm */
#endif
