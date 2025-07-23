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
/// @file      stringutils.hpp
/// @brief
/// @copyright Robert Bosch GmbH 2022
/// @author    VRTE StM Team
//
//=============================================================================

#ifndef STRINGUTILS_HPP_INCLUDED
#define STRINGUTILS_HPP_INCLUDED

#include "ara/core/string.h"
#include "ara/core/vector.h"

#include <string>

/// @brief Convert ara::core::String to std::string.
///
/// @param f_str            Input string
/// @return                 std::string
std::string ToStdString(const ara::core::String& f_str);

/// @brief Split a string by delimiter.
///
/// @param f_str        Input string
/// @param f_delim      Delimiter
///
/// @return             Vector of strings
///
/// Example:
/// auto vec = SplitString("a;b;c", ';');  // ret == { "a", "b", "c" }
ara::core::Vector<ara::core::String> SplitString(const ara::core::String& f_str, const char f_delim);

/// @brief Calculate the FNV1A32 hash of given string.
///
/// @param f_str        Input string
/// @return             hash
std::string FNV1A32(const std::string& f_str);

#endif  // STRINGUTILS_HPP_INCLUDED
