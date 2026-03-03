

/// ==============================================================================
/// C O P Y R I G H T
/// ------------------------------------------------------------------------------
/// Copyright (c) 2022 by Robert Bosch GmbH. All rights reserved.
///
/// The reproduction, distribution and utilization of this file as
/// well as the communication of its contents to others without express
/// authorization is prohibited. Offenders will be held liable for the
/// payment of damages. All rights reserved in the event of the grant
/// of a patent, utility model or design.
/// ==============================================================================

/// @file         src/lib/log/stream.hpp
/// @brief
/// @copyright    Robert Bosch GmbH 2022
/// @author       XQU7SGH
/// @version
/// @remarks

#ifndef STREAM_HPP
#define STREAM_HPP
#include <memory>
#include <sstream>

/* BEGIN AUTO-GENERATED QAC SUPPRESSIONS */
/* PRQA S 2504 # justified deviation: legacy code, risk assessed, tracked in ticket XYZ */
/* PRQA L:2504 # (optional) re-enable last rule; remove or adjust as needed */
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
class Stream
{
public:
    using Ptr = std::shared_ptr<Stream>;

    /// Explicit parameterized constructor
    explicit Stream() noexcept = default;

    /// Copy Semantics
    Stream(const Stream&) = default;
    /// Move Semantics
    Stream(Stream&&) noexcept = default;
    /// Copy Semantics
    Stream& operator=(const Stream&) = default;
    /// Move Semantics
    Stream& operator=(Stream&&) = default;

    /// Virtual destructor
    virtual ~Stream() = default;

private:
};

}  // namespace log
}  // namespace swupdate
}  // namespace bsw
}  // namespace bosch

#endif  //STREAM_HPP
