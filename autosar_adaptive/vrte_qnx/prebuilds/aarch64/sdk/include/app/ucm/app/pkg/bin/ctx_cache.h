//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2024 by Robert Bosch GmbH and ETAS GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH and ETAS GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// @file         ucm/app/pkg/bin/ctx_cache.h
/// @brief
/// @copyright    Robert Bosch GmbH and ETAS GmbH 2024
/// @author       Vesselin Mladenov
/// @version
/// @remarks
/// @ingroup      bosch_vrte_ucm_app_pkg_bin

#ifndef UCM_AAP_LIBRARY__UCM_APP_PKG_BIN__CTX_CACHE_H_
#define UCM_AAP_LIBRARY__UCM_APP_PKG_BIN__CTX_CACHE_H_

#include <mutex>
#include <array>
#include <memory>

#if defined(UCMS_GTEST_SOURCES)
#include "gtest/gtest_prod.h"
#endif

#include "ucm/lib/fun/unordered_map.h"
#include "ucm/lib/rte/sec/service.h"
#include "ucm/lib/pkg/bin/handle.h"
#include "ucm/app/pkg/bin/context.h"

/// @addtogroup bosch_vrte_ucm_app_pkg_bin
/// @{

namespace bosch {
namespace vrte {
namespace ucm {
namespace app {
namespace pkg {
namespace bin {

/// @class CtxCache
/// @ingroup bosch_vrte_ucm_app_pkg_bin
/// @brief The class is a cache for the SWP processing contexts.
///
/// A SWP processing context is composed from the buffers for the Authentication
/// tag and the data processing blocks.
///
/// At the moment the container is based on std::array. Should there be any
/// performance considerations - it can be re-based on some linked list
/// implementation.
///
/// @note At the moment of the initial development only v0102 of the SWP
/// binary format is available. Should UCM supports more than this one
/// additional Context container and Context map needs to be introduced,
/// together with their accessors and this note removed.
///
class CtxCache final
{
#if defined(UCMS_GTEST_SOURCES)
    FRIEND_TEST(Test_ucm_app_pkg_bin_ctx_cache, Ctor);
    FRIEND_TEST(Test_ucm_app_pkg_bin_ctx_cache, v0xxx_acquire);
    FRIEND_TEST(Test_ucm_app_pkg_bin_ctx_cache, v0xxx_acquire_key);
    FRIEND_TEST(Test_ucm_app_pkg_bin_ctx_cache, lock_entry);
    FRIEND_TEST(Test_ucm_app_pkg_bin_ctx_cache, lock_entry_catch);
#endif

    // coverity[autosar_cpp14_a0_1_1_violation:FALSE] #49860: The value assigned to this variable is used.
    constexpr static std::size_t v0xxx_size{8U};
    //constexpr static std::size_t v02xx_size{4U};

public:
    using Handle = lib::pkg::bin::Handle;

private:
    using Entry     = std::shared_ptr<Context>;
    using Cache     = ucm::lib::fun::unordered_map<Handle, Entry>;
    using Store0xxx = std::array<Entry, v0xxx_size>;
    //using Store02xx = std::array<Entry, v02xx_size>;

public:
    explicit CtxCache(lib::rte::sec::Service& sec_service);

    CtxCache(CtxCache&&)      = delete;
    CtxCache(CtxCache const&) = delete;

    CtxCache& operator=(CtxCache&&)      = delete;
    CtxCache& operator=(CtxCache const&) = delete;

    ~CtxCache() = default;

    std::shared_ptr<Context> v0xxx_acquire() noexcept;
    std::shared_ptr<Context> v0xxx_acquire(id_type id) noexcept;

    std::shared_ptr<Context> v0xxx_acquire(const Handle&) noexcept;
    //    std::shared_ptr<Context> v02xx_acquire() noexcept;
    //
    //    std::shared_ptr<Context> v02xx_acquire(const Handle&) noexcept;

private:
    Cache ctx_cache_{};
    Store0xxx ctx_v0xxx_{};
    //Store02xx ctx_v02xx_{};
    mutable std::mutex mutex_{};

    Entry lock_entry(const Handle&, Entry) noexcept;
};

}  // namespace bin
}  // namespace pkg
}  // namespace app
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

/// @}

#endif  // UCM_AAP_LIBRARY__UCM_APP_PKG_BIN__CTX_CACHE_H_
