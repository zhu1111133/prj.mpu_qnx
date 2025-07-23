//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2022 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// @file         ucm/lib/cfg/service.h
/// @brief
/// @copyright    Robert Bosch GmbH 2022
/// @author       Vesselin Mladenov
/// @version
/// @remarks

#ifndef UCM_AAP_LIBRARY__UCM_LIB_CFG__SERVICE__H_
#define UCM_AAP_LIBRARY__UCM_LIB_CFG__SERVICE__H_

#include <mutex>
#include <memory>

#if defined(UCMS_GTEST_SOURCES)
#include "gtest/gtest_prod.h"
#endif

#include "ucm/error.h"
#include "ucm/lib/cfg/table.h"
#include "ucm/lib/cfg/parser.h"
#include "ucm/lib/app/service.h"

/// @defgroup bosch_vrte_ucm_lib_cfg__Service__ut COM Service class
/// @ingroup bosch_vrte_ucm_lib_cfg__ut
/// @{

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace cfg {

/// @brief Declaration for UCM wide COM service.
class Service final : public app::Service
{
#if defined(UCMS_GTEST_SOURCES)
    FRIEND_TEST(Test__ucm_lib_cfg__Service, CTor);
    FRIEND_TEST(Test__ucm_lib_cfg__Service, ParserSet);
    FRIEND_TEST(Test__ucm_lib_cfg__Service, SetupNolock);
    FRIEND_TEST(Test__ucm_lib_cfg__Service, StartoffNolock);
    FRIEND_TEST(Test__ucm_lib_cfg__Service, ShutdownNolock);
#endif

    using Base = app::Service;

public:
    explicit Service() noexcept;

    Service(Service&&)                 = delete;
    Service(const Service&)            = delete;

    Service& operator=(Service&&)      = delete;
    Service& operator=(const Service&) = delete;

    ~Service()                         = default;

    Table& table() & noexcept;
    const Table& table() const& noexcept;

    ucm::OldError parser_set(std::unique_ptr<Parser>&& instance) noexcept;

protected:
    bool setup_nolock() noexcept override;
    bool startoff_nolock() noexcept override;
    bool shutdown_nolock() noexcept override;

private:
    Table table_{};
    std::unique_ptr<Parser> parser_{};
};

inline Table& Service::table() & noexcept
{
    return table_;
}

inline const Table& Service::table() const& noexcept
{
    return table_;
}

}  // namespace cfg
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

/// @}

#endif  // UCM_AAP_LIBRARY__UCM_LIB_CFG__SERVICE__H_
