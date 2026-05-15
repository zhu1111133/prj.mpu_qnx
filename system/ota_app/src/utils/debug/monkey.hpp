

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

/// @file         src/lib/utl/monkey.hpp
/// @brief
/// @copyright    Robert Bosch GmbH 2022
/// @author       XQU7SGH
/// @version
/// @remarks

#ifndef MONKEY_HPP
#define MONKEY_HPP
#include <string>
//#include "typesdefine.hpp"

namespace bosch
{
namespace bsw
{
namespace swupdate
{
namespace utl
{
class SourceLocation;
}  // namespace utl

namespace debug
{
// redefine for typesdefine.hpp include "monkey.hpp"
using Int32 = std::int32_t;
class Monkey
{
public:
    Monkey(const char* fileName, const char* functionName, Int32 line, const char* module);
    Monkey(const utl::SourceLocation& location, const char* module);
    Monkey(Monkey&) = delete;
    Monkey& operator=(const Monkey&) = delete;
    virtual ~Monkey();
    std::string format() const;

private:
    /* PRQA S 1724 EOF # RB_DEVIATION_PJ-W3_rcma_1724 */
    inline const char* logComponentName() const { return m_module.c_str(); }

private:
    std::string m_filename;
    std::string m_functionname;
    Int32 m_line;
    std::string m_module;
};
}  // namespace debug
}  // namespace swupdate
}  // namespace bsw
}  // namespace bosch

#endif  //MONKEY_HPP
