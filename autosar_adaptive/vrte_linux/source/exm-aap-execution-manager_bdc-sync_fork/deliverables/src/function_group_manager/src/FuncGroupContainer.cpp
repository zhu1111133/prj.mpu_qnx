//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2018 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// @file      FuncGroupContainer.cpp
/// @brief     Function Group Container Implementation
/// @copyright Robert Bosch GmbH  2018
/// @author    Christopher Schwager


#include "fgm/FuncGroupContainer.hpp"

#include "log/Debug.hpp"

namespace exm
{
namespace fgm
{

FuncGroupContainer::FuncGroupContainer(AppInstanceController &appInstanceCtrler,
        fga::IFuncGroupStaticDataAccessor &staticDataAccssr,
        rep::ICriticalError& setErrorReporter) :
        functionGroups(), nextFreeFunctionGroupIndex(0U), appInstanceController(
                appInstanceCtrler), staticDataAccessor(staticDataAccssr), funcGroupFinderGuard(), errorReporter(
                setErrorReporter)
{
    // intentionally left empty
}

FuncGroupContainer::~FuncGroupContainer()
{
    // intentionally left empty
}

StdReturnType FuncGroupContainer::GetFuncGroupInstance(const FuncGroupId &group,
        FuncGroup** funcGroup)
{

    StdReturnType result = StdReturnType::GENERAL_ERROR;
    uint32_t index = 0U;
    bool indexAvailable = false;

    {
        LOCK_REPORT(funcGroupFinderGuard,errorReporter,StdReturnType::FATAL_ERROR,"FGM::FuncGroupContainer::GetFuncGroupInstance() - Mutex lock failed");
        if (StdReturnType::OK != GetIndexOfFunctionGroupInstance(group, &index))
        {
            result = CreateNewFunctionGroup(group, &index);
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
        *funcGroup = &functionGroups[index];
        result = StdReturnType::OK;
    }

    return result;
}

// private

StdReturnType FuncGroupContainer::GetIndexOfFunctionGroupInstance(
        const FuncGroupId &group, uint32_t * const index)
{
    StdReturnType rv = StdReturnType::GENERAL_ERROR;

    for (uint32_t i = 0U; i < config::noOfSupportedFunctionGroups; i++)
    {
        if (functionGroups[i].GetFuncGroupId() == group)
        {
            *index = i;
            rv = StdReturnType::OK;
            break;
        }
    }

    return rv;
}

StdReturnType FuncGroupContainer::CreateNewFunctionGroup(
        const FuncGroupId &group, uint32_t * const index)
{
    StdReturnType rv = StdReturnType::GENERAL_ERROR;

    if (nextFreeFunctionGroupIndex >= config::noOfSupportedFunctionGroups)
    {
        log::Log(Severity::WARN, "FGM::FuncGroupContainer::CreateNewFunctionGroup() - No more space for an additional FuncGroup");
        return StdReturnType::INSUFFICIENT_RESOURCES;
    }
    rv = functionGroups[nextFreeFunctionGroupIndex].Init(group,
            &appInstanceController, &staticDataAccessor, &errorReporter);
    if (StdReturnType::OK != rv)
    {
        log::Log(Severity::WARN, "FGM::FuncGroupContainer::CreateNewFunctionGroup() - Could not init the FuncGroup");
    }
    else
    {
        *index = nextFreeFunctionGroupIndex;
        nextFreeFunctionGroupIndex++;
        rv = StdReturnType::OK;
    }

    return rv;
}

} /* namespace fgm */
} /* namespace exm */
