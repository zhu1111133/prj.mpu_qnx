//==============================================================================
// C O P Y R I G H T
//------------------------------------------------------------------------------
// Copyright (c) 2025 by Robert Bosch GmbH and ETAS GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH and ETAS GmbH.
// Any unauthorized copy, use or distribution is an offensive act
// against international law and may be prosecuted under federal law.
// Its content is company confidential.
//==============================================================================

/// @file         ucm/lib/ppl/service.h
/// @brief
/// @copyright    Robert Bosch GmbH and ETAS GmbH 2025
/// @author       Vesselin Mladenov
/// @version
/// @remarks
/// @ingroup      bosch_vrte_ucm_lib_ppl

#ifndef UCMS_PLATFORM__UCM_LIB_PPL__SERVICE_H_
#define UCMS_PLATFORM__UCM_LIB_PPL__SERVICE_H_

#include <array>
#include "ucm/lib/fun/vector.h"
#include <memory>

#if defined(UCMS_GTEST_SOURCES)
#include "gtest/gtest_prod.h"
#endif

#include "ucm/lib/ppl/bucket.h"
#include "ucm/lib/app/service.h"
#include "ucm/lib/ppl/pipeline.h"
#include "ucm/lib/rte/sys/service.h"
#include "ucm/lib/mem/object_pool_synced.h"

/// @addtogroup bosch_vrte_ucm_lib_ppl
/// @{

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace ppl {

/// @class Service service.h ucm/lib/ppl/service.h
/// @ingroup bosch_vrte_ucm_lib_ppl
/// @brief Facade class for the pipeline processing.
///
class Service final : public app::Service
{
#if defined(UCMS_GTEST_SOURCES)
    FRIEND_TEST(Test__ucm_lib_ppl__Service, ctor);
    FRIEND_TEST(Test__ucm_lib_ppl__Service, config);
    FRIEND_TEST(Test__ucm_lib_ppl__Service, ppl_acquire);
    FRIEND_TEST(Test__ucm_lib_ppl__Service, ppl_nullptr);
    FRIEND_TEST(Test__ucm_lib_ppl__Service, setup_nolock);
    FRIEND_TEST(Test__ucm_lib_ppl__Service, startoff_nolock);
    FRIEND_TEST(Test__ucm_lib_ppl__Service, shutdown_nolock);
#endif

    using pplCache    = mem::ObjectPoolSynced<false, Pipeline>;
    using sysService  = rte::sys::Service;
    using PoolsConfig = rte::sys::Service::PoolsConfig;

public:
    using ppl_pointer = pplCache::unique_ptr;

    static void adjust(Config& config) noexcept;

    static Config default_config(const PoolsConfig& pools_config) noexcept;

    explicit Service(const Config& config, sysService& sys_service) noexcept;

    Service(Service&&)      = delete;
    Service(Service const&) = delete;

    Service& operator=(Service&&)      = delete;
    Service& operator=(Service const&) = delete;

    ~Service() = default;
    // RULECHECKER_comment(1, 1, check_inherited_member_function_hidden, "AZB-58869 - function with different prototype is not hidden over the hierarchy", false);
    const Config& config() const noexcept;

    ppl_pointer ppl_acquire() noexcept;

    static ppl_pointer ppl_nullptr() noexcept;

protected:
    bool setup_nolock() noexcept override;
    bool startoff_nolock() noexcept override;
    bool shutdown_nolock() noexcept override;

private:
    Config config_{};
    Bucket bucket_;
    sysService& sys_service_;
    size_t num_threads_{0U};
    TokensQStore tok_qstore_;
    pplCache pplcache_;
};

inline const Config& Service::config() const noexcept
{
    return config_;
}

inline Service::ppl_pointer Service::ppl_nullptr() noexcept
{
    return pplCache::make_nullptr();
}

}  // namespace ppl
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

/// @}

#endif  // UCMS_PLATFORM__UCM_LIB_PPL__SERVICE_H_
