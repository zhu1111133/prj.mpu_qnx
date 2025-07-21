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

/// @file         ucm/lib/fbs/iterable.h
/// @brief
/// @copyright    Robert Bosch GmbH and ETAS GmbH 2023
/// @author       Maurizio Lanza
/// @version
/// @remarks
/// @ingroup      bosch_vrte_ucm_lib_fbs

#ifndef UCMS_PLATFORM__UCM_LIB_FBS__ITERABLE_H_
#define UCMS_PLATFORM__UCM_LIB_FBS__ITERABLE_H_

#include "ucm/lib/fun/vector.h"
#include <memory>
#include <iterator>
#include <cstddef>

#if defined(UCMS_GTEST_SOURCES)
#include "gtest/gtest_prod.h"
#endif

#include "ucm/lib/fbs/iterator.h"
#include "ucm/lib/fun/result.h"
#include "ucm/lib/err/error.h"

/// @addtogroup bosch_vrte_ucm_lib_fbs
/// @{

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace fbs {

/// Flatbuffers Vector to model item iterable object converter
/// @tparam S Flatbuffers source type
/// @tparam D Model destination type
template <typename S, typename D>
class Iterable
{
public:
    using const_iterator = lib::fbs::Iterator<S, D>;
    using Result         = lib::fun::Result<D, lib::err::Error>;
    using VectorPtr      = const flatbuffers::Vector<flatbuffers::Offset<S>>*;

    /// @brief Constructs iterable object from flatbuffers vector
    /// @param vec
    explicit Iterable(VectorPtr vec) : vec_{vec} {}
    // RULECHECKER_comment(1, 1, check_incomplete_data_member_construction, "AZB-57333 - The default constructor member initialization is not required.", false);
    Iterable(Iterable&&)      = default;
    Iterable(const Iterable&) = delete;

    Iterable& operator=(Iterable&&)      = delete;
    Iterable& operator=(const Iterable&) = delete;

    /// @brief Iterable size
    /// @return size
    virtual size_t size() const noexcept
    {
        if (vec_ == nullptr) {
            return 0U;
        }
        return static_cast<size_t>(vec_->size());
    }

    /// @brief End iterator
    /// @return iterator
    virtual const_iterator end() const noexcept
    {
        if (vec_ == nullptr) {
            return begin();
        }
        return (begin() + vec_->size());
    }

    /// @brief Begin iterator
    /// @return iterator
    virtual const_iterator begin() const noexcept
    {
        return const_iterator{vec_};
    }

    /// @brief End constant iterator
    /// @return iterator
    virtual const_iterator cend() const noexcept { return end(); }

    /// @brief Begin constant iterator
    /// @return iterator
    virtual const_iterator cbegin() const noexcept { return begin(); }

    virtual ~Iterable() = default;

    /// @brief Object at position
    /// @return Result type (error if invalid index)
    virtual Result operator[](uint32_t idx) const noexcept
    {
        if ((begin() + idx) < end()) {
            return Result{*(begin() + idx)};
        }
        return Result{lib::err::Error{lib::err::UCMCode::kBadArgument}};
    }

    /// @brief Object at position
    /// @return Result type (error if invalid index)
    virtual Result at(uint32_t idx) const noexcept
    {
        if ((begin() + idx) < end()) {
            return Result{*(begin() + idx)};
        }
        return Result{lib::err::Error{lib::err::UCMCode::kBadArgument}};
    }

private:
    VectorPtr vec_;
};

/// @}

}  // namespace fbs
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif  // UCMS_PLATFORM__UCM_LIB_FBS__ITERABLE_H_
