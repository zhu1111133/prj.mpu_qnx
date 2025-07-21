//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2023 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// @file         VRTE_UT/stdmocks/ucm/lib/mem/aligned_object/ucm/lib/mem/aligned_object.h
/// @brief
/// @copyright    Robert Bosch GmbH 2023
/// @author       Vesselin Mladenov
/// @version
/// @remarks
/// @ingroup      bosch_vrte_ucm_lib_mem

#ifndef UCMS_PLATFORM__UCM_LIB_MEM__ALIGNED_OBJECT__H_
#define UCMS_PLATFORM__UCM_LIB_MEM__ALIGNED_OBJECT__H_

#include <type_traits>

#include "ucm/mock/sequence.h"

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace mem {

template <typename T, std::size_t A = alignof(T)>
class AlignedObject : virtual protected ucm::mock::Sequence
{
public:
    using type = T;

    explicit AlignedObject() noexcept = default;

    AlignedObject(AlignedObject&&)      = default;
    AlignedObject(const AlignedObject&) = delete;

    AlignedObject& operator=(AlignedObject&&)      = delete;
    AlignedObject& operator=(const AlignedObject&) = delete;

    ~AlignedObject() = default;

    T* get() noexcept { return pop<T*>(); }

    const T* get() const noexcept { return pop<const T*>(); }

    template <
        class... Args,
        std::enable_if_t<(std::is_nothrow_destructible<T>::value &&
                          std::is_nothrow_constructible<T, Args...>::value),
                         bool> = true>
    void ctor(Args&&...) noexcept
    {}

    void dtor() noexcept {}

    explicit operator bool() const noexcept { return pop<bool>(); }
};

}  // namespace mem
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif  // UCMS_PLATFORM__UCM_LIB_MEM__ALIGNED_OBJECT__H_
