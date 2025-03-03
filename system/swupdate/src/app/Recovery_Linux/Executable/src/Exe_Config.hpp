

/// ==============================================================================
/// C O P Y R I G H T
/// ------------------------------------------------------------------------------
/// Copyright (c) 2023 by Robert Bosch GmbH. All rights reserved.
///
/// The reproduction, distribution and utilization of this file as
/// well as the communication of its contents to others without express
/// authorization is prohibited. Offenders will be held liable for the
/// payment of damages. All rights reserved in the event of the grant
/// of a patent, utility model or design.
/// ==============================================================================

/// @file         src/app/Recovery_Linux/Executable/src/Exe_Config.hpp
/// @brief
/// @copyright    Robert Bosch GmbH 2023
/// @author       XQU7SGH
/// @version
/// @remarks

#ifndef EXE_CONFIG_HPP
#define EXE_CONFIG_HPP

#include "typesdefine.hpp"

using bosch::bsw::String;

static const String MasterSocCfg =
    ""
    "{\n"
    "  \"SocIP\": \"10.43.0.28\",\n"
    "  \"McuIP\": \"10.43.0.147\",\n"
    "  \"SocPort\": 5001,\n"
    "  \"McuPort\": 5001,\n"
    "  \"SocVariant\": 1\n"
    "}";

static const String SalveSocCfg =
    ""
    "{\n"
    "  \"SocIP\": \"10.43.0.29\",\n"
    "  \"McuIP\": \"10.43.0.148\",\n"
    "  \"SocPort\": 5001,\n"
    "  \"McuPort\": 5001,\n"
    "  \"SocVariant\": 2\n"
    "}";

static const String DebugSocCfg =
    ""
    "{\n"
    "  \"SocIP\": \"127.0.0.1\",\n"
    "  \"McuIP\": \"127.0.0.1\",\n"
    "  \"SocPort\": 5002,\n"
    "  \"McuPort\": 5001,\n"
    "  \"SocVariant\": 2\n"
    "}";

#endif  //EXE_CONFIG_HPP
