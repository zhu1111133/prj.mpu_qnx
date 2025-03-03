//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2018 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// @file      ThreadAttr.cpp
/// @brief     ThreadAttr Class
/// @copyright Robert Bosch GmbH  2018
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

ThreadAttr::~ThreadAttr()
{
}

ThreadAttr::ThreadAttr():pThreadAttr(),attrState(::exm::StdReturnType::OK),parserUtility(),attrParser(parserUtility)
{
    if (0 != pthread_attr_init(&pThreadAttr))
    {
        ::exm::log::Log(::exm::Severity::WARN,"ThreadAttr::ThreadAttr - Failure during pthread attribute initialization");
        attrState = ::exm::StdReturnType::GENERAL_ERROR;
    }
    // Output parameter not used in this function
    (void) pThreadAttr;
}

ThreadAttr::ThreadAttr(const char* threadAttrRef): ThreadAttr()
{
    if(attrState == ::exm::StdReturnType::OK)
    {
        attrState = attrParser.parseAttr(threadAttrRef, &pThreadAttr);
    }
    // Output parameter not used in this function
    (void) pThreadAttr;
}


::exm::StdReturnType ThreadAttr::readAttr(const char *threadAttrRef)
{
    TRY_MSG(attrState, "ThreadAttr class is broken");

    auto rv = attrParser.parseAttr(threadAttrRef, &pThreadAttr);
    if(rv != ::exm::StdReturnType::OK)
    {
        attrState = rv;
        ::exm::log::Log(::exm::Severity::WARN,"ThreadAttr::readAttr - Not able to read in the thread attribute configuration");
    }

    // Output parameter not used in this function
    (void) pThreadAttr;
    return attrState;
}

::exm::StdReturnType ThreadAttr::assertion() const
{
    return attrState;
}

const pthread_attr_t* ThreadAttr::getPthreadAttr() const
{
    if((::exm::StdReturnType::OK == attrState) || (::exm::StdReturnType::NOT_APPLICABLE == attrState))
    {
        return &pThreadAttr;
    }

    return nullptr;
}

const ThreadNamePrefix* ThreadAttr::getThreadNamePrefix() const
{
    if((::exm::StdReturnType::OK == attrState) || (::exm::StdReturnType::NOT_APPLICABLE == attrState))
    {
        return attrParser.getThreadNamePrefix();
    }

    return nullptr;
}

const RunMask* ThreadAttr::getThreadRunmask() const
{
    if((::exm::StdReturnType::OK == attrState) || (::exm::StdReturnType::NOT_APPLICABLE == attrState))
    {
        return attrParser.getThreadRunmask();
    }

    return nullptr;
}

const uint32_t* ThreadAttr::getThreadStackSize() const
{
    if((::exm::StdReturnType::OK == attrState) || (::exm::StdReturnType::NOT_APPLICABLE == attrState))
    {
        return attrParser.getThreadStackSize();
    }

    return nullptr;
}

} // namespace exm
} // namespace vrte
} // namespace bosch