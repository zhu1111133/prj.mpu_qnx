//==============================================================================
// C O P Y R I G H T
//------------------------------------------------------------------------------
// Copyright (c) 2024 by Robert Bosch GmbH and ETAS GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH and ETAS GmbH.
// Any unauthorized copy, use or distribution is an offensive act
// against international law and may be prosecuted under federal law.
// Its content is company confidential.
//==============================================================================

/// @file         ucm/tar/mem/object_pool.h
/// @brief
/// @copyright    Robert Bosch GmbH and ETAS GmbH 2024
/// @author       Vesselin Mladenov
/// @version
/// @remarks
/// @ingroup      bosch_vrte_ucm_tar_mem

#ifndef SAFE_TAR__UCM_TAR_MEM__OBJECT_POOL__H_
#define SAFE_TAR__UCM_TAR_MEM__OBJECT_POOL__H_

#include <memory>
#include <utility>
#include <functional>
#include <type_traits>

#if defined(UCMS_GTEST_SOURCES)
#include "gtest/gtest_prod.h"
#endif

#include "ucm/tar/fun/fifo.h"
#include "ucm/tar/fun/cpputils.h"
#include "ucm/tar/mem/aligned_object.h"
#include "ucm/tar/fun/vector.h"

/// @addtogroup bosch_vrte_ucm_tar_mem
/// @{

namespace bosch {
namespace vrte {
namespace ucm {
namespace tar {
namespace mem {

/// @class ObjectPool object_pool.h ucm/tar/mem/object_pool.h
/// @ingroup bosch_vrte_ucm_tar_mem
/// @brief An object pool with constant complexity based on \ref AlignedObject.
///
template <bool C, class T, std::size_t A = alignof(T)>
class ObjectPool
{
#if defined(UCMS_GTEST_SOURCES)
    FRIEND_TEST(Test__ucm_tar_mem__ObjectPool, ctor);
    FRIEND_TEST(Test__ucm_tar_mem__ObjectPool, allocs1);
    FRIEND_TEST(Test__ucm_tar_mem__ObjectPool, allocs2);
    FRIEND_TEST(Test__ucm_tar_mem__ObjectPool, deleter);
#endif

public:
    using pool_type    = ObjectPool<C, T, A>;
    using object_type  = AlignedObject<T, A>;
    using pointer_type = object_type*;
    using index_type   = fun::FIFO::value_type;

    constexpr static auto call_ctor{not C};

public:
    class Factory
    {
    public:
        template <class... Rest>
        void operator()(pointer_type pobj, Rest&&... args) noexcept
        {
            pobj->ctor(std::forward<Rest>(args)...);
        }
    };

public:
    static std::size_t objects_vector_bytes_size(std::size_t size) noexcept
    {
        return sizeof(object_type) * size;
    }

    static std::size_t pointers_vector_bytes_size(std::size_t size) noexcept
    {
        return sizeof(pointer_type) * size;
    }

    using create_callback = std::function<void(std::size_t, pointer_type)>;

    template <typename Z = void, typename = typename std::enable_if_t<not C, Z>>
    explicit ObjectPool(std::size_t size) noexcept : fifo_{size, size}
    {
        ocache_.resize(size);
        pcache_.resize(size);
        for (std::size_t i{0U}; i < size; ++i) {
            pcache_[i] = &ocache_[i];
        }
    }

    template <typename Z = void, typename = typename std::enable_if_t<C, Z>>
    explicit ObjectPool(std::size_t size, create_callback f_objcreate) noexcept
        : fifo_{size, size}
    {
        ocache_.resize(size);
        pcache_.resize(size);
        for (std::size_t i{0U}; i < size; ++i) {
            pcache_[i] = &ocache_[i];
            f_objcreate(i, &ocache_[i]);
        }
    }

    ObjectPool(ObjectPool&&)      = delete;
    ObjectPool(const ObjectPool&) = delete;

    ObjectPool& operator=(ObjectPool&&)      = delete;
    ObjectPool& operator=(const ObjectPool&) = delete;

    virtual ~ObjectPool() = default;

    /// @brief Return the current usage of the pool.
    virtual std::size_t usage() const noexcept { return usage_; }

    class Deleter final
    {
    public:
        Deleter(pool_type* pool, pointer_type pobj) noexcept
            : pool_{pool}, pobj_{pobj}
        {}
        // RULECHECKER_comment(1, 3, check_incomplete_data_member_construction, "AZB-57333 - The default constructor member initialization is not required.", false);
        Deleter(Deleter&)       = default;
        Deleter(Deleter&&)      = default;
        Deleter(const Deleter&) = default;

        Deleter& operator=(Deleter&)       = default;
        Deleter& operator=(Deleter&&)      = default;
        Deleter& operator=(const Deleter&) = default;

        ~Deleter() = default;

        void operator()(T* ptr) noexcept
        {
            if (pool_ != nullptr and ptr != nullptr and pobj_ != nullptr) {
                if (ptr != pobj_->get()) {
                    oslog_abort("ObjectPool::Deleter(" LINE_STRING ")");
                }
                if (call_ctor) {
                    pobj_->dtor();
                }
                pool_->release(pobj_);
            }
        };

    private:
        pool_type* pool_;
        pointer_type pobj_;
    };

    using shared_ptr = std::shared_ptr<T>;
    using unique_ptr = std::unique_ptr<T, Deleter>;

    template <class... Args>
    static unique_ptr make_nullptr(Args&&...) noexcept
    {
        return unique_ptr(nullptr, Deleter{nullptr, nullptr});
    }

    template <class... Args>
    unique_ptr make_unique_factory(Factory& ff, Args&&... args) noexcept
    {
        auto ptr{acquire()};
        if (ptr == nullptr) {
            return make_nullptr(std::forward<Args>(args)...);
        }

        ff(ptr, std::forward<Args>(args)...);

        return unique_ptr(ptr->get(), Deleter{this, ptr});
    }

    template <class... Args>
    unique_ptr make_unique(Args&&... args) noexcept
    {
        auto ptr{acquire()};
        if (ptr == nullptr) {
            return make_nullptr(std::forward<Args>(args)...);
        }
        if (call_ctor) {
            ptr->ctor(std::forward<Args>(args)...);
        }
        return unique_ptr(ptr->get(), Deleter{this, ptr});
    }

    template <class... Args>
    shared_ptr make_shared(Args&&... args) noexcept
    {
        return make_unique(std::forward<Args>(args)...);
    }

    virtual pointer_type acquire() noexcept
    {
        auto rp{fifo_.rpos()};
        bool ok{fifo_.del()};
        if (not ok) {
            return nullptr;
        }
        oslog_abort("ObjectCache::acquire(" LINE_STRING ")",
                    [&]() -> bool { return pcache_[rp] == nullptr; });
        oslog_abort("ObjectCache::acquire(" LINE_STRING ")", [&]() -> bool {
            return not call_ctor and not pcache_[rp]->get();
        });
        auto ptr{pcache_[rp]};
        pcache_[rp] = nullptr;
        static_cast<void>(tar::fun::add_overflow(usage_, 1U, &usage_));
        return ptr;
    }

    virtual void release(pointer_type ptr) noexcept
    {
        if (ptr == nullptr) {
            return;
        }

        auto wp{fifo_.wpos()};
        bool ok{fifo_.add()};
        oslog_abort("ObjectCache::release(" LINE_STRING ")",
                    [&]() -> bool { return not ok; });
        oslog_abort("ObjectCache::release(" LINE_STRING ")",
                    [&]() -> bool { return pcache_[wp] != nullptr; });
        oslog_abort("ObjectCache::release(" LINE_STRING ")",
                    [&]() -> bool { return not call_ctor and not ptr->get(); });
        pcache_[wp] = ptr;
        static_cast<void>(fun::sub_overflow(usage_, 1U, &usage_));
    }

private:
    fun::FIFO fifo_;
    std::size_t usage_{0U};
    fun::vector<object_type> ocache_{};
    fun::vector<pointer_type> pcache_{};
};

/// @}

}  // namespace mem
}  // namespace tar
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif  // SAFE_TAR__UCM_TAR_MEM__OBJECT_POOL__H_
