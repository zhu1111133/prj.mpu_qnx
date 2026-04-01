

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

/// @file         src/lib/cmdline/cmdline.hpp
/// @brief
/// @copyright    Robert Bosch GmbH 2023
/// @author       XQU7SGH
/// @version
/// @remarks

#ifndef CMDLINE_HPP
#define CMDLINE_HPP

#include "typesdefine.hpp"

namespace bosch
{
namespace bsw
{
namespace swupdate
{
namespace option
{
class CmdLine final
{
public:
    struct Fields
    {
        UInt32 loglevel{0};
        String cfgfile{""};
        String instanceId{""};
        UInt32 num{0};
        String name{""};
    };

    explicit CmdLine() = default;

    explicit CmdLine(Fields&&);

    explicit CmdLine(Int32 argc, char** argv);

    CmdLine(CmdLine&&) = default;
    CmdLine(const CmdLine&) = delete;

    CmdLine& operator=(CmdLine&&) = default;
    CmdLine& operator=(const CmdLine&) = delete;

    ~CmdLine() = default;

    void update(CmdLine&&) noexcept(std::is_nothrow_move_assignable<CmdLine>::value);

    UInt32 getLoglevel() const noexcept;
    // for fixing qacpp-6.2.0:4619
    void getCfgfile() && = delete;
    void getInstanceId() && = delete;
    void getName() && = delete;
    const String& getCfgfile() const& noexcept;
    const String& getInstanceId() const& noexcept;
    const String& getName() const& noexcept;
    UInt32 getUcmNumber() const noexcept;

private:
    Fields m_fileds{};
    static Fields getopt(Int32 argc, char** argv);
    void update_loglevel(CmdLine&&) noexcept(std::is_nothrow_move_assignable<CmdLine>::value);
    /* Previously planned helpers (disabled). Keep as comments rather than '#if 0'. */
    // void update_instanceId(CmdLine&&) noexcept(std::is_nothrow_move_assignable<CmdLine>::value);
    // void update_name(CmdLine&&) noexcept(std::is_nothrow_move_assignable<CmdLine>::value);
};

inline UInt32 CmdLine::getLoglevel() const noexcept
{
    return m_fileds.loglevel;
}

inline const String& CmdLine::getCfgfile() const& noexcept
{
    return m_fileds.cfgfile;
}

inline const String& CmdLine::getInstanceId() const& noexcept
{
    return m_fileds.instanceId;
}

inline const String& CmdLine::getName() const& noexcept
{
    return m_fileds.name;
}

inline UInt32 CmdLine::getUcmNumber() const noexcept
{
    return m_fileds.num;
}

}  // namespace option
}  // namespace swupdate
}  // namespace bsw
}  // namespace bosch

#endif  //CMDLINE_HPP
