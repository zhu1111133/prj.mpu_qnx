//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2023 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// @file         ucm/lib/fbs/iterable.h
/// @brief
/// @copyright    Robert Bosch GmbH 2023
/// @author       Maurizio Lanza
/// @version
/// @remarks

#ifndef UCMS_PLATFORM__UCM_LIB_FBS__ITERABLE_H_
#define UCMS_PLATFORM__UCM_LIB_FBS__ITERABLE_H_

#include "ucm/lib/fun/vector.h"
#include <memory>
#include <iterator>
#include <cstddef>

#include "ucm/lib/fbs/iterator.h"
#include "ucm/lib/fun/result.h"
#include "ucm/lib/err/error.h"

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace fbs {

template <typename S, typename D>
class Iterable
{
public:
    using const_iterator = lib::fbs::Iterator<S, D>;
    using Result         = lib::fun::Result<D, lib::err::Error>;
    using VectorPtr      = const flatbuffers::Vector<flatbuffers::Offset<S>>*;

    explicit Iterable(VectorPtr vec) : vec_{vec} {}

    Iterable(Iterable&&)      = default;
    Iterable(const Iterable&) = delete;

    Iterable& operator=(Iterable&&)      = delete;
    Iterable& operator=(const Iterable&) = delete;

    virtual size_t size() const noexcept
    {
        if (vec_ == nullptr) {
            return 0U;
        }
        return static_cast<size_t>(vec_->size());
    }

    virtual const_iterator end() const noexcept
    {
        return (begin() + vec_->size());
    }

    virtual const_iterator begin() const noexcept
    {
        return const_iterator(vec_);
    }

    virtual const_iterator cend() const noexcept { return end(); }

    virtual const_iterator cbegin() const noexcept { return begin(); }

    virtual ~Iterable() = default;

    virtual Result operator[](uint32_t idx) const noexcept
    {
        if ((begin() + idx) < end()) {
            return Result{*(begin() + idx)};
        }
        return Result{lib::err::Error{lib::err::UCMCode::kBadArgument}};
    }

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

}  // namespace fbs
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif  // UCMS_PLATFORM__UCM_LIB_FBS__ITERABLE_H_
