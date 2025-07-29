// =============================================================================
//  C O P Y R I G H T
// -----------------------------------------------------------------------------
//  Copyright (c) 2025 by Robert Bosch GmbH and ETAS GmbH. All rights reserved.
//
//  The reproduction, distribution and utilization of this file as
//  well as the communication of its contents to others without express
//  authorization is prohibited. Offenders will be held liable for the
//  payment of damages. All rights reserved in the event of the grant
//  of a patent, utility model or design.
// =============================================================================

/// @file         ucm/lib/mem/object_pool.h
/// @brief
/// @copyright    Robert Bosch GmbH and ETAS GmbH 2025
/// @author       Vesselin Mladenov
/// @version
/// @remarks
/// @ingroup      bosch_vrte_ucm_lib_mem

#ifndef UCMS_PLATFORM__UCM_LIB_MEM__OBJECT_POOL__H_
#define UCMS_PLATFORM__UCM_LIB_MEM__OBJECT_POOL__H_

#include <memory>
#include <utility>
#include <functional>
#include <type_traits>

#if defined(UCMS_GTEST_SOURCES)
#include "gtest/gtest_prod.h"
#endif

#include "ucm/lib/fun/fifo.h"
#include "ucm/lib/fun/string.h"
#include "ucm/lib/fun/vector.h"
#include "ucm/lib/fun/cpputils.h"
#include "ucm/lib/mem/tracer.h"
#include "ucm/lib/mem/aligned_object.h"

/// @addtogroup bosch_vrte_ucm_lib_mem
/// @{

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace mem {

/// @class ObjectPool object_pool.h ucm/lib/mem/object_pool.h
/// @ingroup bosch_vrte_ucm_lib_fun
/// @brief An object pool with constant complexity based on \ref AlignedObject.
///
template <bool C, class T, std::size_t A = alignof(T)>
class ObjectPool
{
#if defined(UCMS_GTEST_SOURCES)
    FRIEND_TEST(Test__ucm_lib_mem__ObjectPool, ctor);
    FRIEND_TEST(Test__ucm_lib_mem__ObjectPool, allocs1);
    FRIEND_TEST(Test__ucm_lib_mem__ObjectPool, allocs2);
    FRIEND_TEST(Test__ucm_lib_mem__ObjectPool, deleter);
#endif

public:
    using pool_type    = ObjectPool<C, T, A>;
    using object_type  = AlignedObject<T, A>;
    using pointer_type = object_type*;
    using index_type   = fun::FIFO::value_type;
    using value_type   = typename object_type::type;

    constexpr static auto call_ctor{not C};

    static const char* mkname(const char* name) noexcept
    {
        return name == nullptr ? "ObjectPool" : name;
    }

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
    explicit ObjectPool(const char* name, std::size_t size) noexcept
        : tracer_{mkname(name)}
        , fifo_{size, size}
    {
        // coverity[UNCAUGHT_EXCEPT] this exception happen only when qnx7 binaries are linked to qnx8 c++ lib, in which case we abort
        ocache_.resize(size);
        // coverity[UNCAUGHT_EXCEPT] this exception happen only when qnx7 binaries are linked to qnx8 c++ lib, in which case we abort
        pcache_.resize(size);
        for (std::size_t i{0U}; i < size; ++i) {
            pcache_[i] = &ocache_[i];
        }
    }

    template <typename Z = void, typename = typename std::enable_if_t<C, Z>>
    explicit ObjectPool(const char* name, std::size_t size,
                        create_callback f_objcreate) noexcept
        : tracer_{mkname(name)}
        , fifo_{size, size}
    {
        // coverity[UNCAUGHT_EXCEPT] this exception happen only when qnx7 binaries are linked to qnx8 c++ lib, in which case we abort
        ocache_.resize(size);
        // coverity[UNCAUGHT_EXCEPT] this exception happen only when qnx7 binaries are linked to qnx8 c++ lib, in which case we abort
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
            : pool_{pool}
            , pobj_{pobj}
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

    virtual pointer_type
    acquire(Tracer::sloc_type sloc = Tracer::sloc_type::current()) noexcept
    {
        auto rp{fifo_.rpos()};
        bool ok{fifo_.del()};
        if (not ok) {
            return nullptr;
        }

        tracer_.acquire(rp, fifo_.wpos(), sloc);
        if (pcache_[rp] == nullptr) {
            oslog_abort(tracer_.dump("ObjectPool::acquire(" LINE_STRING ")"));
            static_cast<void>(fifo_.add());
            return nullptr;
        }
        if (not call_ctor and not pcache_[rp]->get()) {
            oslog_abort(tracer_.dump("ObjectPool::acquire(" LINE_STRING ")"));
            static_cast<void>(fifo_.add());
            return nullptr;
        }

        auto ptr{pcache_[rp]};
        pcache_[rp] = nullptr;
        static_cast<void>(lib::fun::add_overflow(usage_, 1U, &usage_));
        return ptr;
    }

    virtual void
    release(pointer_type ptr,
            Tracer::sloc_type sloc = Tracer::sloc_type::current()) noexcept
    {
        if (ptr == nullptr) {
            return;
        }
        if (not call_ctor and not ptr->get()) {
            oslog_abort(tracer_.dump("ObjectPool::release(" LINE_STRING ")"));
            return;
        }

        auto wp{fifo_.wpos()};
        bool ok{fifo_.add()};
        tracer_.release(fifo_.rpos(), wp, sloc);

        if (not ok) {
            oslog_abort(tracer_.dump("ObjectPool::release(" LINE_STRING ")"));
            return;
        }
        if (pcache_[wp] != nullptr) {
            oslog_abort(tracer_.dump("ObjectPool::release(" LINE_STRING ")"));
            return;
        }
        pcache_[wp] = ptr;
        static_cast<void>(lib::fun::sub_overflow(usage_, 1U, &usage_));
    }

private:
    Tracer tracer_;
    fun::FIFO fifo_;
    std::size_t usage_{0U};
    fun::vector<object_type> ocache_{};
    fun::vector<pointer_type> pcache_{};
};

/// @}

}  // namespace mem
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif  // UCMS_PLATFORM__UCM_LIB_MEM__OBJECT_POOL__H_
