

/// ==============================================================================
/// C O P Y R I G H T
/// ------------------------------------------------------------------------------
/// Copyright (c) 2023 by Robert Bosch GmbH. All rights reserved.
///
/// The reproduction, distribution and utilization of this file as
/// well as the communication of its contents to others without express
/// authorization is prohibited. Offenders will be held liable for the
/// payment of damages. All rights reserved in the event of the grant
/// of a patent, utility model or design.
/// ==============================================================================

/// @file         examples/linux/testcreatemulitpath.cpp
/// @brief
/// @copyright    Robert Bosch GmbH 2023
/// @author       XQU7SGH
/// @version
/// @remarks

#include "fileUtility.hpp"
#include "cmdline.hpp"
#include "logcontextcapturer.hpp"
#include "consolechannel.hpp"

using bosch::bsw::swupdate::option::CmdLine;
using namespace bosch::bsw::swupdate::log;
using namespace bosch::bsw::swupdate::utl;
int main(int argc, char** argv)
{
    CmdLine cmdLine(argc, argv);
    LogChannel::Ptr logChannel = make_shared<ConsoleChannel>("aaa", LogLevel::LError);
    Logger::get()->add(logChannel);
    createPath(cmdLine.getCfgfile().c_str());
    return 0;
}
