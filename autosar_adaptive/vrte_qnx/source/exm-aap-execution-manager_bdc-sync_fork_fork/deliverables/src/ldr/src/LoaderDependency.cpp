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

/// @file      LoaderDependency.cpp
/// @brief     Dependency class Implementation
/// @author

#include "ldr/LoaderDependency.hpp"

#include "utils/c/string.hpp" //wrapper to prevent direct inclusion of libc headers

namespace exm
{
namespace ldr
{
Dependency::Dependency() : id(INVALID_ID), type(Type::RUNNING) {}

int8_t Dependency::init(const id_t id_, Dependency::Type type_)
{
    if (INVALID_ID == id_)
    {
        return -1;
    }

    id = id_;

    type = type_;

    return 0;
}

} // namespace ldr
} // namespace exm
