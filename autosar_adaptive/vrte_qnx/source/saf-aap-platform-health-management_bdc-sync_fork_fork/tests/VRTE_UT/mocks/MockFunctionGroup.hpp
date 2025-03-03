//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// \copyright (c) 2021-2024, Robert Bosch GmbH and ETAS GmbH. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

#ifndef MOCKFUNCTIONGROUP_HPP_INCLUDED
#define MOCKFUNCTIONGROUP_HPP_INCLUDED

#include <ara/core/core_error_domain.h>
#include <ara/exec/function_group.h>

#include <utility>

#include "gmock/gmock.h"
#include "utils/PrimaryConfig.hpp"

namespace ara
{
namespace exec
{

bool s_mockFGCreationSuccessCondition{true};

FunctionGroup::~FunctionGroup() noexcept
{
}

ara::core::Result<FunctionGroup> FunctionGroup::Create(ara::core::StringView f_metaModelIdentifier) noexcept
{
    // As we can only store exm::utils::MAXSIZE_FUNC_GROUP_OR_STATE_NAME chars, we just take the first part of
    // metaModelIdentifier.
    exm::utils::PmrString fgNameStr{f_metaModelIdentifier.substr(0, exm::utils::MAXSIZE_FUNC_GROUP_OR_STATE_NAME)};
    ara::core::Result<FunctionGroup> result{FunctionGroup(fgNameStr)};
    if (!s_mockFGCreationSuccessCondition)
    {
        result.EmplaceError(ara::core::CoreErrc::kInvalidArgument);
    }

    return result;
}

FunctionGroup::FunctionGroup(const exm::utils::PmrString& shortNamePath) : m_shortNamePath(shortNamePath)
{
}

FunctionGroup::FunctionGroup(FunctionGroup&& other) noexcept : m_shortNamePath(other.m_shortNamePath)
{
    other.m_shortNamePath.assign(exm::utils::MAXSIZE_FUNC_GROUP_OR_STATE_NAME, 0);
}

FunctionGroup& FunctionGroup::operator=(FunctionGroup&& other) noexcept
{
    m_shortNamePath = other.m_shortNamePath;
    other.m_shortNamePath.assign(exm::utils::MAXSIZE_FUNC_GROUP_OR_STATE_NAME, 0);
    return (*this);
}

bool FunctionGroup::operator==(FunctionGroup const& other) const noexcept
{
    return (m_shortNamePath == other.m_shortNamePath);
}

bool FunctionGroup::operator!=(FunctionGroup const& other) const noexcept
{
    return !(*this == other);
}

ara::core::StringView FunctionGroup::GetFunctionGroupNamePath() const
{
    return ara::core::StringView(m_shortNamePath);
}

}  // namespace exec
}  // namespace ara

#endif
