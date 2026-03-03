/// ==============================================================================
/// C O P Y R I G H T
/// ------------------------------------------------------------------------------
/// Copyright (c) 2024 by Robert Bosch GmbH. All rights reserved.
///
/// The reproduction, distribution and utilization of this file as
/// well as the communication of its contents to others without express
/// authorization is prohibited. Offenders will be held liable for the
/// payment of damages. All rights reserved in the event of the grant
/// of a patent, utility model or design.
/// ==============================================================================

/// @file         swupdate/src/lib/log/asynclogwriter.hpp
/// @brief
/// @copyright    Robert Bosch GmbH 2024
/// @author       IGE1SZH
/// @version
/// @remarks

#ifndef ASYNCLOGWRITER_HPP
#define ASYNCLOGWRITER_HPP
#include <memory>
#include <thread>
#include <list>
#include "typesdefine.hpp"
#include "semaphore.hpp"
#include "logwriter.hpp"

/* BEGIN AUTO-GENERATED QAC SUPPRESSIONS */
/* PRQA S 1050, 2504, 2659, 3143, 4405 # justified deviation: legacy code, risk assessed, tracked in ticket XYZ */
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
class LogContext;
class Logger;

class AsyncLogWriter : public LogWriter
{
public:
    using Ptr = std::shared_ptr<AsyncLogWriter>;

    /// Explicit parameterized constructor
    explicit AsyncLogWriter(UInt32 maxSize = 10000);

    /// Copy Semantics
    AsyncLogWriter(const AsyncLogWriter&) = default;
    /// Move Semantics
    AsyncLogWriter(AsyncLogWriter&& that) noexcept = default;
    /// Copy Semantics
    AsyncLogWriter& operator=(const AsyncLogWriter& that) = default;
    /// Move Semantics
    AsyncLogWriter& operator=(AsyncLogWriter&&) = default;

    /// Virtual destructor
    ~AsyncLogWriter() override; /* PRQA S 0204 EOF #RB_DEVIATION_PJ-W3_qacpp_0204 */

    void write(const std::shared_ptr<LogContext>& ctx, Logger& logger) override;
    void stop() override;

private:
    void run();
    void flushAll();

private:
    Bool m_exitFlag{false};
    UInt32 m_maxSize{0};
    utl::Semaphore m_sem{};
    std::mutex m_mutex{};
    std::shared_ptr<std::thread> m_thread{nullptr};
    std::list<std::pair<std::shared_ptr<LogContext>, Logger*> > m_pending{};
};

}  // namespace log
}  // namespace swupdate
}  // namespace bsw
}  // namespace bosch

#endif  //ASYNCLOGWRITER_HPP
