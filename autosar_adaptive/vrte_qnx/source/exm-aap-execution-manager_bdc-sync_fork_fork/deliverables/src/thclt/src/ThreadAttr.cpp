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

/// @file      ThreadAttr.cpp
/// @brief     ThreadAttr Class
/// @copyright 2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation
/// @author    Yohan Pistor

#include "bosch/vrte/exm/ThreadAttr.hpp"
#include "utils/NumCores.hpp"
#include "utils/Try.hpp"

namespace bosch
{
namespace vrte
{
namespace exm
{

ThreadAttr::~ThreadAttr() = default;

ThreadAttr::ThreadAttr() : pThreadAttr(), attrState(::exm::StdReturnType::OK), parserUtility(), attrParser(parserUtility)
{
    if (0 != pthread_attr_init(&pThreadAttr))
    {
        ::exm::log::Log(::exm::Severity::WARN, "ThreadAttr::ThreadAttr - Failure during pthread attribute initialization");
        attrState = ::exm::StdReturnType::GENERAL_ERROR;
    }
    // Output parameter not used in this function
    (void)pThreadAttr;
}

ThreadAttr::ThreadAttr(const char* threadAttrRef) : ThreadAttr()
{
    if (attrState == ::exm::StdReturnType::OK)
    {
        attrState = attrParser.parseAttr(threadAttrRef, &pThreadAttr);
    }
    // Output parameter not used in this function
    (void)pThreadAttr;
}

::exm::StdReturnType ThreadAttr::readAttr(const char* threadAttrRef)
{
    TRY_MSG(attrState, "ThreadAttr class is broken");

    auto rv = attrParser.parseAttr(threadAttrRef, &pThreadAttr);
    if (rv != ::exm::StdReturnType::OK)
    {
        attrState = rv;
        ::exm::log::Log(::exm::Severity::WARN, "ThreadAttr::readAttr - Not able to read in the thread attribute configuration");
    }

    // Output parameter not used in this function
    (void)pThreadAttr;
    return attrState;
}

::exm::StdReturnType ThreadAttr::assertion() const
{
    return attrState;
}

const pthread_attr_t* ThreadAttr::getPthreadAttr() const
{
    if ((::exm::StdReturnType::OK == attrState) || (::exm::StdReturnType::NOT_APPLICABLE == attrState))
    {
        return &pThreadAttr;
    }

    return nullptr;
}

const ThreadNamePrefix* ThreadAttr::getThreadNamePrefix() const
{
    if ((::exm::StdReturnType::OK == attrState) || (::exm::StdReturnType::NOT_APPLICABLE == attrState))
    {
        return attrParser.getThreadNamePrefix();
    }

    return nullptr;
}

const RunMask* ThreadAttr::getThreadRunmask() const
{
    if ((::exm::StdReturnType::OK == attrState) || (::exm::StdReturnType::NOT_APPLICABLE == attrState))
    {
        return attrParser.getThreadRunmask();
    }

    return nullptr;
}

const uint32_t* ThreadAttr::getThreadStackSize() const
{
    if ((::exm::StdReturnType::OK == attrState) || (::exm::StdReturnType::NOT_APPLICABLE == attrState))
    {
        return attrParser.getThreadStackSize();
    }

    return nullptr;
}

} // namespace exm
} // namespace vrte
} // namespace bosch