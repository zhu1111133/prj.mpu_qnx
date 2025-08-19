//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2018-2024 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
//
/// @file      libs/common/src/bosch/vrte/stm/stringutils.cpp
/// @brief     String utility functions (implementation).
/// @copyright Robert Bosch GmbH 2018-2024
/// @author    VRTE StM Team
//
//=============================================================================

#include "bosch/vrte/stm/stringutils.hpp"

#include <algorithm>
#include <cinttypes>
#include <sstream>

namespace bosch
{
namespace vrte
{
namespace stm
{

Vector<String> SplitString(const String& f_str, const char f_delim)
{
    Vector<String> ret{};

    if (!f_str.empty())
    {
        String::size_type start{0U};
        String::size_type end{f_str.find(f_delim)};
        while (end != String::npos)
        {
            // coverity[autosar_cpp14_a4_7_1_violation] 'end' always greater than or equal 'start'
            ret.push_back(f_str.substr(start, end - start));
            start = end + 1U;
            end   = f_str.find(f_delim, start);
        }

        ret.push_back(f_str.substr(start));
    }

    return ret;
}

String SplitStringAndGetLast(const String& f_str, const char f_delim)
{
    String ret{};

    if (!f_str.empty())
    {
        size_t index{f_str.find_last_of(f_delim)};
        if (index == String::npos)
        {
            return f_str;
        }

        // Do nothing if Input contains delimiter only or delimiter is at the end.
        if (index < (f_str.size() - 1U))
        {
            ret = f_str.substr(index + 1U);
        }
    }

    return ret;
}

String JoinStrings(const Vector<String>& f_vec, const char f_separator)
{
    String ret{};

    for (String::size_type i{0U}; i < f_vec.size(); ++i)
    {
        ret += f_vec[i];
        if (i < f_vec.size() - 1U)
        {
            ret += f_separator;
        }
    }

    return ret;
}

String ToLower(const String& f_str)
{
    String ret{f_str};
    static_cast<void>(std::transform(ret.begin(), ret.end(), ret.begin(), ::tolower));
    return ret;
}

bool InList(const String& f_str, const Vector<String>& f_list)
{
    bool ret{false};

    for (const auto& l : f_list)
    {
        if (l == f_str)
        {
            ret = true;
            break;
        }
    }

    return ret;
}

bool RemoveFromList(const String& f_str, Vector<String>& f_list)
{
    bool ret{false};

    auto const it{std::remove(f_list.begin(), f_list.end(), f_str)};
    if (it != f_list.end())
    {
        static_cast<void>(f_list.erase(it, f_list.cend()));
        ret = true;
    }

    return ret;
}

bool ToUint16(const String& f_str, uint16_t& f_out)
{
    char* endptr{nullptr};
    errno = 0;
    long int value{strtol(f_str.c_str(), &endptr, 10)};

    if (errno != 0)
    {
        return false;
    }
#ifdef _ISOC99_SOURCE  // EINVAL not returned by C99
    if (endptr == f_str.c_str())
    {
        return false;
    }
#endif
    if (*endptr != 0)
    {
        return false;
    }
    if (value > static_cast<long int>(std::numeric_limits<uint16_t>::max()))
    {
        return false;
    }
    if (value < std::numeric_limits<int16_t>::min())
    {
        return false;
    }
    f_out = static_cast<uint16_t>(value & static_cast<long int>(std::numeric_limits<uint16_t>::max()));
    return true;
}

bool ToUint32(const String& f_str, uint32_t& f_out)
{
    char* endptr{nullptr};
    errno = 0;
    long long int value{strtoll(f_str.c_str(), &endptr, 10)};
    if (errno != 0)
    {
        return false;
    }
#ifdef _ISOC99_SOURCE  // EINVAL not returned by C99
    if (endptr == f_str.c_str())
    {
        return false;
    }
#endif
    if (*endptr != 0)
    {
        return false;
    }
    if (value > static_cast<long long int>(std::numeric_limits<uint32_t>::max()))
    {
        return false;
    }
    if (value < std::numeric_limits<int32_t>::min())
    {
        return false;
    }
    f_out = static_cast<uint32_t>(value & static_cast<long long int>(std::numeric_limits<uint32_t>::max()));
    return true;
}

bool ToUint64(const String& f_str, uint64_t& f_out)
{
    char* endptr{nullptr};
    errno = 0;
    auto value{strtoull(f_str.c_str(), &endptr, 10)};
    if (errno != 0)
    {
        return false;
    }
#ifdef _ISOC99_SOURCE  // EINVAL not returned by C99
    if (endptr == f_str.c_str())
    {
        return false;
    }
#endif
    if (*endptr != 0)
    {
        return false;
    }
    f_out = static_cast<uint64_t>(value);
    return true;
}

}  // namespace stm
}  // namespace vrte
}  // namespace bosch
