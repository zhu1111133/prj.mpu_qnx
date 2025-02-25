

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
#include <iostream>

using bosch::bsw::swupdate::log::Logger;

namespace bosch
{
namespace bsw
{
namespace swupdate
{
namespace debug
{
Monkey::Monkey(const char* _fileName, const char* _functionName, Int32 _line, const char* _module)
    : filename(_fileName), fucntionname(_functionName), line(_line), module(_module)
{
    Log_Trace(Logger::get()) << "Enter; " << format();
}
Monkey::~Monkey()
{
    try {
        Log_Trace(Logger::get()) << "Exit ; " << format();
    }
    catch (const std::exception& e) {
        //std::cerr << e.what() << '\n';
    }
    catch (...) {
        //std::cerr << "Unknown exception caught in destructor.'\n'";
    }
}
std::string Monkey::format() const
{
    std::string context{""};
    context = fucntionname + ":" + std::to_string(line);
    return context;
}
}  // namespace debug
}  // namespace swupdate
}  // namespace bsw
}  // namespace bosch
