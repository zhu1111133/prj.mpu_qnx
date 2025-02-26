//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2018-2022 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
//
/// @file      libs/common/src/bosch/vrte/stm/stringutils.cpp
/// @brief     String utility functions (implementation).
/// @copyright Robert Bosch GmbH 2018-2022
/// @author    VRTE StM Team
//
//=============================================================================

#include "bosch/vrte/stm/stringutils.hpp"

#include <algorithm>
#include <sstream>

namespace bosch
{
namespace vrte
{
namespace stm
{

std::vector<std::string> SplitString(const std::string& f_str, const char f_delim)
{
    std::vector<std::string> ret;

    if (!f_str.empty())
    {
        std::string::size_type start{0};
        std::string::size_type end = f_str.find(f_delim);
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

std::string JoinStrings(const std::vector<std::string>& f_vec, const char f_separator)
{
    std::string ret;

    for (std::string::size_type i = 0U; i < f_vec.size(); ++i)
    {
        ret += f_vec[i];
        if (i < f_vec.size() - 1)
        {
            ret += f_separator;
        }
    }

    return ret;
}

std::string ToLower(const std::string& f_str)
{
    std::string ret = f_str;
    static_cast<void>(std::transform(ret.begin(), ret.end(), ret.begin(), ::tolower));
    return ret;
}

bool InList(const std::string& f_str, const std::vector<std::string>& f_list)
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

bool RemoveFromList(const std::string& f_str, std::vector<std::string>& f_list)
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

bool ToUint16(const std::string& f_str, uint16_t& f_out)
{
    std::stringstream ss(f_str);
    ss >> f_out;
    return ss.eof() && !ss.fail();
}

bool ToUint32(const std::string& f_str, uint32_t& f_out)
{
    std::stringstream ss(f_str);
    ss >> f_out;
    return ss.eof() && !ss.fail();
}

bool ToUint64(const std::string& f_str, uint64_t& f_out)
{
    std::stringstream ss(f_str);
    ss >> f_out;
    return ss.eof() && !ss.fail();
}

}  // namespace stm
}  // namespace vrte
}  // namespace bosch
