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

/// @file      AppInstId.hpp
/// @brief     Type Definition: AppInstId
/// @author    Christopher Schwager

#ifndef UTILS_IAPPINSTID_HPP_INCLUDED
#define UTILS_IAPPINSTID_HPP_INCLUDED

#include "utils/Dependency.hpp"
#include "utils/PrimaryConfig.hpp"
#include "utils/vector.hpp"
#include <cstdint>

namespace exm
{
/// @brief Representation of an Application Instance as Identifier
enum class AppInstId : int16_t
{
    INVALID = -1,      ///< Invalid Application Instance ID
    FIRST_VALID_ID = 0 ///< First valid Application Instance ID
};

using AppInstIds = utils::vector<AppInstId, utils::PROCESS_MAX>; ///< List of application identifiers
using DependenciesWithAppId = utils::vector<utils::Dependency<AppInstId>, utils::MAX_PROCESS_DEPENDENCY>; ///< List of dependencies
using ResolversWithAppId = utils::vector<utils::Dependency<AppInstId>, utils::MAX_PROCESS_RESOLVER>;      ///< List of resolvers

namespace app_inst_id
{

/// @brief Returns the Application Instance Identifier by ID
/// @param id   Instance ID in the form of a signed integer
/// @return AppInstId
inline AppInstId FromId(int32_t id)
{
    return static_cast< // PRQA S 3013 #  The enum is used as a type safe integer. We evaluated
                        // different options, such as storing the integer in a class. However we
                        // would need the class to be fully constexpr compatible, as we need the
                        // associated constants such as INVALID and co. to be compile time
                        // evaluated, as otherwise we have a race between the global constructors at
                        // runtime. However making the class fully constexpr compatible makes gcc
                        // consider the class to be an aggregate type. There however is an arcane
                        // flag in gcc called -Waggregate-return which was meant to forbid returning
                        // structs from functions in legacy C. gcc however marks modern C++
                        // aggregates the exact same way and thus if you have that flag set, it
                        // accidentally fires. Therefore the best solution for now is to simply keep
                        // the enum.
            AppInstId>(id);
}
} // namespace app_inst_id

} /* namespace exm */

#endif
