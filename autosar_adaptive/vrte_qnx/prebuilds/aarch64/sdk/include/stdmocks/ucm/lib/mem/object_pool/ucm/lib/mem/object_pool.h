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

/// @file         VRTE_UT/stdmocks/ucm/lib/mem/object_pool/ucm/lib/mem/object_pool.h
/// @brief
/// @copyright    Robert Bosch GmbH and ETAS GmbH 2025
/// @author       Vesselin Mladenov
/// @version
/// @remarks
/// @ingroup      bosch_vrte_ucm_lib_mem

#ifndef UCMS_PLATFORM__UCM_LIB_MEM__OBJECT_POOL__H_
#define UCMS_PLATFORM__UCM_LIB_MEM__OBJECT_POOL__H_

#include "ucm/lib/fun/vector.h"
#include <memory>
#include <utility>
#include <functional>
#include <type_traits>

#include "ucm/mock/sequence.h"

#include "ucm/lib/fun/fifo.h"
#include "ucm/lib/fun/cpputils.h"
#include "ucm/lib/mem/aligned_object.h"

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace mem {

template <bool C, class T, std::size_t A = alignof(T)>
class ObjectPool : virtual protected ucm::mock::Sequence
{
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
    explicit ObjectPool(const char*, std::size_t) noexcept
    {}

    template <typename Z = void, typename = typename std::enable_if_t<C, Z>>
    explicit ObjectPool(const char*, std::size_t,
                        create_callback&& f_objcreate) noexcept
    {
        f_objcreate(0, pop<pointer_type>());
    }

    ObjectPool(ObjectPool&&)      = delete;
    ObjectPool(const ObjectPool&) = delete;

    ObjectPool& operator=(ObjectPool&&)      = delete;
    ObjectPool& operator=(const ObjectPool&) = delete;

    virtual ~ObjectPool() = default;

    /// @brief Return the current usage of the pool.
    virtual std::size_t usage() const noexcept { return pop<std::size_t>(); }

    class Deleter final
    {
    public:
        Deleter(pool_type*, pointer_type) noexcept {}

        Deleter(Deleter&)       = default;
        Deleter(Deleter&&)      = default;
        Deleter(const Deleter&) = default;

        Deleter& operator=(Deleter&)       = default;
        Deleter& operator=(Deleter&&)      = default;
        Deleter& operator=(const Deleter&) = default;

        ~Deleter() = default;

        void operator()(T*) noexcept {}
    };

    using shared_ptr = std::shared_ptr<T>;
    using unique_ptr = std::unique_ptr<T, Deleter>;

    template <class... Args>
    static unique_ptr make_nullptr(Args&&...) noexcept
    {
        return unique_ptr(nullptr, Deleter{nullptr, nullptr});
    }

    template <class... Args>
    unique_ptr make_unique_factory(Factory&, Args&&...) noexcept
    {
        auto mem = pop<T*>();
        return unique_ptr(mem, Deleter{nullptr, nullptr});
    }

    template <class... Args>
    unique_ptr make_unique(Args&&...) noexcept
    {
        return unique_ptr(pop<T*>(), Deleter{nullptr, nullptr});
    }

    template <class... Args>
    shared_ptr make_shared(Args&&... args) noexcept
    {
        return make_unique(std::forward<Args>(args)...);
    }

    virtual pointer_type acquire() noexcept { return pop<pointer_type>(); }

    virtual void release(pointer_type) noexcept {}
};

/// @}

}  // namespace mem
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif  // UCMS_PLATFORM__UCM_LIB_MEM__OBJECT_POOL__H_
