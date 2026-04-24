/// ==============================================================================
/// C O P Y R I G H T
/// ------------------------------------------------------------------------------
/// Copyright (c) 2026 by Robert Bosch GmbH. All rights reserved.
///
/// The reproduction, distribution and utilization of this file as
/// well as the communication of its contents to others without express
/// authorization is prohibited. Offenders will be held liable for the
/// payment of damages. All rights reserved in the event of the grant
/// of a patent, utility model or design.
/// ==============================================================================

/// @file		stil_global_errors.hpp
/// @copyright  Robert Bosch GmbH 2026
/// @author     meg8bp
/// @version	1.0
/// @remarks

/// ==============================================================================
/// Includes and declarations
#ifndef STIL_GLOBAL_ERRORS_HPP
#define STIL_GLOBAL_ERRORS_HPP

enum StilGlobalErrors : unsigned char
{
    STIL_GLOBAL_OK = 0x01,
    STIL_GLOBAL_ERROR_UNKNOWN = 0x02,
    STIL_GLOBAL_ERROR_WRONG_ADDRESS = 0x03,
    STIL_GLOBAL_ERROR_INVALID_LENGTH = 0x04,
    STIL_GLOBAL_ERROR_WRONG_MODE = 0x05,
    STIL_GLOBAL_ERROR_INVALID_SERVICE_ID = 0x12,
    STIL_GLOBAL_ERROR_MEMORY_ALLOC_FAILED = 0x06,
};


#endif // STIL_GLOBAL_ERRORS_HPP
