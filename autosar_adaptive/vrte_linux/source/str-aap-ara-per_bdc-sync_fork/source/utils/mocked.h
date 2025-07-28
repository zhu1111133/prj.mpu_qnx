/// @copyright 2023 Robert Bosch GmbH. All rights reserved.

#ifndef UTILS_MOCKED_H
#define UTILS_MOCKED_H

namespace utils
{

/// @brief Unit type, only defined in UTs, to prevent a constructor from being used in a regular context.
/// @note  Can be passed by reference, even when not defined.
class MockedT;

#if defined(ARA_PER_UT) || defined(ARA_PER_SCT)
class MockedT
{ };

constexpr MockedT mocked;
#endif

}  // namespace utils

#endif  // UTILS_MOCKED_H
