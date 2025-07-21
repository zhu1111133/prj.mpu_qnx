//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2023 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// @file         VRTE_UT/stdmocks/ucm/lib/mem/object_pool_synced/ucm/lib/mem/object_pool_synced.h
/// @brief
/// @copyright    Robert Bosch GmbH 2023
/// @author       Vesselin Mladenov
/// @version
/// @remarks
/// @ingroup      bosch_vrte_ucm_lib_mem

#ifndef UCMS_PLATFORM__UCM_LIB_MEM__OBJECT_POOL_SYNCED__H_
#define UCMS_PLATFORM__UCM_LIB_MEM__OBJECT_POOL_SYNCED__H_

#include <mutex>
#include <utility>
#include <condition_variable>

#include "ucm/mock/sequence.h"

#include "ucm/lib/mem/object_pool.h"

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace mem {

template <bool C, class T, std::size_t A = alignof(T)>
class ObjectPoolSynced : public ObjectPool<C, T, A>,
                         virtual protected ucm::mock::Sequence
{
    using Mutex = std::mutex;
    using CondV = std::condition_variable;
    using Base  = ObjectPool<C, T, A>;

public:
    using unique_ptr      = typename Base::unique_ptr;
    using shared_ptr      = typename Base::shared_ptr;
    using object_type     = typename Base::object_type;
    using pointer_type    = typename Base::pointer_type;
    using create_callback = typename Base::create_callback;

    explicit ObjectPoolSynced(const char* name, std::size_t size) noexcept
        : Base{name, size}
    {}

    explicit ObjectPoolSynced(const char* name, std::size_t size,
                              create_callback&& f_objcreate) noexcept
        : Base{name, size, std::move(f_objcreate)}
    {}

    ObjectPoolSynced(ObjectPoolSynced&&)      = delete;
    ObjectPoolSynced(const ObjectPoolSynced&) = delete;

    ObjectPoolSynced& operator=(ObjectPoolSynced&&)      = delete;
    ObjectPoolSynced& operator=(const ObjectPoolSynced&) = delete;

    ~ObjectPoolSynced() = default;

    /// @brief Return the current usage of the pool.
    std::size_t usage() const noexcept override { return pop<std::size_t>(); }

    void abort() noexcept {}

    template <class... Args>
    unique_ptr make_unique_wait(unsigned, Args&&...) noexcept
    {
        return unique_ptr(pop<T*>, typename Base::Deleter{nullptr, nullptr});
    }

    template <class... Args>
    shared_ptr make_shared_wait(unsigned milli, Args&&... args) noexcept
    {
        return make_unique_wait(milli, std::forward<Args>(args)...);
    }

    pointer_type acquire() noexcept override { return Base::acquire(); }

    void release(pointer_type) noexcept override {}

    pointer_type acquire(unsigned) noexcept { return Base::acquire(); }
};

}  // namespace mem
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif  // UCMS_PLATFORM__UCM_LIB_MEM__OBJECT_POOL_SYNCED__H_
