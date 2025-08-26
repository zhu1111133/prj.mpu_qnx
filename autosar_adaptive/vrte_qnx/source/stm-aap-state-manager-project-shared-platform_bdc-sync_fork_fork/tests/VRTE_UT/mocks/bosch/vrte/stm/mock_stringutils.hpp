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
/// @file      tests/VRTE_UT/mocks/bosch/vrte/stm/mock_stringutils.hpp
/// @brief     Clone from String utility functions (stringutils.hpp)
/// @copyright Robert Bosch GmbH 2018-2024
/// @author    VRTE StM Team
//
//=============================================================================

#ifndef MOCK_STRINGUTILS_HPP_INCLUDED
#define MOCK_STRINGUTILS_HPP_INCLUDED

#include <algorithm>
#include <sstream>
#include <string>

#include "bosch/vrte/stm/stringutils.hpp"

namespace bosch
{
namespace vrte
{
namespace stm
{
Vector<String> SplitString(const String& f_str, const char f_delim)
{
    Vector<String> ret;

    if (!f_str.empty())
    {
        String::size_type start{0};
        String::size_type end = f_str.find(f_delim);
        while (end != std::string::npos)
        {
            ret.push_back(f_str.substr(start, end - start));
            start = end + 1;
            end   = f_str.find(f_delim, start);
        }

        ret.push_back(f_str.substr(start));
    }

    return ret;
}

String JoinStrings(const Vector<String>& f_vec, const char f_separator)
{
    String ret;

    for (String::size_type i = 0U; i < f_vec.size(); ++i)
    {
        ret += f_vec[i];
        if (i < f_vec.size() - 1)
        {
            ret += f_separator;
        }
    }

    return ret;
}

String SplitStringAndGetLast(const String& f_str, const char f_delim)
{
    size_t index{f_str.find_last_of(f_delim)};
    String ret{f_str.substr(index + 1U)};
    return ret;
}

bosch::vrte::stm::String ToLower(const bosch::vrte::stm::String& f_str)
{
    bosch::vrte::stm::String ret = f_str;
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

    auto it = std::remove(f_list.begin(), f_list.end(), f_str);
    if (it != f_list.end())
    {
        static_cast<void>(f_list.erase(it, f_list.end()));
        ret = true;
    }

    return ret;
}

bool ToUint16(const String& f_str, uint16_t& f_out)
{
    std::stringstream ss(f_str.c_str());
    ss >> f_out;
    return ss.eof() && !ss.fail();
}

bool ToUint32(const String& f_str, uint32_t& f_out)
{
    std::stringstream ss(f_str.c_str());
    ss >> f_out;
    return ss.eof() && !ss.fail();
}

bool ToUint64(const String& f_str, uint64_t& f_out)
{
    std::stringstream ss(f_str.c_str());
    ss >> f_out;
    return ss.eof() && !ss.fail();
}

}  // namespace stm
}  // namespace vrte
}  // namespace bosch
#endif  // MOCK_STRINGUTILS_HPP_INCLUDED
