//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2023 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// @file         VRTE_UT/stdmocks/ucm/lib/rte/sys/thread_pool/ucm/lib/rte/sys/thread_pool.h
/// @brief
/// @copyright    Robert Bosch GmbH 2023
/// @author       Vesselin Mladenov
/// @version
/// @remarks
/// @ingroup bosch_vrte_ucm_lib_rte_sys

#ifndef UCM_AAP_LIBRARY__UCM_LIB_RTE_SYS__THREAD_POOL_H_
#define UCM_AAP_LIBRARY__UCM_LIB_RTE_SYS__THREAD_POOL_H_

#include "ucm/mock/sequence.h"

#include "ucm/lib/rte/sys/thread_handle.h"
#include "ucm/lib/fun/string_view.h"

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace rte {
namespace sys {

class ThreadPool : virtual protected ucm::mock::Sequence
{
protected:
    using Item = std::unique_ptr<ThreadHandle>;
    using List = fun::vector<Item>;

    explicit ThreadPool(std::size_t, std::size_t, fun::string&&) {}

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
        std::size_t qsize{0U}; // queue size
        std::size_t psize{0U}; // number of threads
        fun::string_view name{};
    };

    ThreadPool(ThreadPool&&)      = delete;
    ThreadPool(const ThreadPool&) = delete;

    ThreadPool& operator=(ThreadPool&&)      = delete;
    ThreadPool& operator=(const ThreadPool&) = delete;

    virtual ~ThreadPool() = default;

    std::size_t pool_size() const noexcept { return pop<std::size_t>(); }

    const fun::string& pool_name() const noexcept
    {
        return pop<const fun::string&>();
    }

    bool init() noexcept { return pop<bool>(); }

    bool exec() noexcept { return pop<bool>(); }

    bool join() noexcept { return pop<bool>(); }

    bool schedule(std::shared_ptr<ThreadTask>) noexcept { return pop<bool>(); }

protected:
    List& handles() & noexcept { return pop<List&>(); }

    std::size_t queue_size() const noexcept { return pop<std::size_t>(); }
};

}  // namespace sys
}  // namespace rte
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

/// @}

#endif  // UCM_AAP_LIBRARY__UCM_LIB_RTE_SYS__THREAD_POOL_H_
