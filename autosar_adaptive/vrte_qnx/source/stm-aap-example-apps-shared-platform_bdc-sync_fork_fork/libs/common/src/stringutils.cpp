//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2022 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
//
/// @file      stringutils.cpp
/// @brief
/// @copyright Robert Bosch GmbH 2022
/// @author    VRTE StM Team
//=============================================================================

#include "stringutils.hpp"

#include <algorithm>
#include <iomanip>
#include <sstream>

std::string ToStdString(const ara::core::String& f_str)
{
    return std::string(f_str.data(), f_str.size());
}

ara::core::Vector<ara::core::String> SplitString(const ara::core::String& f_str, const char f_delim)
{
    ara::core::Vector<ara::core::String> ret;

    if (!f_str.empty())
    {
        ara::core::String::size_type start{0};
        ara::core::String::size_type end = f_str.find(f_delim);
        while (end != ara::core::String::npos)
        {
            ret.push_back(f_str.substr(start, end - start));
            start = end + 1;
            end   = f_str.find(f_delim, start);
        }

        ret.push_back(f_str.substr(start));
    }

    return ret;
}

std::string FNV1A32(const std::string& f_str)
{
    static constexpr uint32_t s_FNV_offset_basis = 2166136261U;
    static constexpr uint32_t s_FNV_prime        = 16777619U;

    const uint8_t* start = reinterpret_cast<const uint8_t*>(f_str.data());
    const uint8_t* end   = start + f_str.size();
    uint32_t       hash  = s_FNV_offset_basis;

    for (const uint8_t* current = start; current < end; ++current)
    {
        hash ^= *current;
        hash *= s_FNV_prime;
    }

    std::ostringstream oss;
    oss << std::dec << std::setw(10) << std::setfill('0');
    oss << hash;
    return oss.str();
}
