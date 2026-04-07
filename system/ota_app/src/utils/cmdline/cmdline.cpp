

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

/// @file         src/lib/cmdline/cmdline.cpp
/// @brief
/// @copyright    Robert Bosch GmbH 2023
/// @author       XQU7SGH
/// @version
/// @remarks

#include "cmdline.hpp"
#include <unistd.h>
#include <iostream>

namespace bosch
{
namespace bsw
{
namespace swupdate
{
namespace option
{
CmdLine::CmdLine(Fields&& fields)
    : m_fileds{std::move(fields)} /*PRQA S 2966 EOF*/
{
}

CmdLine::CmdLine(Int32 argc, char** argv)
    : m_fileds{getopt(argc, argv)}
{
}

CmdLine::Fields CmdLine::getopt(Int32 argc, char** argv)
{
    Int32 helpflg = 0;
    Int32 errflg = 0;
    CmdLine::Fields fields{};

    constexpr auto usage = []() -> void {
        std::cout << "\t-h             : help\n";
        std::cout << "\t-c <file>      : set the location of the configuration <file>\n";
        std::cout << "\t-n <name>      : set the instance name\n";
        std::cout << "\t-i <id>        : set the instance id\n";
        std::cout << "\t-d <num>       : set the UCM instance num\n";
    };

    Int32 c = ::getopt(argc, argv, "hc:i:n:d:");
    while (c != -1) {
        switch (c) {
        case 'h': {
            helpflg++;
            break;
        }
        case 'c': {
            fields.cfgfile = optarg;
            break;
        }
        case 'i': {
            fields.instanceId = optarg;
            break;
        }
        case 'n': {
            fields.name = optarg;
            break;
        }
        case 'd': {
            fields.num = static_cast<UInt32>(std::stoi(optarg));
            break;
        }
        // coco begin validated: optstring does not start with ':', so getopt returns '?' instead of ':' for missing operands
        case ':': {
            std::cerr << "[swupdate]: option -" << optopt << " requires an operand\n";
            errflg++;
            break;
        }
        // coco end
        case '?': {
            std::cerr << "[swupdate]: Unrecognized option: -" << optopt << "\n";
            errflg++;
            break;
        }
        // coco begin validated: unreachable - getopt only returns defined option chars, '?', ':', or -1
        default: {
            std::cerr << "[swupdate]: Unhandled option: -" << optopt << "\n";
            errflg++;
            break;
        }
        // coco end
        }
        c = ::getopt(argc, argv, "hc:i:n:d:");
    }

    if (errflg > 0) {
        //PRQA S 3501 ++
        // PRQA S 3517 ++ # Throwing runtime_error: acceptable for error propagation
        throw std::runtime_error("bad command line options!");
    }

    if (helpflg > 0) {
        usage();
        //PRQA S 3501 ++
        // PRQA S 3517 ++ # Throwing runtime_error to signal exit condition
        throw std::runtime_error("exit failure!");
    }

    return fields;
}

void CmdLine::update_loglevel(CmdLine&& newone) noexcept(std::is_nothrow_move_assignable<CmdLine>::value)
{
    m_fileds.loglevel = std::move(newone.m_fileds.loglevel);
}


//void CmdLine::update_instanceId(CmdLine&& newone) noexcept(std::is_nothrow_move_assignable<CmdLine>::value)
//{
//    m_fileds.instanceId = std::move(newone.m_fileds.instanceId);
//}
//void CmdLine::update_name(CmdLine&& newone) noexcept(std::is_nothrow_move_assignable<CmdLine>::value)
//{
//    m_fileds.name = std::move(newone.m_fileds.name);
//}


void CmdLine::update(CmdLine&& newone) noexcept(std::is_nothrow_move_assignable<CmdLine>::value)
{
    update_loglevel(std::move(newone));
    m_fileds.cfgfile = std::move(newone.m_fileds.cfgfile);
    m_fileds.instanceId = std::move(newone.m_fileds.instanceId);
    m_fileds.name = std::move(newone.m_fileds.name);
}

}  // namespace option
}  // namespace swupdate
}  // namespace bsw
}  // namespace bosch
