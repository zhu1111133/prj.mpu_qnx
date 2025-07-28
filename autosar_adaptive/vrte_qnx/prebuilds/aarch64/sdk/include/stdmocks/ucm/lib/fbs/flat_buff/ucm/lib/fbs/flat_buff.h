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

/// @file         ucm/lib/fbs/flat_buff.h
/// @brief
/// @copyright    Robert Bosch GmbH and ETAS GmbH 2025
/// @author       Vesselin Mladenov
/// @version
/// @remarks

#ifndef UCMS_PLATFORM__UCM_LIB_FBS__FLAT_BUFF_H_
#define UCMS_PLATFORM__UCM_LIB_FBS__FLAT_BUFF_H_

#include "ucm/lib/fun/vector.h"
#include <memory>

#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Weffc++"
#include "flatbuffers/flatbuffers.h"
#pragma GCC diagnostic pop

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace fbs {

template <typename T>
class FBuff final
{
    static void phony_free(const T*) {}

    using pointer_type = std::unique_ptr<const T, decltype(&phony_free)>;

public:
    using membuff_type = fun::vector<uint8_t>;

    explicit FBuff(membuff_type buff) noexcept
        : valid_{false}
        , buff_{std::move(buff)}
        , pointer_{nullptr, &phony_free}
    {
        if (not buff_.empty()) {
            pointer_ = pointer_type{flatbuffers::GetRoot<T>(buff_.data()),
                                    &phony_free};
            valid_   = verify();
        }
    }

    explicit FBuff(const void* buff, size_t size) noexcept
        : valid_{false}
        , buff_{}
        , pointer_{nullptr, &phony_free}
    {

        if ((buff != nullptr) and (size > 0U)) {
            buff_    = membuff_type(static_cast<const uint8_t*>(buff),
                                    static_cast<const uint8_t*>(buff) + size);
            pointer_ = pointer_type{flatbuffers::GetRoot<T>(buff_.data()),
                                    &phony_free};
            valid_   = verify();
        }
    }

    FBuff(FBuff&&) noexcept = default;
    FBuff(const FBuff&)     = delete;

    FBuff& operator=(FBuff&&) noexcept = default;
    FBuff& operator=(const FBuff&)     = delete;

    ~FBuff() = default;

    const T& get() const noexcept { return *pointer_.get(); }

    const T& operator()() const noexcept { return *pointer_.get(); }

    const bool& valid() const noexcept { return valid_; }

private:
    bool valid_{false};
    membuff_type buff_{};
    pointer_type pointer_{nullptr, &phony_free};

private:
    bool verify() noexcept
    {
        if (buff_.empty()) {
            return false;
        }
        if (not pointer_) {
            return false;
        }
        return true;
    }
};

}  // namespace fbs
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif  // UCMS_PLATFORM__UCM_LIB_FBS__FLAT_BUFF_H_
