//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2022 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// @file         tests/VRTE_UT/stdmocks/ucm/lib/cfg/model/cmdline/ucm/lib/cfg/model/cmdline.h
/// @brief
/// @copyright    Robert Bosch GmbH 2022
/// @author       Vesselin Mladenov
/// @version
/// @remarks

#ifndef UCM_AAP_LIBRARY__UCM_LIB_CFG__CMDLINE_H_
#define UCM_AAP_LIBRARY__UCM_LIB_CFG__CMDLINE_H_

#include "ucm/lib/fun/string.h"
#include <stdexcept>

#if defined(UCMS_GTEST_SOURCES)
#include "gtest/gtest_prod.h"
#endif

#include "ucm/lib/utl/versioned_value.h"

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace cfg {

class CmdLine final : protected virtual mock::Sequence
{
    static std::unique_ptr<CmdLine>& instance() noexcept
    {
        static std::unique_ptr<CmdLine> instance_;
        return instance_;
    }
public:
    struct Fields
    {
        // long int variables
        utl::VersionedValue<long> lifespan_{-1};
        // Boolean flags
        bool is_daemon_{false};
        bool do_syslog_{false};
        bool do_aralog_{false};
        bool do_conlog_{false};
        // unsigned int variables
        utl::VersionedValue<unsigned> loglevel_{6};
        // string variables
        fun::string cfgfile_{};
        fun::string pidfile_{};
        fun::string logfile_{};
        fun::string progname_{"ucm-pkgmanager"};
    };

    explicit CmdLine() = default;

    explicit CmdLine(int, char**) {}

    CmdLine(CmdLine&&)      = default;
    CmdLine(const CmdLine&) = default;

    CmdLine& operator=(CmdLine&&)      = default;
    CmdLine& operator=(const CmdLine&) = delete;

    virtual ~CmdLine() = default;

    static CmdLine& create(int argc, char** argv) noexcept
    {
        instance().reset(new CmdLine(argc, argv));
        return *instance();
    }

    static CmdLine& get() noexcept { return *instance(); }

    static void destroy() noexcept { instance().reset(); }

    void update(CmdLine&&) {}

    void prio(int) noexcept {}

    const auto& prio() const noexcept { return pop<const int&>(); }

    const auto& lifespan() const noexcept { return pop<const long&>(); }

    const auto& loglevel() const noexcept { return pop<const unsigned&>(); }

    const auto& is_daemon() const noexcept { return pop<const bool&>(); }

    const auto& do_syslog() const noexcept { return pop<const bool&>(); }

    const auto& do_aralog() const noexcept { return pop<const bool&>(); }

    const auto& do_conlog() const noexcept { return pop<const bool&>(); }

    const auto& pidfile() const noexcept { return pop<const fun::string&>(); }

    const auto& logfile() const noexcept { return pop<const fun::string&>(); }

    const auto& progname() const noexcept { return pop<const fun::string&>(); }
};

}  // namespace cfg
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif  // UCM_AAP_LIBRARY__UCM_LIB_CFG__CMDLINE_H_
