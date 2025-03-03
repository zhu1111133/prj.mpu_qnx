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

/// @file      EnVariables.hpp
/// @brief     class responsible to create a derived class EnvVars based on ldr::StringTable class
/// @copyright 2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation
/// @author

#ifndef LDR_ENVVARS_HPP_INCLUDED
#define LDR_ENVVARS_HPP_INCLUDED

#include "ldr/StringTable.hpp"
#include "ldr/LoaderConfig.hpp"

namespace exm
{
namespace ldr
{

/// @class EnvVars
/// @brief class responsible to create a derived class EnvVars based on ldr::StringTable class
/// @details Define environment variables passed by Execution Management to an Adaptive Application Instance.
class EnvVars
{
public:
    /// @brief Constructor
    ///    - passes table pointer to base class
    ///    - Initializes the table to empty strings
    EnvVars() {}

    /// @brief destructor
    ~EnvVars() = default;

    /// @brief No copy constructor needed.
    EnvVars(const EnvVars&) = delete;

    /// @brief No copy assignment operator needed.
    EnvVars& operator=(const EnvVars&) = delete;

private:
    /// @brief effective maximum number of arguments
    ldr::StringTable<ENV_STR_MAX, ARG_ENV_SIZE> envvar_table{};
};
} /* namespace ldr */
} /* namespace exm */
#endif
