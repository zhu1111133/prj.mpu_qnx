//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2023 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// @file         VRTE_UT/stdmocks/ucm/lib/mem/aligned_pointer/ucm/lib/mem/aligned_pointer.h
/// @brief
/// @copyright    Robert Bosch GmbH 2023
/// @author       Vesselin Mladenov
/// @version
/// @remarks
/// @ingroup      bosch_vrte_ucm_lib_mem

#ifndef UCMS_PLATFORM__UCM_LIB_MEM__ALIGNED_POINTER__H_
#define UCMS_PLATFORM__UCM_LIB_MEM__ALIGNED_POINTER__H_

#include <memory>
#include <type_traits>

#include "ucm/mock/sequence.h"
#include "ucm/lib/mem/aligned_object.h"

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace mem {

template <typename T, std::size_t A = alignof(T)>
class AlignedPointer : virtual protected ucm::mock::Sequence
{
public:
    using object_type = AlignedObject<T, A>;

    explicit AlignedPointer() noexcept = default;

    AlignedPointer(AlignedPointer&&)      = default;
    AlignedPointer(const AlignedPointer&) = delete;

    AlignedPointer& operator=(AlignedPointer&&)      = delete;
    AlignedPointer& operator=(const AlignedPointer&) = delete;

    ~AlignedPointer() noexcept = default;

    class Deleter final
    {
    public:
        Deleter(object_type*) noexcept {}

        Deleter(Deleter&)       = default;
        Deleter(Deleter&&)      = default;
        Deleter(const Deleter&) = default;

        Deleter& operator=(Deleter&)       = default;
        Deleter& operator=(Deleter&&)      = default;
        Deleter& operator=(const Deleter&) = default;

        ~Deleter() = default;

        void operator()(T*) noexcept {}
    };

    using shared_ptr_type = std::shared_ptr<T>;
    using unique_ptr_type = std::unique_ptr<T, Deleter>;

    template <class... Args>
    unique_ptr_type make_unique(Args&&...) noexcept
    {
        return unique_ptr_type(pop<T*>(), Deleter{nullptr});
    }

    template <class... Args>
    shared_ptr_type make_shared(Args&&... args) noexcept
    {
        return make_unique(std::forward<Args>(args)...);
    }
};

}  // namespace mem
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif  // UCMS_PLATFORM__UCM_LIB_MEM__ALIGNED_POINTER__H_
