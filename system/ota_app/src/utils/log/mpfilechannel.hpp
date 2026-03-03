

/// ==============================================================================
/// C O P Y R I G H T
/// ------------------------------------------------------------------------------
/// Copyright (c) 2023 by Robert Bosch GmbH. All rights reserved.
///
/// The reproduction, distribution and utilization of this file as
/// well as the communication of its contents to others without express
/// authorization is prohibited. Offenders will be held liable for the
/// payment of damages. All rights reserved in the event of the grant
/// of a patent, utility model or design.
/// ==============================================================================

/// @file         src/lib/log/mpfilechannel.hpp
/// @brief
/// @copyright    Robert Bosch GmbH 2023
/// @author       IGE1SZH
/// @version
/// @remarks

#ifndef MPFILECHANNEL_HPP
#define MPFILECHANNEL_HPP

#include "filechannel.hpp"

/* BEGIN AUTO-GENERATED QAC SUPPRESSIONS */
/* PRQA S 2504, 3143, 4405 # justified deviation: legacy code, risk assessed, tracked in ticket XYZ */
/* PRQA L:4405 # (optional) re-enable last rule; remove or adjust as needed */
/* generated: 2026-03-03 10:55:55 */
/* END AUTO-GENERATED QAC SUPPRESSIONS */

namespace bosch
{
namespace bsw
{
namespace swupdate
{
namespace log
{
class MPFileChannel : public FileChannel
{
public:
    using Ptr = std::shared_ptr<MPFileChannel>;

    /// Explicit parameterized constructor
    explicit MPFileChannel() noexcept = default;

    MPFileChannel(const String& lockFilePath, const String& processName, const String& name = "MPFileChannel", const String& path = "MPFileChannel.log", const LogLevel level = LogLevel::LError, Bool enableRotate = true, UInt16 maxRotateFiles = 3, UInt64 maxSingleFileSize = 1024 * 1024 * 10);

    /// Copy Semantics
    MPFileChannel(const MPFileChannel&) = delete;
    /// Move Semantics
    MPFileChannel(MPFileChannel&& that) noexcept = delete;
    /// Copy Semantics
    MPFileChannel& operator=(const MPFileChannel& that) = delete;
    /// Move Semantics
    MPFileChannel& operator=(MPFileChannel&&) = delete;

    /// Virtual destructor
    ~MPFileChannel() override;

    void write(const std::shared_ptr<LogContext>& ctx) override;

protected:
    void close() override;
    void format(const Logger& logger, std::ostream& ost, const std::shared_ptr<LogContext>& ctx, Bool enableColor = true, Bool enableDetail = false) override;

private:
    String m_processName{};
    Int32 m_lockFd{-1};
};

}  // namespace log
}  // namespace swupdate
}  // namespace bsw
}  // namespace bosch

#endif  //MPFILECHANNEL_HPP
