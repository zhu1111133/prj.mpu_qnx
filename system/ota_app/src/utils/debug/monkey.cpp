

/// ==============================================================================
/// C O P Y R I G H T
/// ------------------------------------------------------------------------------
/// Copyright (c) 2022 by Robert Bosch GmbH. All rights reserved.
///
/// The reproduction, distribution and utilization of this file as
/// well as the communication of its contents to others without express
/// authorization is prohibited. Offenders will be held liable for the
/// payment of damages. All rights reserved in the event of the grant
/// of a patent, utility model or design.
/// ==============================================================================

/// @file         src/lib/utl/monkey.cpp
/// @brief
/// @copyright    Robert Bosch GmbH 2022
/// @author       XQU7SGH
/// @version
/// @remarks

#include "monkey.hpp"
#include "logcontextcapturer.hpp"
#include "logger.hpp"
#include "sourcelocation.hpp"
#include <iostream>

/* PRQA S 2442,5003 EOF */

using bosch::bsw::swupdate::log::Logger;

namespace bosch
{
namespace bsw
{
namespace swupdate
{
namespace debug
{
Monkey::Monkey(const char* fileName, const char* functionName, Int32 line, const char* module)
    : m_filename(fileName), m_functionname(functionName), m_line{line}, m_module(module)
{
    Log_Trace(Logger::get()) << "Enter; " << format();
}

Monkey::Monkey(const utl::SourceLocation& location, const char* module)
    : Monkey{location.getFilename(), location.getFunction(), static_cast<Int32>(location.getLine()), module}
{
}

Monkey::~Monkey()
{
    try {
        Log_Trace(Logger::get()) << "Exit ; " << format();
    }
    // coco begin validated: Log_Trace never throws, catch block is unreachable
    // coverity[unclassified_parse_warning] Suppressed false positive: Exception parameter 'e' is intentionally unnamed in logic but kept for potential future logging or debugging. The current block only handles control flow upon failure.
    catch (const std::exception& e) {
        //std::cerr << e.what() << '\n';
    }
    // coco end
    // coco begin validated: unreachable catch-all since Log_Trace does not throw any exceptions
    catch (...) {
        //std::cerr << "Unknown exception caught in destructor.'\n'";
    }
    // coco end
}
std::string Monkey::format() const
{
    std::string context{""};
    context = m_functionname + ":" + std::to_string(m_line);
    return context;
}
}  // namespace debug
}  // namespace swupdate
}  // namespace bsw
}  // namespace bosch
