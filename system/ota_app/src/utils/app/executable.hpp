/// ==============================================================================
/// C O P Y R I G H T
/// ------------------------------------------------------------------------------
/// Copyright (c) 2025 by Robert Bosch GmbH. All rights reserved.
///
/// The reproduction, distribution and utilization of this file as
/// well as the communication of its contents to others without express
/// authorization is prohibited. Offenders will be held liable for the
/// payment of damages. All rights reserved in the event of the grant
/// of a patent, utility model or design.
/// ==============================================================================

/// @file         src/utils/app/executable.hpp
/// @brief
/// @copyright    Robert Bosch GmbH 2025
/// @author       IGE1SZH
/// @version
/// @remarks

#ifndef EXECUTABLE_HPP
#define EXECUTABLE_HPP
#include <atomic>

namespace Executable
{
// PRQA S 1525 EOF #RB_DEVIATION_PJ - W3_rcma_1525
// PRQA S 1723 EOF #RB_DEVIATION_PJ - W3_rcma_1723
// PRQA S 2311 EOF #RB_DEVIATION_PJ - W3_qacpp_2311
// Inline `stopMain` is intentionally visible across translation units and
// is used as the global termination flag for executables.
// PRQA S 1723 EOF # 1723 reused symbols across independent executables # RB_DEVIATION_PJ-W3_qacpp_1723
inline std::atomic<bool> stopMain{false}; // PRQA S 1176, 1723 # C++17 inline variable is intentional; reused across independent executable targets
}  // namespace Executable
#endif
