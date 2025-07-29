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

/// @file      ThreadAttrParserUtility.cpp
/// @brief     ThreadAttrParserUtility Class
/// @copyright 2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation
/// @author    Yohan Pistor

#include "bosch/vrte/exm/ThreadAttrParserUtility.hpp"
#include "utils/StdReturnType.hpp"
#include "utils/Try.hpp"
#include "ara/core/string.h"

namespace bosch
{
namespace vrte
{
namespace exm
{

bool ThreadAttrParserUtility::CreateAndEnterSubnodeArrayToObject(const char* name) noexcept
{
    (void)name;
    ::exm::log::Log(::exm::Severity::WARN, "ThreadAttrParserUtility::CreateAndEnterSubnodeArrayToObject - Unexpected json object");
    return false;
}

bool ThreadAttrParserUtility::CreateAndEnterSubnodeArrayToArray() noexcept
{
    ::exm::log::Log(::exm::Severity::WARN, "ThreadAttrParserUtility::CreateAndEnterSubnodeArrayToArray - Unexpected json object");
    return false;
}

bool ThreadAttrParserUtility::CreateAndEnterSubnodeObjectToObject(const char* name) noexcept
{
    (void)name;
    ::exm::log::Log(::exm::Severity::WARN, "ThreadAttrParserUtility::CreateAndEnterSubnodeObjectToObject - Unexpected json object");
    return false;
}

bool ThreadAttrParserUtility::CreateAndEnterSubnodeObjectToArray() noexcept
{
    ::exm::log::Log(::exm::Severity::WARN, "ThreadAttrParserUtility::CreateAndEnterSubnodeObjectToArray - Unexpected json object");
    return false;
}

bool ThreadAttrParserUtility::AddStringToArray(const char* value) noexcept
{
    (void)value;
    ::exm::log::Log(::exm::Severity::WARN, "ThreadAttrParserUtility::AddStringToArray - Unexpected json object");
    return false;
}

bool ThreadAttrParserUtility::AddBoolToArray(const bool value) noexcept
{
    (void)value;
    ::exm::log::Log(::exm::Severity::WARN, "ThreadAttrParserUtility::AddBoolToArray - Unexpected json object");
    return false;
}

bool ThreadAttrParserUtility::AddDoubleToArray(
        const double value) noexcept // PRQA S 2427 # This is an abstract interface defined outside ExM. Furthermore, this interface
                                     // function will not be used by ExM.
{
    (void)value;
    ::exm::log::Log(::exm::Severity::WARN, "ThreadAttrParserUtility::AddDoubleToArray - Unexpected json object");
    return false;
}

bool ThreadAttrParserUtility::AddInt32ToArray(const int32_t value) noexcept
{
    (void)value;
    ::exm::log::Log(::exm::Severity::WARN, "ThreadAttrParserUtility::AddInt32ToArray - Unexpected json object");
    return false;
}

bool ThreadAttrParserUtility::AddNullToArray() noexcept
{
    ::exm::log::Log(::exm::Severity::WARN, "ThreadAttrParserUtility::AddNullToArray - Unexpected json object");
    return false;
}

bool ThreadAttrParserUtility::AddStringToObject(const char* name, const char* value) noexcept
{
    if ((name == nullptr) || (value == nullptr))
    {
        ::exm::log::Log(::exm::Severity::WARN, "ThreadAttrParserUtility::AddStringToObject - Invalid parameter");
        return false;
    }
    ::exm::utils::String<20U> stringName;
    ::exm::StdReturnType retval = stringName.TrySetNonEmptyStr(name);
    if (retval != ::exm::StdReturnType::OK)
    {
        ::exm::log::Log(::exm::Severity::WARN, "ThreadAttrParserUtility::AddStringToObject - Failed storing json string name");
        return false;
    }
    if (stringName.Eq("namePrefix"))
    {
        threadNamePrefix.reset();
        retval = threadNamePrefix->TrySetNonEmptyStr(value);
        if (retval != ::exm::StdReturnType::OK)
        {
            ::exm::log::Log(::exm::Severity::WARN, "ThreadAttrParserUtility::AddStringToObject - Failed storing thread name");
            return false;
        }
        return true;
    }
    if (stringName.Eq("policy"))
    {
        threadSchedPol.reset();
        retval = threadSchedPol->TrySetNonEmptyStr(value);
        if (retval != ::exm::StdReturnType::OK)
        {
            ::exm::log::Log(::exm::Severity::WARN, "ThreadAttrParserUtility::AddStringToObject - Failed storing thread scheduling policy");
            return false;
        }
        return true;
    }
    ::exm::log::Log(::exm::Severity::WARN, "ThreadAttrParserUtility::AddStringToObject - Invalid json string object");
    return false;
}

bool ThreadAttrParserUtility::AddBoolToObject(const char* name, const bool value) noexcept
{
    (void)value;
    (void)name;
    ::exm::log::Log(::exm::Severity::WARN, "ThreadAttrParserUtility::AddBoolToObject - Unexpected json object");
    return false;
}

bool ThreadAttrParserUtility::AddDoubleToObject(
        const char* name, const double value) noexcept // PRQA S 2427 # This is an abstract interface defined outside ExM. Furthermore, this
                                                       // interface function will not be used by ExM.
{
    (void)name;
    (void)value;
    ::exm::log::Log(::exm::Severity::WARN, "ThreadAttrParserUtility::AddDoubleToObject - Unexpected json object");
    return false;
}

bool ThreadAttrParserUtility::AddInt32ToObject(const char* name, const int32_t value) noexcept
{
    if (name == nullptr)
    {
        ::exm::log::Log(::exm::Severity::WARN, "ThreadAttrParserUtility::AddInt32ToObject - Invalid parameter");
        return false;
    }
    ::exm::utils::String<20U> intName;
    ::exm::StdReturnType retval = intName.TrySetNonEmptyStr(name);
    if (retval != ::exm::StdReturnType::OK)
    {
        ::exm::log::Log(::exm::Severity::WARN, "ThreadAttrParserUtility::AddInt32ToObject - Failed storing json int name");
        return false;
    }
    if (intName.Eq("priority"))
    {
        if (value < 0)
        {
            ::exm::log::Log(::exm::Severity::WARN, "ThreadAttrParserUtility::AddInt32ToObject - Negative priority");
            return false;
        }
        threadSchedPrio.reset(value);
        return true;
    }
    if (intName.Eq("runmask"))
    {
        if (value < 0)
        {
            ::exm::log::Log(::exm::Severity::WARN, "ThreadAttrParserUtility::AddInt32ToObject - Negative runmask");
            return false;
        }
        threadRunmask.reset(static_cast<RunMask>(value));
        return true;
    }
    if (intName.Eq("stacksize"))
    {
        if (value < 0)
        {
            ::exm::log::Log(::exm::Severity::WARN, "ThreadAttrParserUtility::AddInt32ToObject - Negative stack size");
            return false;
        }
        threadStackSize.reset(static_cast<uint32_t>(value));
        return true;
    }
    ::exm::log::Log(::exm::Severity::WARN, "ThreadAttrParserUtility::AddInt32ToObject - Invalid json int object");
    return false;
}

bool ThreadAttrParserUtility::AddNullToObject(const char* name) noexcept
{
    (void)name;
    ::exm::log::Log(::exm::Severity::WARN, "ThreadAttrParserUtility::AddNullToObject - Unexpected json object");
    return false;
}

bool ThreadAttrParserUtility::CloseArrayAndLeaveSubnode() noexcept
{
    ::exm::log::Log(::exm::Severity::WARN, "ThreadAttrParserUtility::CloseArrayAndLeaveSubnode - Unexpected json object");
    return false;
}

bool ThreadAttrParserUtility::CloseObjectAndLeaveSubnode() noexcept
{
    return true;
}

bool ThreadAttrParserUtility::getc_implementation(char& c) noexcept
{
    if (json_char_count < jsonString.Len())
    {
        const char* str{jsonString.AsStr()};
        c = str[json_char_count]; // PRQA S 3706 # We need to access the internal String<> array.
        json_char_count++;
        return true;
    }

    return false;
}

::exm::StdReturnType ThreadAttrParserUtility::setInputString(const char* inputString)
{
    if (inputString == nullptr)
    {
        ::exm::log::Log(::exm::Severity::WARN, "ThreadAttrParserUtility::setInputString - Invalid parameter");
        return ::exm::StdReturnType::INVALID_ARGUMENTS;
    }

    TRY_MSG(jsonString.TrySetStr(inputString), "ThreadAttrParserUtility::setInputString - Not able to set json input string");

    if (jsonString.IsEmpty())
    {
        return ::exm::StdReturnType::NOT_APPLICABLE;
    }

    return ::exm::StdReturnType::OK;
}

} // namespace exm
} // namespace vrte
} // namespace bosch
