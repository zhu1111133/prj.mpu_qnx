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

/// @file      FuncGroupContainer.cpp
/// @brief     Function Group Container Implementation
/// @copyright 2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation
/// @author    Christopher Schwager

#include "fgm/FuncGroupContainer.hpp"

#include "log/Debug.hpp"

namespace exm
{
namespace fgm
{
FuncGroupContainer::FuncGroupContainer(
        AppInstanceController& appInstanceCtrler,
        fga::IFuncGroupStaticDataAccessor& staticDataAccssr,
        rep::ICriticalError& setErrorReporter)
        : functionGroups(),
          nextFreeFunctionGroupIndex(0U),
          appInstanceController(appInstanceCtrler),
          staticDataAccessor(staticDataAccssr),
          funcGroupFinderGuard(),
          errorReporter(setErrorReporter),
          // coverity[autosar_cpp14_a15_5_2_violation] std::abort() is called in pipc_sa functions. It will be fix by COM team #59996.
          m_socket()
{
    // intentionally left empty
}

StdReturnType FuncGroupContainer::GetFuncGroupInstance(const FuncGroupId& group, FuncGroup*& funcGroup)
{
    // coverity[autosar_cpp14_a0_1_1_violation:FALSE] This variable is not assigned a value that is never subsequently used.
    StdReturnType result = StdReturnType::GENERAL_ERROR;
    uint32_t index = 0U;
    bool indexAvailable = false;

    {
        LOCK_REPORT(
                funcGroupFinderGuard,
                errorReporter,
                StdReturnType::FATAL_ERROR,
                "FGM::FuncGroupContainer::GetFuncGroupInstance() - Mutex lock failed");
        if (StdReturnType::OK != GetIndexOfFunctionGroupInstance(group, index))
        {
            result = CreateNewFunctionGroup(group, index);
            if (result != StdReturnType::OK)
            {
                log::Log(Severity::WARN, "FGM::FuncGroupContainer::GetFuncGroupInstance() - CreateNewFunctionGroup failed");
                // Return code already set.
            }
            else
            {
                indexAvailable = true;
            }
        }
        else
        {
            // already existing
            indexAvailable = true;
        }
    }

    if (false == indexAvailable)
    {
        // Issue in CreateNewFunctionGroup. Result already set.
    }
    else
    {
        funcGroup = &functionGroups[index];
        result = StdReturnType::OK;
    }

    return result;
}

// private

StdReturnType FuncGroupContainer::GetIndexOfFunctionGroupInstance(const FuncGroupId& group, uint32_t& index)
{
    StdReturnType rv = StdReturnType::GENERAL_ERROR;

    for (uint32_t i = 0U; i < config::noOfSupportedFunctionGroups; i++)
    {
        if (functionGroups[i].GetFuncGroupId() == group)
        {
            index = i;
            rv = StdReturnType::OK;
            break;
        }
    }

    return rv;
}

StdReturnType FuncGroupContainer::CreateNewFunctionGroup(const FuncGroupId& group, uint32_t& index)
{
    // coverity[autosar_cpp14_a0_1_1_violation:FALSE] This variable is not assigned a value that is never subsequently used.
    StdReturnType rv = StdReturnType::GENERAL_ERROR;

    if (nextFreeFunctionGroupIndex >= config::noOfSupportedFunctionGroups)
    {
        log::Log(Severity::WARN, "FGM::FuncGroupContainer::CreateNewFunctionGroup() - No more space for an additional FuncGroup");
        return StdReturnType::INSUFFICIENT_RESOURCES;
    }

    rv = functionGroups[nextFreeFunctionGroupIndex].Init(group, &appInstanceController, &staticDataAccessor, &errorReporter, m_socket);
    if (StdReturnType::OK != rv)
    {
        log::Log(Severity::WARN, "FGM::FuncGroupContainer::CreateNewFunctionGroup() - Could not init the FuncGroup");
    }
    else
    {
        index = nextFreeFunctionGroupIndex;
        nextFreeFunctionGroupIndex++;
        rv = StdReturnType::OK;
    }

    return rv;
}

} /* namespace fgm */
} /* namespace exm */
