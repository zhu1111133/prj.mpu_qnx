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

/// @file      FunctionGroupState.cpp
/// @brief     The FunctionGroupState implementation
/// @copyright 2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation
/// @author    Anjana Devi Narayanan

#include "ara/core/promise.h"
#include "ara/exec/function_group_state.h"
#include "ara/exec/state_client.h"
#include "ara_exec_state_client/FuncGroupChecker.hpp"
#include "ara_exec_state_client/MemoryPool.hpp"

namespace ara
{
namespace exec
{

/* RULECHECKER_comment(2, 1, check_static_object_dynamic_initialization, "This implementation is safe because it does not depend on the order in which constructors and initializers are called.", true); */
// coverity[autosar_cpp14_m3_4_1_violation] Cannot reduce scope because it cannot be defined as a member variable of FunctionGroupState
static std::mutex s_functionGroupStateMutex;

FunctionGroupState::FunctionGroupState(const exm::utils::PmrString& fgNamePath, const exm::utils::PmrString& fgsNamePath)
        : m_fgShortNamePath(fgNamePath, ara::exec::ExecStateClientMemoryPool::get().get_memory_resource()),
          m_fgsShortNamePath(fgsNamePath, ara::exec::ExecStateClientMemoryPool::get().get_memory_resource())
{
}

FunctionGroupState::FunctionGroupState(FunctionGroupState&& other) noexcept
        : m_fgShortNamePath(std::move(other.m_fgShortNamePath)), m_fgsShortNamePath(std::move(other.m_fgsShortNamePath))
{
}

FunctionGroupState& FunctionGroupState::operator=(FunctionGroupState&& other) noexcept
{
    if (this != &other)
    {
        m_fgShortNamePath = std::move(other.m_fgShortNamePath);
        m_fgsShortNamePath = std::move(other.m_fgsShortNamePath);
    }

    return *this;
}

bool FunctionGroupState::operator==(const FunctionGroupState& other) const noexcept
{
    return (m_fgsShortNamePath == other.m_fgsShortNamePath);
}

FunctionGroupState::~FunctionGroupState() noexcept = default;

bool FunctionGroupState::operator!=(const FunctionGroupState& other) const noexcept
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

core::Result<FunctionGroupState>
FunctionGroupState::Create(const FunctionGroup& functionGroup, ara::core::StringView metaModelIdentifier) noexcept
{
    std::lock_guard<std::mutex> lock(s_functionGroupStateMutex);

    exm::utils::PmrString functionGroupName{
            functionGroup.GetFunctionGroupNamePath(), ara::exec::ExecStateClientMemoryPool::get().get_memory_resource()};
    exm::utils::PmrString functionGroupStateName{metaModelIdentifier, ara::exec::ExecStateClientMemoryPool::get().get_memory_resource()};

    // coverity[autosar_cpp14_a15_5_2_violation] std::abort() is called in pipc_sa functions. It will be fix by COM team #59996.
    exm::state_client::FuncGroupChecker checker{};
    if (checker.Init() == exm::StdReturnType::GENERAL_ERROR)
    {
        ::ara::exec::FunctionGroupState functionGroupState{functionGroupName, functionGroupStateName};
        return core::Result<FunctionGroupState>::FromValue(std::move(functionGroupState));
    }
    else
    {
        auto rv = checker.TryValidateFGStateForGrp(
                functionGroupStateName.c_str(), functionGroupName.c_str()); // method to validate the FgState
        if (rv == ::exm::StdReturnType::OK) // required check to ensure that the parameters sent to the Create method are the ones we expect
        {
            ::ara::exec::FunctionGroupState functionGroupState{functionGroupName, functionGroupStateName};
            return core::Result<FunctionGroupState>::FromValue(std::move(functionGroupState));
        }
        else if (rv == ::exm::StdReturnType::INVALID_STATE)
        {
            return core::Result<FunctionGroupState>::FromError(ara::exec::ExecErrc::kMetaModelError);
        }
        else
        {
            return core::Result<FunctionGroupState>::FromError(ara::exec::ExecErrc::kGeneralError);
        }
    }
}

} // namespace exec
} // namespace ara