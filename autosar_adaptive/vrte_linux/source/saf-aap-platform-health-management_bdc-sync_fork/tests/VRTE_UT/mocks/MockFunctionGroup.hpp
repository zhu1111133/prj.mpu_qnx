//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
/// \copyright (c) 2022 by Robert Bosch GmbH. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=============================================================================

#ifndef MOCKFUNCTIONGROUP_HPP_INCLUDED
#define MOCKFUNCTIONGROUP_HPP_INCLUDED

#include <ara/core/core_error_domain.h>
#include <ara/exec/function_group.h>

#include <utility>

#include "gmock/gmock.h"

namespace ara
{
namespace exec
{

bool mockFGCreationSuccessCondition{true};

FunctionGroup::~FunctionGroup() noexcept
{
}

ara::core::Result<FunctionGroup> FunctionGroup::Create(ara::core::StringView metaModelIdentifier) noexcept
{
    ara::core::Result<FunctionGroup> result{FunctionGroup(ara::core::String(metaModelIdentifier.data()))};

    if (!mockFGCreationSuccessCondition)
    {
        result.EmplaceError(ara::core::CoreErrc::kInvalidArgument);
    }

    return result;
}

FunctionGroup::FunctionGroup(ara::core::String shortName) : short_name(shortName)
{
}

FunctionGroup::FunctionGroup(FunctionGroup&& other) noexcept : short_name(other.short_name)
{
    other.short_name = "";
}

FunctionGroup& FunctionGroup::operator=(FunctionGroup&& other) noexcept
{
    short_name = other.short_name;
    other.short_name = "";
    return (*this);
}

bool FunctionGroup::operator==(FunctionGroup const& other) const noexcept
{
    return (short_name == other.short_name);
}

bool FunctionGroup::operator!=(FunctionGroup const& other) const noexcept
{
    return !(*this == other);
}

}  // namespace exec
}  // namespace ara

#endif
