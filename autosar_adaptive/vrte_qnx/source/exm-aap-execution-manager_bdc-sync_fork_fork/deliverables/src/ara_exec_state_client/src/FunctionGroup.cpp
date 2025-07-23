//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2018 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// @file      FunctionGroup.cpp
/// @brief     The FunctionGroup implementation
/// @copyright Robert Bosch GmbH  2018
/// @author    Anjana Devi Narayanan

#include "ara/core/array.h"
#include "ara/core/promise.h"
#include "ara/core/string.h"
#include "ara/exec/function_group.h"
#include "ara/exec/state_client.h"
#include "ara_exec_state_client/FuncGroupChecker.hpp"
#include "ara_exec_state_client/MemoryPool.hpp"

namespace ara
{
namespace exec
{

/* RULECHECKER_comment(2, 1, check_static_object_dynamic_initialization, "This implementation is safe because it does not depend on the order in which constructors and initializers are called.", true); */
// coverity[autosar_cpp14_m3_4_1_violation] Cannot reduce scope because it cannot be defined as a member variable of FunctionGroup
static std::mutex s_functionGroupMutex;

FunctionGroup::FunctionGroup(FunctionGroup&& other) noexcept
{
    m_shortNamePath = std::move(other.m_shortNamePath);
}

FunctionGroup& FunctionGroup::operator=(FunctionGroup&& other) noexcept
{
    if (this != &other)
    {
        m_shortNamePath = std::move(other.m_shortNamePath);
    }
    return *this;
}

bool FunctionGroup::operator==(const FunctionGroup& other) const noexcept
{
    return (m_shortNamePath == other.m_shortNamePath);
}

FunctionGroup::~FunctionGroup() noexcept = default;

bool FunctionGroup::operator!=(const FunctionGroup& other) const noexcept
{
    return !(*this == other);
}

ara::core::StringView FunctionGroup::GetFunctionGroupNamePath() const
{
    return ara::core::StringView(m_shortNamePath);
}

FunctionGroup::FunctionGroup(const exm::utils::PmrString& shortNamePath)
        : m_shortNamePath(shortNamePath, ara::exec::ExecStateClientMemoryPool::get().get_memory_resource())
{
}

core::Result<FunctionGroup> FunctionGroup::Create(ara::core::StringView metaModelIdentifier) noexcept
{
    std::lock_guard<std::mutex> lock(s_functionGroupMutex);

    exm::utils::PmrString fgNameStr{metaModelIdentifier, ara::exec::ExecStateClientMemoryPool::get().get_memory_resource()};

    exm::state_client::FuncGroupChecker checker{};
    if (checker.Init() == exm::StdReturnType::GENERAL_ERROR)
    {
        return core::Result<FunctionGroup>::FromValue(std::move(FunctionGroup(fgNameStr)));
    }
    else
    {
        auto rv = checker.TryValidateFgName(fgNameStr.c_str()); // method to validate the FG name
        if (rv == ::exm::StdReturnType::OK) // required check to ensure that the parameters sent to the Create method are the ones we expect
        {
            return core::Result<FunctionGroup>::FromValue(std::move(FunctionGroup(fgNameStr)));
        }
        else if (rv == ::exm::StdReturnType::INVALID_STATE)
        {
            return core::Result<FunctionGroup>::FromError(ara::exec::ExecErrc::kMetaModelError);
        }
        else
        {
            return core::Result<FunctionGroup>::FromError(ara::exec::ExecErrc::kGeneralError);
        }
    }
}

} // namespace exec
} // namespace ara
