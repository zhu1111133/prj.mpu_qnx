//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// @copyright (c) 2023 Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

#ifndef PIPC_SA_UTILS_EXPECT_HPP
#define PIPC_SA_UTILS_EXPECT_HPP

/**
 * @brief Macros to give the compiler hints for condition probability.
 *
 * For time-critical code sections these hints provide optimization
 * possibilities to restructure the code for the 'hot path' of execution.
 *
 * Background info:
 * Code is usually structured to check for certain errors and do an early return
 * with an error code, in case there is one. In the hot execution path without
 * errors this can lead to lots of false conditions and resulting forward jumps,
 * which require a correct branch prediction to minimize the pipeline penalties.
 * However, BTB sizes are limited and non-taken branches are generally more
 * efficient than taken ones.
 *
 * This feature is encapsulated in a macro, because it is currently still
 * compiler-dependent. From C++20 on this will be part of the standard
 * (see https://en.cppreference.com/w/cpp/language/attributes/likely).
 */

#ifdef __GNUC__

#    define EXPECT_LIKELY(exp) (__builtin_expect(static_cast<long>(exp), 1) != 0)
#    define EXPECT_UNLIKELY(exp) (__builtin_expect(static_cast<long>(exp), 0) != 0)

#endif // __GNUC__

#endif // PIPC_SA_UTILS_EXPECT_HPP
