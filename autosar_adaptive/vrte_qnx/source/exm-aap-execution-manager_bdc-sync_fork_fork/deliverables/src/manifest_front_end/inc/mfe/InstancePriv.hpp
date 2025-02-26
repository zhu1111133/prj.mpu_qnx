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

/// @file      InstancePriv.hpp
/// @brief     Holds all the instances and its attributes in the system and state information
/// @copyright 2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation
/// @author

#ifndef INSTANCEPRIV_HPP_INCLUDED
#define INSTANCEPRIV_HPP_INCLUDED

#include "ldr/Arguments.hpp"
#include "ldr/Defs.hpp"
#include "ldr/LoaderDependency.hpp"
#include "ldr/EnvVars.hpp"
#include "ldr/Instance.hpp"
#include "ldr/StateMachine.hpp"
#include "mfe/ManifestFrontEndConfig.hpp"

#include "utils/c/stdio.hpp"  //wrapper to prevent direct inclusion of libc headers
#include "utils/c/string.hpp" //wrapper to prevent direct inclusion of libc headers

#include <pthread.h>
#include <unistd.h>

namespace exm
{
namespace mfe
{
/// @class InstancePriv
/// @brief Class responsible to hold all the instances and its attributes in the system and state information.
/// @warning Object of this class must only be instantiated in the mfe::Database::instanceObj[] array. It is forbidden to instantiate it at
/// an other place!

class InstancePriv
{
public:
    InstancePriv();            ///< @brief InstancePriv Constructor
    ~InstancePriv() = default; ///< @brief InstancePriv Destructor

    /// @brief No copy constructor / assignment operator needed.
    InstancePriv(const InstancePriv&) = delete;

    /// @brief No copy constructor / assignment operator needed.
    InstancePriv& operator=(const InstancePriv&) = delete;

    // rule of five
    InstancePriv(InstancePriv&&) = delete;
    InstancePriv& operator=(InstancePriv&&) = delete;

    /// @brief Returns the name of an Instance
    /// @return Name of the instance
    const char* get_name()
    {
        return staticData.get_instance_name();
    }

    /// @brief get the instance
    /// @return Reference to the instance
    ldr::Instance& getInstance()
    {
        return this->staticData;
    }

    uint8_t is_name_matching(const char* name); ///< @brief Match the instance name passed with the object instance name

    ldr::Instance staticData{}; ///< @brief This is used to get the data from public instance interface
};

} /* namespace mfe */
} /* namespace exm */
#endif /* INSTANCEPRIV_HPP */
