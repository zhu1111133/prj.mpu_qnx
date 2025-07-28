//==============================================================================
// C O P Y R I G H T
//------------------------------------------------------------------------------
// Copyright (c) 2023 by Robert Bosch GmbH and ETAS GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH and ETAS GmbH.
// Any unauthorized copy, use or distribution is an offensive act
// against international law and may be prosecuted under federal law.
// Its content is company confidential.
//==============================================================================

/// @file         ucm/lib/mem/aligned_pointer.h
/// @brief
/// @copyright    Robert Bosch GmbH and ETAS GmbH 2023
/// @author       Vesselin Mladenov
/// @version
/// @remarks
/// @ingroup      bosch_vrte_ucm_lib_mem

#ifndef UCMS_PLATFORM__UCM_LIB_MEM__ALIGNED_POINTER__H_
#define UCMS_PLATFORM__UCM_LIB_MEM__ALIGNED_POINTER__H_

#include <memory>
#include <type_traits>

#if defined(UCMS_GTEST_SOURCES)
#include "gtest/gtest_prod.h"
#endif

#include "ucm/lib/fun/oslog.h"
#include "ucm/lib/fun/cpputils.h"
#include "ucm/lib/mem/aligned_object.h"

/// @addtogroup bosch_vrte_ucm_lib_mem
/// @{

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace mem {

/// @class AlignedPointer aligned_pointer.h ucm/lib/mem/aligned_pointer.h
/// @ingroup bosch_vrte_ucm_lib_mem
/// @brief The class provides a container able to hold any type of object.
/// The class is composed of an \ref AlignedObject and can construct and
/// return share/unique pointer to the underlying for \ref AlingedObject type.
/// A safety check is performed not to call the destructor of a pointer which
/// does not point to the underlying \ref AlignedObject storage.
///
template <typename T, std::size_t A = alignof(T)>
class AlignedPointer
{
#if defined(UCMS_GTEST_SOURCES)
    FRIEND_TEST(Test__ucm_lib_mem__AlignedPointer, sizes);
    FRIEND_TEST(Test__ucm_lib_mem__AlignedPointer, operations);
    FRIEND_TEST(Test__ucm_lib_mem__AlignedPointer, deleter);
#endif

public:
    using object_type = AlignedObject<T, A>;

    explicit AlignedPointer() noexcept = default;

    AlignedPointer(AlignedPointer&&) noexcept = default;
    AlignedPointer(const AlignedPointer&) = delete;

    AlignedPointer& operator=(AlignedPointer&&)      = delete;
    AlignedPointer& operator=(const AlignedPointer&) = delete;

    ~AlignedPointer() noexcept = default;

    /// @brief A deleter class for which calls the object destructor.
    class Deleter final
    {
    public:
        Deleter(object_type* object) noexcept : object_{object} {}
        // RULECHECKER_comment(1, 3, check_incomplete_data_member_construction, "AZB-57333 - The default constructor member initialization is not required.", false);
        Deleter(Deleter&)       = default;
        Deleter(Deleter&&)      = default;
        Deleter(const Deleter&) = default;

        Deleter& operator=(Deleter&)       = default;
        Deleter& operator=(Deleter&&)      = default;
        Deleter& operator=(const Deleter&) = default;

        ~Deleter() = default;

        /// @brief Call the destructor for a pointer.
        void operator()(T* ptr) noexcept
        {
            if (object_ != nullptr and ptr != nullptr) {
                if (ptr != object_->get()) {
                    oslog_abort(
                        "Bogus attempt to destroy! "
                        "AlignedPointer::Deleter (" LINE_STRING ")");
                }
                object_->dtor();
            }
        };

    private:
        object_type* object_;
    };

    using shared_ptr_type = std::shared_ptr<T>;
    using unique_ptr_type = std::unique_ptr<T, Deleter>;

    /// @brief Return a std::unique_ptr with custom Deleter.
    template <class... Args>
    unique_ptr_type make_unique(Args&&... args) noexcept
    {
        object_.ctor(std::forward<Args>(args)...);
        return unique_ptr_type(object_.get(), Deleter{&object_});
    }

    /// @brief Return a std::shared_ptr with custom Deleter.
    template <class... Args>
    shared_ptr_type make_shared(Args&&... args) noexcept
    {
        return make_unique(std::forward<Args>(args)...);
    }

private:
    object_type object_{};
};

}  // namespace mem
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

/// @}

#endif  // UCMS_PLATFORM__UCM_LIB_MEM__ALIGNED_POINTER__H_
