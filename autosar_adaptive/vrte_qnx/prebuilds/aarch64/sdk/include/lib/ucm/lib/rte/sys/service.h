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

/// @file         ucm/lib/rte/sys/service.h
/// @brief
/// @copyright    Robert Bosch GmbH and ETAS GmBH 2025
/// @author       Vesselin Mladenov
/// @version
/// @remarks
/// @ingroup bosch_vrte_ucm_lib_rte_sys

#ifndef UCM_AAP_LIBRARY__UCM_LIB_RTE_SYS__SERVICE_H_
#define UCM_AAP_LIBRARY__UCM_LIB_RTE_SYS__SERVICE_H_

#include <memory>

#if defined(UCMS_GTEST_SOURCES)
#include "gtest/gtest_prod.h"
#endif

#include "ucm/lib/fun/set.h"
#include "ucm/lib/cfg/service.h"
#include "ucm/lib/app/service.h"
#include "ucm/lib/rte/sys/thread_pool_entry.h"
#include "ucm/lib/rte/sys/thread_factory_entry.h"

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
#if defined(UCMS_GTEST_SOURCES)
namespace ppl {
struct TestCT__ucm_lib_ppl__Service;
struct TestCT__ucm_lib_ppl__IOTasks;
}  // namespace ppl
#endif
namespace rte {
namespace sys {

class Service final : public app::Service
{
#if defined(UCMS_GTEST_SOURCES)
    friend struct ppl::TestCT__ucm_lib_ppl__IOTasks;
    friend struct ppl::TestCT__ucm_lib_ppl__Service;
    friend class Test__ucm_lib_rte_sys__Service;
    FRIEND_TEST(Test__ucm_lib_rte_sys__Service, CTor);
    FRIEND_TEST(Test__ucm_lib_rte_sys__Service, setup_nolock);
    FRIEND_TEST(Test__ucm_lib_rte_sys__Service, sanity_check);
    FRIEND_TEST(Test__ucm_lib_rte_sys__Service, startoff_nolock);
    FRIEND_TEST(Test__ucm_lib_rte_sys__Service, shutdown_nolock);
    FRIEND_TEST(Test__ucm_lib_rte_sys__Service, create_thread_pools);
    FRIEND_TEST(Test__ucm_lib_rte_sys__Service, get_failure);
    FRIEND_TEST(Test__ucm_lib_rte_sys__Service, get_success);
    FRIEND_TEST(Test__ucm_lib_rte_sys__Service, install);
    FRIEND_TEST(Test__ucm_lib_rte_sys__Service, insert_thread_pool);
    FRIEND_TEST(Test__ucm_lib_rte_sys__Service, create_thread_pools);
    FRIEND_TEST(Test__ucm_lib_rte_sys__Service, create_thread_pools_death);
    FRIEND_TEST(Test__ucm_lib_rte_sys__Service, get_pools_config);
#endif

    // coverity[autosar_cpp14_a0_1_1_violation:FALSE] #49860: The value assigned to this variable is used.
    constexpr static std::size_t num_pipeline_threads{3U};

    using Base = app::Service;

public:
    using TPEntry = ThreadPoolEntry;
    using TFEntry = ThreadFactoryEntry;

    struct PoolsConfig
    {
        TFEntry::Config sys{};
        TFEntry::Config fio{};
        TFEntry::Config dev{};
        TFEntry::Config com{};
        TFEntry::Config cpu{};
    };

    explicit Service(cfg::Service& cfg_service) noexcept;

    Service(Service&&)      = delete;
    Service(const Service&) = delete;

    Service& operator=(Service&&)      = delete;
    Service& operator=(const Service&) = delete;

    ~Service() = default;

    ThreadPool& get(TPEntry::Type type) noexcept;

    bool install(TFEntry::Type type, TFEntry::Item&& item) noexcept;

    const PoolsConfig& pools_config() const noexcept;

protected:
    bool setup_nolock() noexcept override;
    bool startoff_nolock() noexcept override;
    bool shutdown_nolock() noexcept override;

private:
    fun::set<TPEntry, std::less<>> thpools_{};
    fun::set<TFEntry, std::less<>> thfactories_{};
    PoolsConfig pools_config_{};

    bool sanity_check() noexcept;

    bool insert_thread_pool(TFEntry::Type type,
                            std::unique_ptr<ThreadPool>&& pool) noexcept;

    static PoolsConfig
    generate_pools_config(cfg::Service& cfg_service) noexcept;

    bool create_thread_pools() noexcept;
};

inline const Service::PoolsConfig& Service::pools_config() const noexcept
{
    return pools_config_;
}

}  // namespace sys
}  // namespace rte
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif  // UCM_AAP_LIBRARY__UCM_LIB_RTE_SYS__SERVICE_H_
