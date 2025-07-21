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

/// @file         ucm/lib/rte/sys/thread_pool.h
/// @brief
/// @copyright    Robert Bosch GmbH and ETAS GmbH 2025
/// @author       Vesselin Mladenov
/// @version
/// @remarks
/// @ingroup bosch_vrte_ucm_lib_rte_sys

#ifndef UCM_AAP_LIBRARY__UCM_LIB_RTE_SYS__THREAD_POOL_H_
#define UCM_AAP_LIBRARY__UCM_LIB_RTE_SYS__THREAD_POOL_H_

#include <mutex>
#include "ucm/lib/fun/vector.h"

#if defined(UCMS_GTEST_SOURCES)
#include "gtest/gtest_prod.h"
#endif

#include "ucm/lib/rte/sys/thread_handle.h"
#include "ucm/lib/fun/string_view.h"

/// @addtogroup bosch_vrte_ucm_lib_rte_sys
/// @{

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace rte {
namespace sys {

/// @class ThreadPool thread_pool.h ucm/lib/rte/sys/thread_pool.h
/// @ingroup bosch_vrte_ucm_lib_rte_sys
/// @brief Thread pool implementation.
///
/// The ThreadPool provides functionality for managing group of threads
/// with similar characteristics.
///
/// @test UT as defined per the process
/// @test CT test if the implementation properly implements the desired
/// functionality.
class ThreadPool
{
#if defined(UCMS_GTEST_SOURCES)
    FRIEND_TEST(Test__ucm_lib_rte_sys__ThreadPool, CTor);
    FRIEND_TEST(Test__ucm_lib_rte_sys__ThreadPool, init);
    FRIEND_TEST(Test__ucm_lib_rte_sys__ThreadPool, exec);
    FRIEND_TEST(Test__ucm_lib_rte_sys__ThreadPool, join);
    FRIEND_TEST(Test__ucm_lib_rte_sys__ThreadPool, schedule);
#endif

protected:
    using Item = std::unique_ptr<ThreadHandle>;
    using List = fun::vector<Item>;

    explicit ThreadPool(std::size_t psize, std::size_t qsize,
                        fun::string&& name);

public:
    /// @brief Defines possible classes for the @ref ThreadPool.
    enum class SchedClass : unsigned
    {
        kSYS,  // OS interacting threads
        kFIO,  // FS interacting threads
        kDEV,  // Device interacting threads, i.e. FLA
        kCOM,  // COM interacting threads, i.e. COM, network
        kCPU,  // Heavy CPU usage interacting threads
    };

    /// @brief Defines configuration parameters for the @ref ThreadPool.
    struct Config
    {
        std::size_t qsize{0U};  // queue size
        std::size_t psize{0U};  // number of threads
        fun::string_view name{};
    };

    ThreadPool(ThreadPool&&)      = delete;
    ThreadPool(const ThreadPool&) = delete;

    ThreadPool& operator=(ThreadPool&&)      = delete;
    ThreadPool& operator=(const ThreadPool&) = delete;

    virtual ~ThreadPool() = default;

    /// @brief Read accessor for the size of the pool.
    std::size_t pool_size() const noexcept;

    /// @brief Read accessor for the base name of the pool.
    const fun::string& pool_name() const noexcept;

    /// @brief Initialize the handles in the pool.
    ///
    /// @returns true On success
    /// @returns false On failure
    bool init() noexcept;

    /// @brief Synchronously spawn the thread.
    ///
    /// @returns true On success
    /// @returns false On failure
    bool exec() noexcept;

    /// @brief Synchronously join the thread.
    ///
    /// @returns true On success
    /// @returns false On failure
    bool join() noexcept;

    /// @brief Schedule a @ref ThreadTask for execution
    bool schedule(std::shared_ptr<ThreadTask> task) noexcept;

protected:
    List& handles() & noexcept;

    std::size_t queue_size() const noexcept;

private:
    List handles_;
    fun::string name_;
    std::size_t curr_{0U};
    std::size_t qsize_;
    mutable std::mutex mutex_{};
};

inline std::size_t ThreadPool::pool_size() const noexcept
{
    return handles_.size();
}

inline const fun::string& ThreadPool::pool_name() const noexcept
{
    return name_;
}

inline ThreadPool::List& ThreadPool::handles() & noexcept
{
    return handles_;
}

inline std::size_t ThreadPool::queue_size() const noexcept
{
    return qsize_;
}

}  // namespace sys
}  // namespace rte
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

/// @}

#endif  // UCM_AAP_LIBRARY__UCM_LIB_RTE_SYS__THREAD_POOL_H_
