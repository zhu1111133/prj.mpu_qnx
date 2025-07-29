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
/// @file      FuncGroupRequestContainer.cpp
/// @brief     Declaration/Definition of FuncGroupRequestContainer
/// @author    baetz
//====================================================================================
#include "fgctrl/FuncGroupRequestContainer.hpp"

namespace exm
{

FuncGroupRequestContainer::FuncGroupRequestContainer() : requests() {}

StdReturnType FuncGroupRequestContainer::GetRequest(FuncGroupId fgId, FuncGroupRequest** request)
{
    if (nullptr == request)
    {
        return StdReturnType::INVALID_ARGUMENTS;
    }
    *request = findRequest(fgId);
    if (nullptr == *request)
    {
        // The request does not exist.
        return StdReturnType::GENERAL_ERROR;
    }
    else
    {
        return StdReturnType::OK;
    }
}

FuncGroupRequest* FuncGroupRequestContainer::findRequest(FuncGroupId id)
{

    for (uint32_t count = 0U; count < fgctrl::config::maxNrOfRequests; count++)
    {
        if ((requests[count].GetFunctionGroupId() == id) && !requests[count].IsUnused())
        {
            return &requests[count];
        }
    }
    return nullptr;
}

StdReturnType FuncGroupRequestContainer::GetFreeElement(FuncGroupRequest** request)
{
    if (nullptr == request)
    {
        return StdReturnType::INVALID_ARGUMENTS;
    }
    for (uint32_t count = 0U; count < fgctrl::config::maxNrOfRequests; count++)
    {
        if (requests[count].IsUnused())
        {
            *request = &requests[count];
            return StdReturnType::OK;
        }
    }
    return StdReturnType::INSUFFICIENT_RESOURCES;
}

FuncGroupRequest* FuncGroupRequestContainer::begin()
{
    return requests;
}

FuncGroupRequest* FuncGroupRequestContainer::end()
{
    // Pointer arithmetics.
    return &requests[fgctrl::config::maxNrOfRequests];
}

} // namespace exm
