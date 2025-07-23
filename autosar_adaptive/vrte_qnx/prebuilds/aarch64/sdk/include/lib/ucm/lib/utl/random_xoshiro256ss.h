// =============================================================================
//  C O P Y R I G H T
// -----------------------------------------------------------------------------
//  Copyright (c) 2024 by ETAS GmbH. All rights reserved.
//
//  This file is property of ETAS GmbH.
//  Any unauthorized copy, use or distribution is an offensive act
//  against international law and may be prosecuted under federal law.
//  Its content is company confidential.
// =============================================================================

/// @file         ucm/lib/utl/random_xoshiro256ss.h
/// @brief
/// @copyright    ETAS GmbH 2024
/// @author       Arthur Pichlkostner
/// @version
/// @remarks

#ifndef UCMS_PLATFORM__UCM_LIB_UTL__RANDOM_XOSHIRO256SS_H_
#define UCMS_PLATFORM__UCM_LIB_UTL__RANDOM_XOSHIRO256SS_H_

#include "ucm/lib/fun/result.h"
#include "ucm/lib/err/error.h"
#include "ucm/lib/types.h"

#if defined(UCMS_GTEST_SOURCES)
#include <gtest/gtest_prod.h>
#endif

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace utl {

/// @class RandomXoshiro256ss
/// @brief A class for generating random numbers using the Xoshiro256** algorithm.
///
/// This file contains the declaration of the RandomXoshiro256ss class, which is used for generating random numbers using the Xoshiro256** algorithm (https://arxiv.org/abs/1805.01407).
///
/// The RandomXoshiro256ss class provides methods for initializing the random number generator, generating 32-bit and 64-bit random numbers, and generating random numbers within a specified range.
class RandomXoshiro256ss final
{

#if defined(UCMS_GTEST_SOURCES)
    FRIEND_TEST(Test__ucm_lib_utl__RandomXoshiro256ss, init1);
    FRIEND_TEST(Test__ucm_lib_utl__RandomXoshiro256ss, init2);
    FRIEND_TEST(Test__ucm_lib_utl__RandomXoshiro256ss, generate_u32);
    FRIEND_TEST(Test__ucm_lib_utl__RandomXoshiro256ss, generate_u64);
    FRIEND_TEST(Test__ucm_lib_utl__RandomXoshiro256ss, generate_min_max);
    FRIEND_TEST(Test__ucm_lib_utl__RandomXoshiro256ss, uniqueness);
    FRIEND_TEST(Test__ucm_lib_utl__RandomXoshiro256ss, uniqueness_64);
#endif

public:
    /// @brief The state of the random number generator.
    enum class State
    {
        kInit,
        kReady
    };

    /// @brief The type of the random number generator state.
    using RandomStateType = std::array<uint64_t, 4>;

public:
    RandomXoshiro256ss() noexcept;
    virtual ~RandomXoshiro256ss() noexcept = default;

    /// @brief Initializes the random number generator with the specified seed.
    /// @return
    lib::err::Error init() noexcept;

    /// @brief Initializes the random number generator with the specified seed.
    /// @param seed The seed to initialize the random number generator.
    lib::err::Error init(RandomStateType& seed) noexcept;

    /// @brief Generates a 32-bit random number.
    /// @return
    lib::fun::Result<uint32_t, lib::err::Error> generate_u32() noexcept;

    /// @brief Generates a 64-bit random number.
    /// @return
    lib::fun::Result<uint64_t, lib::err::Error> generate_u64() noexcept;

private:
    /// @brief After initialization, the random number generator is run for a number of iterations to ensure that the state is well mixed.
    void iterate_state() noexcept;

private:
    /// @brief The state of the random number generator.
    State state_{State::kInit};
    /// @brief The state of the random number generator.
    RandomStateType random_state_{};
};

}  // namespace utl
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif  // UCMS_PLATFORM__UCM_LIB_UTL__RANDOM_XOSHIRO256SS_H_
