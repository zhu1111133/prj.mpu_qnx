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

/// @file      Pipe.hpp
/// @brief     Pipe Header
/// @copyright 2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation
/// @author

#ifndef UTILS_PIPE_HPP_INCLUDED
#define UTILS_PIPE_HPP_INCLUDED

#include "utils/FileDesc.hpp"

namespace exm
{
namespace utils
{

/// @brief   Pipe structure to hold read and write descriptor info.
/* RULECHECKER_comment(2, 1, check_incomplete_data_member_construction, "wi 45913 - The coding rule mentions a constructor of a class, not
 * mentioning struct.", false); */
struct Pipe
{
    FileDesc read_fd;  ///< @brief Read descriptor of Pipe
    FileDesc write_fd; ///< @brief Write descriptor of Pipe
};

} /* namespace utils */
} /* namespace exm */

#endif
