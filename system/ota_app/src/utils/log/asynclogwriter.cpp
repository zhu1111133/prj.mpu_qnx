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

/// @file         swupdate/src/lib/log/asynclogwriter.cpp
/// @brief
/// @copyright    Robert Bosch GmbH 2024
/// @author       IGE1SZH
/// @version
/// @remarks

#include "asynclogwriter.hpp"
#include "logger.hpp"
#include "threadhelper.hpp"
#include "logcontext.hpp"

/* PRQA S 2442,5003 EOF */
// PRQA S 2872 EOF # 2872 data flow analysis: variable value may not be used

namespace bosch
{
namespace bsw
{
namespace swupdate
{
namespace log
{
AsyncLogWriter::AsyncLogWriter(UInt32 maxSize)
    : LogWriter{}
    , m_maxSize{maxSize}
{
    // PRQA S 1724 EOF # RB_DEVIATION_PJ-W3_rcma_1724
    m_thread = std::make_shared<std::thread>([this]() { this->run(); });
}

AsyncLogWriter::~AsyncLogWriter()
{
    try {
        m_exitFlag = true;
        m_sem.post();
        m_thread->join();
        flushAll();
    }
    // coco begin validated: destructor catch blocks are defensive -- thread join and flush do not throw in UT
    // coverity[unclassified_parse_warning] Suppressed false positive: Exception parameter 'e' is intentionally unnamed in logic but kept for potential future logging or debugging. The current block only handles control flow upon failure.
    catch (const std::exception& e) {
        //std::cerr << e.what() << '\n';
    }
    catch (...) {
        //std::cerr << "Unknown exception caught in destructor.'\n'";
    }
    // coco end
}

/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
void AsyncLogWriter::write(const std::shared_ptr<LogContext>& ctx, Logger& logger)
{
    {
        const std::lock_guard<std::mutex> lock(m_mutex);
        // coco begin validated: pending queue never exceeds maxSize in UT; overflow path not triggered
        if (m_pending.size() > m_maxSize) {
            // too busy to flush to disk, abandon the logs in pending list, instead, add a notification log in it.
            std::shared_ptr<LogContext> errorCtx = std::make_shared<LogContext>(LogLevel::LError, __builtin_FILE(), __builtin_FUNCTION(), static_cast<bosch::bsw::UInt32>(__builtin_LINE()), "AsyncLogWriter");
            (*errorCtx) << "too busy to write log, abandon " << m_pending.size() << " lines log!!!";
            m_pending.clear();
            /* PRQA S 3803 EOF #RB_DEVIATION_PJ-W3_qacpp_3803 */
            m_pending.emplace_back(std::make_pair(errorCtx, &logger));
        }
        // coco end
        m_pending.emplace_back(std::make_pair(ctx, &logger));
    }
    m_sem.post();
}

void AsyncLogWriter::run()
{
    utl::ThreadHelper::setThreadName("async log");
    while (!m_exitFlag) {
        m_sem.wait();
        flushAll();
    }
}

void AsyncLogWriter::stop()
{
    m_exitFlag = true;
}

void AsyncLogWriter::flushAll()
{
    decltype(m_pending) tmp;
    {
        const std::lock_guard<std::mutex> lock(m_mutex);
        tmp.swap(m_pending);
    }

    for (auto& it : tmp) {
        it.second->writeChannels(it.first);
    }
}
}  // namespace log
}  // namespace swupdate
}  // namespace bsw
}  // namespace bosch
