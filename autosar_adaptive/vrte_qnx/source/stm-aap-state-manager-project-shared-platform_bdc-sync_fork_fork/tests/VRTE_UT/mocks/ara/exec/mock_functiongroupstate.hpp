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

#ifndef MOCKFUNCTIONGROUPSTATE_HPP_INCLUDED
#define MOCKFUNCTIONGROUPSTATE_HPP_INCLUDED

#include "utils/PrimaryConfig.hpp"
#include "gmock/gmock.h"
#include <ara/core/core_error_domain.h>
#include <ara/exec/function_group_state.h>
#include <utility>

namespace ara
{
namespace exec
{

bool mockFGStateCondition{false};

FunctionGroupState::~FunctionGroupState() noexcept {}

ara::core::Result<FunctionGroupState> FunctionGroupState::Create(const FunctionGroup&  functionGroup,
                                                                 ara::core::StringView f_metaModelIdentifier) noexcept
{
    // As we can only store exm::utils::MAXSIZE_FUNC_GROUP_OR_STATE_NAME chars, we just take the first part of
    // metaModelIdentifier.
    exm::utils::PmrString fgNameStr{
        functionGroup.GetFunctionGroupNamePath().substr(0, exm::utils::MAXSIZE_FUNC_GROUP_OR_STATE_NAME)};
    exm::utils::PmrString fgsNameStr{f_metaModelIdentifier.substr(0, exm::utils::MAXSIZE_FUNC_GROUP_OR_STATE_NAME)};
    ara::core::Result<FunctionGroupState> result{FunctionGroupState(fgNameStr, fgsNameStr)};
    if (mockFGStateCondition)
    {
        result.EmplaceError(ara::core::CoreErrc::kInvalidArgument);
    }

    return result;
}

FunctionGroupState::FunctionGroupState(const exm::utils::PmrString& fgNamePath,
                                       const exm::utils::PmrString& fgsNamePath)
    : m_fgShortNamePath(fgNamePath)
    , m_fgsShortNamePath(fgsNamePath)
{
}

FunctionGroupState::FunctionGroupState(FunctionGroupState&& other) noexcept
    : m_fgShortNamePath(other.m_fgShortNamePath)
    , m_fgsShortNamePath(other.m_fgsShortNamePath)
{
    other.m_fgShortNamePath.assign(exm::utils::MAXSIZE_FUNC_GROUP_OR_STATE_NAME, 0);
    other.m_fgsShortNamePath.assign(exm::utils::MAXSIZE_FUNC_GROUP_OR_STATE_NAME, 0);
}

FunctionGroupState& FunctionGroupState::operator=(FunctionGroupState&& other) noexcept
{
    m_fgShortNamePath  = other.m_fgShortNamePath;
    m_fgsShortNamePath = other.m_fgsShortNamePath;
    other.m_fgShortNamePath.assign(exm::utils::MAXSIZE_FUNC_GROUP_OR_STATE_NAME, 0);
    other.m_fgsShortNamePath.assign(exm::utils::MAXSIZE_FUNC_GROUP_OR_STATE_NAME, 0);
    return (*this);
}

bool FunctionGroupState::operator==(FunctionGroupState const& other) const noexcept
{
    return ((m_fgShortNamePath == other.m_fgShortNamePath) && (m_fgsShortNamePath == other.m_fgsShortNamePath));
}

bool FunctionGroupState::operator!=(FunctionGroupState const& other) const noexcept
{
    return !(*this == other);
}

ara::core::StringView FunctionGroupState::GetFunctionGroupNamePath() const
{
    return ara::core::StringView(m_fgShortNamePath);
}

ara::core::StringView FunctionGroupState::GetFunctionGroupStateNamePath() const
{
    return ara::core::StringView(m_fgsShortNamePath);
}

}  // namespace exec
}  // namespace ara

#endif
