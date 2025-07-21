//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2024 by Robert Bosch GmbH and ETAS GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// @file         ucm/tar/mem/aligned_object.h
/// @brief
/// @copyright    Robert Bosch GmbH and ETAS GmbH 2024
/// @author       Vesselin Mladenov
/// @version
/// @remarks
/// @ingroup      bosch_vrte_ucm_tar_mem

#ifndef SAFE_TAR__UCM_TAR_MEM__ALIGNED_OBJECT__H_
#define SAFE_TAR__UCM_TAR_MEM__ALIGNED_OBJECT__H_

#include <type_traits>

#if defined(UCMS_GTEST_SOURCES)
#include "gtest/gtest_prod.h"
#endif

#include "ucm/tar/fun/oslog.h"
#include "ucm/tar/fun/cpputils.h"

/// @addtogroup bosch_vrte_ucm_tar_mem
/// @{

namespace bosch {
namespace vrte {
namespace ucm {
namespace tar {
namespace mem {

/// @class AlignedObject aligned_object.h ucm/tar/mem/aligned_object.h
/// @ingroup bosch_vrte_ucm_tar_mem
/// @brief The class provides a container able to hold any type of object.
/// The storage for the object is part of the class itself and is properly
/// aligned. A safety check if performed not to:
/// -# Destroy non-constructed object
/// -# Call the constructor on already constructed object (logic error - abort)
///
template <typename T, std::size_t A = alignof(T)>
class AlignedObject
{
#if defined(UCMS_GTEST_SOURCES)
    FRIEND_TEST(Test__ucm_tar_mem__AlignedObject, sizes);
    FRIEND_TEST(Test__ucm_tar_mem__AlignedObject, operations);
    FRIEND_TEST(Test__ucm_tar_mem__AlignedObject, ctor_abort);
#endif

public:
    using type = T;

    explicit AlignedObject() noexcept = default;

    AlignedObject(AlignedObject&&) noexcept = default;
    AlignedObject(const AlignedObject&)     = delete;

    AlignedObject& operator=(AlignedObject&&)      = delete;
    AlignedObject& operator=(const AlignedObject&) = delete;

    ~AlignedObject() { dtor(); }

    /// @brief Return a pointer to the underlying aligned storage.
    T* get() noexcept
    {
        return null_ ? nullptr : fun::launder(reinterpret_cast<T*>(&storage_));
    }

    /// @brief Return a pointer to the underlying aligned storage.
    const T* get() const noexcept
    {
        return null_ ? nullptr
                     : fun::launder(reinterpret_cast<const T*>(&storage_));
    }

    /// @brief Invoke the constructor on the underlying aligned storage.
    template <
        class... Args,
        std::enable_if_t<(std::is_nothrow_destructible<T>::value &&
                          std::is_nothrow_constructible<T, Args...>::value),
                         bool> = true>
    void ctor(Args&&... args) noexcept
    {
        if (null_ == false) {
            oslog_abort(
                "Bogus attempt to construct! "
                "AlignedObject::Deleter (" LINE_STRING ")");
        }
        ::new (&storage_) T(std::forward<Args>(args)...);
        null_ = false;
    }

    /// @brief Invoke the destructor on the underlying aligned storage.
    void dtor() noexcept
    {
        if (not null_) {
            fun::launder(reinterpret_cast<T*>(&storage_))->~T();
            null_ = true;
        }
    }

    /// @brief Evaluate in boolean context and return true if the underlying
    /// object is constructed.
    explicit operator bool() const noexcept { return not null_; }

private:
    bool null_{true};
    std::aligned_storage_t<sizeof(T), A> storage_{};
};

}  // namespace mem
}  // namespace tar
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

/// @}

#endif  // SAFE_TAR__UCM_TAR_MEM__ALIGNED_OBJECT__H_
