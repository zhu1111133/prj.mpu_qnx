//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2024 by Robert Bosch GmbH and ETAS GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// @file         ucm/lib/cfg/model/cmdline.h
/// @brief
/// @copyright    Robert Bosch GmbH and ETAS GmbH 2024
/// @author       Vesselin Mladenov
/// @version
/// @remarks
/// @ingroup      bosch_vrte_ucm_lib_cfg

#ifndef UCM_AAP_LIBRARY__UCM_LIB_CFG__CMDLINE_H_
#define UCM_AAP_LIBRARY__UCM_LIB_CFG__CMDLINE_H_

#include "ucm/lib/fun/string.h"
#include <stdexcept>

#if defined(UCMS_GTEST_SOURCES)
#include "gtest/gtest_prod.h"
#endif

#include "ucm/lib/utl/versioned_value.h"

/// @addtogroup bosch_vrte_ucm_lib_cfg
/// @{

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace cfg {

/// @class CmdLine cmdline.h ucm/lib/cfg/model/cmdline.h
/// @ingroup bosch_vrte_ucm_lib_cfg
/// @brief
///

class CmdLine final
{
#if defined(UCMS_GTEST_SOURCES)
    FRIEND_TEST(Test__ucm_lib_cfg__CmdLine, CTor1);
    FRIEND_TEST(Test__ucm_lib_cfg__CmdLine, CTor2);
    FRIEND_TEST(Test__ucm_lib_cfg__CmdLine, CTor3);
    FRIEND_TEST(Test__ucm_lib_cfg__CmdLine, CTor4);
    FRIEND_TEST(Test__ucm_lib_cfg__CmdLine, CTor5);
    FRIEND_TEST(Test__ucm_lib_cfg__CmdLine, CTor6);
    FRIEND_TEST(Test__ucm_lib_cfg__CmdLine, CTor7);
    FRIEND_TEST(Test__ucm_lib_cfg__CmdLine, CTor8);
    FRIEND_TEST(Test__ucm_lib_cfg__CmdLine, getters);

#endif

    static std::unique_ptr<CmdLine> instance_;

    explicit CmdLine(int argc, char** argv) noexcept;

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
        utl::VersionedValue<unsigned> loglevel_{4};
        // string variables
        std::string pidfile_{"/opt/vrte/ucm-pkgmanager/data/ucms.pid"};
        fun::string logfile_{};
        fun::string progname_{"ucm-pkgmanager"};
        std::size_t mem_pool_size_{16777216U};
    };

    explicit CmdLine() noexcept = default;

    CmdLine(CmdLine&&) noexcept      = default;
    CmdLine(const CmdLine&) noexcept = default;

    CmdLine& operator=(CmdLine&&) noexcept      = default;
    CmdLine& operator=(const CmdLine&) noexcept = delete;

    ~CmdLine() = default;

    /// @brief Create the CmdLine instance.
    static CmdLine& create(int argc, char** argv) noexcept;

    /// @brief Get the CmdLine instance.
    static CmdLine& get() noexcept;

    // @brief Destroty the CmdLine instance
    static void destroy() noexcept;

    //void update(CmdLine&& newone) noexcept;

    void prio(int) noexcept;

    const int& prio() const noexcept;

    // long int variables
    const long& lifespan() const noexcept;

    // unsigned int variables
    const unsigned& loglevel() const noexcept;

    // Boolean flags
    const bool& is_daemon() const noexcept;
    const bool& do_syslog() const noexcept;
    const bool& do_aralog() const noexcept;
    const bool& do_conlog() const noexcept;

    // String variables
    //const fun::string& tmpdir() const noexcept;
    const std::string& pidfile() const noexcept;
    const fun::string& logfile() const noexcept;
    const fun::string& progname() const noexcept;

    std::size_t mempool_size() const noexcept;

private:
    int prio_{0};
    Fields fields_{};

    static Fields getopt(int argc, char** argv) noexcept;
};

inline void CmdLine::prio(int newprio) noexcept
{
    prio_ = newprio;
}

inline const int& CmdLine::prio() const noexcept
{
    return prio_;
}

inline const long& CmdLine::lifespan() const noexcept
{
    return fields_.lifespan_.value();
}

inline const unsigned& CmdLine::loglevel() const noexcept
{
    return fields_.loglevel_.value();
}

inline const bool& CmdLine::is_daemon() const noexcept
{
    return fields_.is_daemon_;
}

inline const bool& CmdLine::do_syslog() const noexcept
{
    return fields_.do_syslog_;
}

inline const bool& CmdLine::do_aralog() const noexcept
{
    return fields_.do_aralog_;
}

inline const bool& CmdLine::do_conlog() const noexcept
{
    return fields_.do_conlog_;
}

inline const std::string& CmdLine::pidfile() const noexcept
{
    return fields_.pidfile_;
}

inline const fun::string& CmdLine::logfile() const noexcept
{
    return fields_.logfile_;
}

inline const fun::string& CmdLine::progname() const noexcept
{
    return fields_.progname_;
}

inline std::size_t CmdLine::mempool_size() const noexcept
{
    return fields_.mem_pool_size_;
}

}  // namespace cfg
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

/// @}

#endif  // UCM_AAP_LIBRARY__UCM_LIB_CFG__CMDLINE_H_
