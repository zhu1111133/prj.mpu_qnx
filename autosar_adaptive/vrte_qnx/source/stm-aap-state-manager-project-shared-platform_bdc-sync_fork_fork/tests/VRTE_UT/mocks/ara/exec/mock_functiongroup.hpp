//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2018-2022 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
//
/// @file      tests/VRTE_UT/mocks/ara/exec/mock_functiongroup.hpp
/// @brief     Mock and stub for execution function group
/// @copyright Robert Bosch GmbH 2018-2022
/// @author    VRTE StM Team
//
//=============================================================================

#ifndef MOCKFUNCTIONGROUP_HPP_INCLUDED
#define MOCKFUNCTIONGROUP_HPP_INCLUDED

#include "utils/PrimaryConfig.hpp"
#include "gmock/gmock.h"
#include <ara/core/core_error_domain.h>
#include <ara/exec/function_group.h>
#include <utility>

namespace ara
{
namespace exec
{

bool mockFGCondition{false};

FunctionGroup::~FunctionGroup() noexcept {}

ara::core::Result<FunctionGroup> FunctionGroup::Create(ara::core::StringView f_metaModelIdentifier) noexcept
{
    // As we can only store exm::utils::MAXSIZE_FUNC_GROUP_OR_STATE_NAME chars, we just take the first part of
    // metaModelIdentifier.
    exm::utils::PmrString fgNameStr{f_metaModelIdentifier.substr(0, exm::utils::MAXSIZE_FUNC_GROUP_OR_STATE_NAME)};
    ara::core::Result<FunctionGroup> result{FunctionGroup(fgNameStr)};
    if (mockFGCondition)
    {
        result.EmplaceError(ara::core::CoreErrc::kInvalidArgument);
    }

    return result;
}

FunctionGroup::FunctionGroup(const exm::utils::PmrString& shortNamePath)
    : m_shortNamePath(shortNamePath)
{
}

FunctionGroup::FunctionGroup(FunctionGroup&& other) noexcept
    : m_shortNamePath(other.m_shortNamePath)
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
