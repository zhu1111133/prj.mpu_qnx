//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2019 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// @file       GetLibraries.hpp
/// @brief      Get access to the libraries of an executable.
/// @copyright  Robert Bosch GmbH  2019
/// @author     Christopher Serr

#ifndef LIBRARY_CHECK_GETLIBRARIES_HPP_INCLUDED
#define LIBRARY_CHECK_GETLIBRARIES_HPP_INCLUDED

#include <vector>
#include <string>
#include "utils/StdReturnType.hpp"

namespace exm
{
namespace testing
{

/**
 * @brief Accesses the names of the libraries for the executable provided.
 *
 * @param libraries The vector to write the names of the libraries of the
 * executable into.
 * @param executable The path to the executable to read the libraries from.
 * @return StdReturnType
 * @retval OK Success
 * @retval GENERAL_ERROR Error
 */
StdReturnType LibrariesFor(std::vector<std::string>& libraries, std::string executable);

} // namespace testing
} // namespace exm
#endif
