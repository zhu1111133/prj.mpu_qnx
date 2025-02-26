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

/// @file      MachineFGdData.hpp
/// @brief     Type Definition: MachineFG
/// @copyright 2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation
/// @author    Andreea Matis

#ifndef UTILS_MACHINEFGDATA_HPP_INCLUDED
#define UTILS_MACHINEFGDATA_HPP_INCLUDED

#include "utils/PrimaryConfig.hpp"

namespace exm
{
struct MachineFgData
{
    char MachineFG[exm::utils::MAXSIZE_FUNC_GROUP_OR_STATE_ARPATH]{""};
    char StartupState[exm::utils::MAXSIZE_FUNC_GROUP_OR_STATE_ARPATH]{""};
};
} // namespace exm

#endif // UTILS_MACHINEFGDATA_HPP_INCLUDED