//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2023 by Robert Bosch GmbH and ETAS GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// @file         ucm/lib/fbs/flat_buff.h
/// @brief
/// @copyright    Robert Bosch GmbH and ETAS GmbH 2023
/// @author       Vesselin Mladenov
/// @version
/// @remarks
/// @ingroup      bosch_vrte_ucm_lib_fbs

#ifndef UCMS_PLATFORM__UCM_LIB_FBS__FLAT_BUFF_H_
#define UCMS_PLATFORM__UCM_LIB_FBS__FLAT_BUFF_H_

#include <memory>

#if defined(UCMS_GTEST_SOURCES)
#include "gtest/gtest_prod.h"
#endif

// RULECHECKER_comment(1, 4, check_pragma_usage, "AZB-59047 - suppressed warnings from other FCs", false);
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Weffc++"
#include <flatbuffers/flatbuffers.h>
#pragma GCC diagnostic pop

#include "ucm/lib/fun/vector.h"

/// @addtogroup bosch_vrte_ucm_lib_fbs
/// @{

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace fbs {

/// @brief Flatbuffers raw pointer and buffer wrapper
/// @tparam T Auto-generated Flatbuffers main table type
template <typename T>
class FBuff final
{
#if defined(UCMS_GTEST_SOURCES)
    FRIEND_TEST(Test_ucm_lib_fbs__FBuff, CTor);
#endif
    // coverity[autosar_cpp14_m0_1_8_violation:FALSE]:#68036 This is used as Deleter, default deleter will deallocate T type,which is not expected;
    static void phony_free(const T*) {}

    using pointer_type = std::unique_ptr<const T, decltype(&phony_free)>;

public:
    using membuff_type = fun::vector<uint8_t>;

    /// @brief Construct by using byte fun::vector
    /// @param buff
    explicit FBuff(membuff_type buff) noexcept
        : valid_{false}, buff_{std::move(buff)}, pointer_{nullptr, &phony_free}
    {
        if (not buff_.empty()) {
            pointer_ = pointer_type{flatbuffers::GetRoot<T>(buff_.data()),
                                    &phony_free};
            valid_   = verify();
        }
    }

    /// @brief Construct by using vector pointer and size
    /// @param buff
    /// @param size
    explicit FBuff(const void* buff, size_t size) noexcept
        : valid_{false}, buff_{}, pointer_{nullptr, &phony_free}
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

    FBuff& operator=(FBuff&&)      = default;
    FBuff& operator=(const FBuff&) = delete;

    ~FBuff() = default;

    /// @brief Get pointed data reference
    /// @return ref to pointed data
    const T& get() const noexcept { return *pointer_.get(); }

    /// @brief Get pointed data reference
    /// @return ref to pointed data
    const T& operator()() const noexcept { return *pointer_.get(); }

    /// @brief Get flatbuffers validity flag
    /// @return validity flag
    const bool& valid() const noexcept { return valid_; }

private:
    bool valid_{false};
    membuff_type buff_{};
    pointer_type pointer_{nullptr, &phony_free};

private:
    /// @brief Verify consistency of the buffer
    /// @return verification result
    bool verify() noexcept
    {
        if (buff_.empty()) {
            return false;
        }
#if 0 // Verifier is obsolete - does not work with references
        auto verifier{::flatbuffers::Verifier{buff_.data(), buff_.size()}};
        if (not pointer_) {
            return false;
        }
        if (not pointer_->Verify(verifier)) {
            return false;
        }
#endif
        return true;
    }
};

}  // namespace fbs
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

/// @}

#endif  // UCMS_PLATFORM__UCM_LIB_FBS__FLAT_BUFF_H_
