//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2018 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// @file      ThreadAttrParser.cpp
/// @brief     ThreadAttrParser Class
/// @copyright Robert Bosch GmbH  2018
/// @author    Yohan Pistor

#include "bosch/vrte/exm/ThreadAttrParser.hpp"

namespace bosch
{
namespace vrte
{
namespace exm
{

ThreadAttrParser::ThreadAttrParser(IThreadAttrParserUtility& parserUtility) : attrParserUtility(parserUtility), parserMemory(), jsonParser(nullptr)
{
    (void)memset(&parserMemory, 0, sizeof(parserMemory)); //PRQA S 4127 # Only initializing array elements with zero in ctor
}

ThreadAttrParser::~ThreadAttrParser()
{
}

const ThreadNamePrefix* ThreadAttrParser::getThreadNamePrefix() const
{
    return attrParserUtility.threadNamePrefix.get();
}

const RunMask* ThreadAttrParser::getThreadRunmask() const
{
    return attrParserUtility.threadRunmask.get();
}

const uint32_t* ThreadAttrParser::getThreadStackSize() const
{
    return attrParserUtility.threadStackSize.get();
}

::exm::StdReturnType ThreadAttrParser::parseAttr(const char *threadAttrRef, pthread_attr_t* threadAttr)
{
    ::exm::StdReturnType retval = ::exm::StdReturnType::GENERAL_ERROR;

    if((threadAttrRef == nullptr) || (threadAttr == nullptr))
    {
        ::exm::log::Log(::exm::Severity::ERROR,"ThreadAttrParser::parseAttr - Not able to parse thread attribute / Invalid arguments");
        return ::exm::StdReturnType::INVALID_ARGUMENTS;
    }

    retval = doParsing(threadAttrRef);

    if(retval != ::exm::StdReturnType::OK)
    {
        ::exm::log::Log(::exm::Severity::WARN,"ThreadAttrParser::parseAttr - Failed parsing attributes");
        return retval;
    }

    retval = storeAttr(threadAttr);

    if(retval != ::exm::StdReturnType::OK)
    {
        ::exm::log::Log(::exm::Severity::WARN,"ThreadAttrParser::parseAttr - Failed reading in attributes");
        return retval;
    }

    return retval;
}

::exm::StdReturnType ThreadAttrParser::storeAttr(pthread_attr_t* threadAttr)
{
    bool setinheritsched = false;

    if(attrParserUtility.threadSchedPrio)
    {
        sched_param schedParam;

        schedParam.sched_priority = *attrParserUtility.threadSchedPrio;

        if(0 != pthread_attr_setschedparam(threadAttr, &schedParam))
        {
            ::exm::log::Log(::exm::Severity::WARN,"ThreadAttrParser::storeAttr - setschedparam failed");
            return ::exm::StdReturnType::GENERAL_ERROR;
        }

        setinheritsched = true;
    }

    if(attrParserUtility.threadStackSize)
    {
        const uint64_t stackSize = *attrParserUtility.threadStackSize;

        if(0 != pthread_attr_setstacksize(threadAttr, stackSize))
        {
            ::exm::log::Log(::exm::Severity::WARN,"ThreadAttrParser::storeAttr - setstacksize failed");
            return ::exm::StdReturnType::GENERAL_ERROR;
        }
    }

    TRY_MSG(storeAttrSchedPol(threadAttr, setinheritsched), "ThreadAttrParser::parseAttr - Failed reading in scheduling policy attributes");

    if(setinheritsched)
    {
        // We want the scheduling priority of pthread_attr to be set
        if( 0 != pthread_attr_setinheritsched(threadAttr,PTHREAD_EXPLICIT_SCHED))
        {
            ::exm::log::Log(::exm::Severity::WARN,"ThreadAttrParser::storeAttr - setinheritsched failed");
            return ::exm::StdReturnType::GENERAL_ERROR;
        }
    }

    return ::exm::StdReturnType::OK;
}

::exm::StdReturnType ThreadAttrParser::doParsing(const char* threadAttrRef)
{
    ::exm::StdReturnType retval = ::exm::StdReturnType::GENERAL_ERROR;

    jsonParser = bosch::vrte::json::JsonParserInterface::create_parser(sizeof(parserMemory), &parserMemory, attrParserUtility);
    // This is not an output parameter
    (void) parserMemory;
    if(jsonParser == nullptr)
    {
        ::exm::log::Log(::exm::Severity::WARN,"ThreadAttrParser::parseAttr - Failed initializing json parser");
        return ::exm::StdReturnType::GENERAL_ERROR;
    }

    ::exm::utils::String<100U> threadAttrRefStr;
    TRY_MSG(threadAttrRefStr.TrySetNonEmptyStr(threadAttrRef), "Thread Attribute Reference is not valid");

    ::exm::utils::String<100U> envVarName;
    // This cannot go wrong
    (void) envVarName.TrySetNonEmptyStr("EXM_PROC_THREAD_ATTRIBUTE_");
    retval = envVarName.TryAppendStr(threadAttrRefStr);
    if(retval != ::exm::StdReturnType::OK)
    {
        ::exm::log::Log(::exm::Severity::WARN,"ThreadAttrParser::parseAttr - Failed initializing env var string");
        return retval;
    }

    auto envVar = getenv(envVarName.AsStr());
    if(nullptr == envVar)
    {
        // actually not an error, only the thread reference was not configured
        ::exm::log::Log(::exm::Severity::WARN,"ThreadAttrParser::parseAttr - '%s' doesn't exist", envVarName.AsStr());
        return ::exm::StdReturnType::NOT_APPLICABLE;
    }

    retval = attrParserUtility.setInputString(envVar);
    if(retval != ::exm::StdReturnType::OK)
    {
        ::exm::log::Log(::exm::Severity::WARN,"ThreadAttrParser::parseAttr - Failed initializing json input string");
        return retval;
    }

    // parse with a json-depth of 1 node
    bosch::vrte::json::JsonError error_code = jsonParser->parse(attrParserUtility, 1U);
    TRY_MSG(verifyJsonParserError(error_code),"ThreadAttrParser::verifyJsonParserError - Failure occured while parsing json string");

    return retval;
}

::exm::StdReturnType ThreadAttrParser::storeAttrSchedPol(pthread_attr_t* threadAttr, bool& setinheritsched)
{
    if(attrParserUtility.threadSchedPol)
    {
        SchedulingPolicyName& schedPol = *attrParserUtility.threadSchedPol;
        int32_t pthreadSchedPol = SCHED_FIFO;

        if(schedPol.Eq("SCHED_FIFO"))
        {
            pthreadSchedPol = SCHED_FIFO;
        }
        else if(schedPol.Eq("SCHED_RR"))
        {
            pthreadSchedPol = SCHED_RR;
        }
        else if(schedPol.Eq("SCHED_OTHER"))
        {
            pthreadSchedPol = SCHED_OTHER;
        }
        else
        {
            ::exm::log::Log(::exm::Severity::WARN,"ThreadAttrParser::storeAttr - policy '%s' not supported", schedPol.AsStr());
            return ::exm::StdReturnType::GENERAL_ERROR;
        }


        if(0 != pthread_attr_setschedpolicy(threadAttr, pthreadSchedPol))
        {
            ::exm::log::Log(::exm::Severity::WARN,"ThreadAttrParser::storeAttr - setschedpolicy failed");
            return ::exm::StdReturnType::GENERAL_ERROR;
        }

        // We want the scheduling policy of pthread_attr to be set
        setinheritsched = true;
    }

    return ::exm::StdReturnType::OK;
}

::exm::StdReturnType ThreadAttrParser::verifyJsonParserError(bosch::vrte::json::JsonError const& errorCode)
{
    ::exm::StdReturnType retval = ::exm::StdReturnType::GENERAL_ERROR;
    switch (errorCode)
    {
        case bosch::vrte::json::JsonError::JSON_NO_ERROR:
        {
            retval = ::exm::StdReturnType::OK;
            break;
        }
        case bosch::vrte::json::JsonError::JSON_CALL_ERROR:
        {
            ::exm::log::Log(::exm::Severity::WARN,"ThreadAttrParser::parseAttr - Failed parsing json string / Max deepness exceeded");
            retval = ::exm::StdReturnType::GENERAL_ERROR;
            break;
        }
        case bosch::vrte::json::JsonError::JSON_MEMORY_ERROR:
        {
            ::exm::log::Log(::exm::Severity::WARN,"ThreadAttrParser::parseAttr - Failed parsing json string / Memory error");
            retval = ::exm::StdReturnType::GENERAL_ERROR;
            break;
        }
        case bosch::vrte::json::JsonError::JSON_OUT_OF_MEMORY:
        {
            ::exm::log::Log(::exm::Severity::WARN,"ThreadAttrParser::parseAttr - Failed parsing json string / Insufficient memory");
            retval = ::exm::StdReturnType::GENERAL_ERROR;
            break;
        }
        case bosch::vrte::json::JsonError::JSON_PARSE_ERROR:
        {
            ::exm::log::Log(::exm::Severity::WARN,"ThreadAttrParser::parseAttr - Failed parsing json string / Parser error");
            retval = ::exm::StdReturnType::GENERAL_ERROR;
            break;
        }
        case bosch::vrte::json::JsonError::JSON_STORER_ERROR:
        {
            ::exm::log::Log(::exm::Severity::WARN,"ThreadAttrParser::parseAttr - Failed parsing json string / Storer error");
            retval = ::exm::StdReturnType::GENERAL_ERROR;
            break;
        }
        default:
        {
            retval = ::exm::StdReturnType::GENERAL_ERROR;
            break;
        }
    }

    return retval;
}

} // namespace exm
} // namespace vrte
} // namespace bosch