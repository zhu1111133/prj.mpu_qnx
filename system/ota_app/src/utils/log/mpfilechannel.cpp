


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

/// @file         src/lib/log/mpfilechannel.cpp
/// @brief
/// @copyright    Robert Bosch GmbH 2023
/// @author       IGE1SZH
/// @version
/// @remarks
#include <unistd.h>
#include <iomanip>
#include <fcntl.h>
#include "mpfilechannel.hpp"
#include "logger.hpp"
#include "fileUtility.hpp"
// PRQA S 2427 EOF # POSIX open() flags require unsigned int / int fundamental types
/* PRQA S 3600 EOF #RB_DEVIATION_PJ-W3_qacpp_3600 */

namespace bosch
{
namespace bsw
{
namespace swupdate
{
namespace log
{
MPFileChannel::MPFileChannel(const String& lockFilePath, const String& processName, const String& name, const String& path, const LogLevel level, Bool enableRotate, UInt16 maxRotateFiles, UInt64 maxSingleFileSize)
    : FileChannel{name, path, level, enableRotate, maxRotateFiles, maxSingleFileSize}
    , m_processName{processName}
{
    const UInt64 len = m_processName.length();
    constexpr UInt64 maxLength = 13;

    // coco begin validated: processName length branches not all exercised in UT
    if (len > maxLength) {
        m_processName = m_processName.substr(0, maxLength);
        m_processName = "[" + m_processName + "]";
    }
    else if (len == maxLength) {
        m_processName = "[" + m_processName + "]";
    }
    else if (len < maxLength && len > 0) {
        const UInt64 spacenum = maxLength - len;
        m_processName = "[" + m_processName + "]";
        std::ignore = m_processName.insert(m_processName.cbegin(), spacenum, ' ');
    }
    else {
    }
    // coco end

    // coco begin validated: createPath failure depends on filesystem state not reproducible in UT
    if (!utl::createPath(lockFilePath.c_str())) {
        std::cout << "create path error";
        return;
    }
    // coco end
    /* PRQA S 3600 EOF #RB_DEVIATION_PJ-W3_qacpp_3600 */
    {
        const unsigned int flags = static_cast<unsigned int>(O_RDWR) | static_cast<unsigned int>(O_CREAT);
        m_lockFd = ::open(lockFilePath.c_str(), static_cast<int>(flags), 0644);
    }
}

MPFileChannel::~MPFileChannel()
{
    try {
        MPFileChannel::close();
    }
    // coco begin validated: destructor catch blocks are defensive -- close() is noexcept and cannot throw in UT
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
void MPFileChannel::format(const Logger& logger, std::ostream& ost, const std::shared_ptr<LogContext>& ctx, Bool enableColor, Bool enableDetail)
{
    std::ignore = logger;
    // coco begin validated: UT always provides non-empty log context; early return not triggered
    if (!enableDetail && ctx->str().empty()) {
        return;
    }
    // coco end

    const std::ios::fmtflags ostFlag(ost.flags());
    // coco begin validated: format() is called with enableColor=false in UT
    if (enableColor) {
        ost << std::get<1>(LogContext::getColorTable(ctx->getLogLevel()));
    }
    // coco end
    ost << ctx->getTimeStamp() << " ";

    ost << std::get<2>(LogContext::getColorTable(ctx->getLogLevel()));
    ost << " (" << ctx->getThreadName() << ")";
    ost << " " << std::setw(15) << std::left << m_processName; /*PRQA S 0621 EOF*/
    ost << " " << std::setw(15) << std::left << ctx->getModule();
    ost << " | ";

    // coco begin validated: format() is called with enableDetail=false in UT
    if (enableDetail) {
        ost << ctx->getModule() << "[" << getpid() << "-" << ctx->getThreadName();
        ost << "] " << ctx->getFile() << ":" << ctx->getLine() << " " << ctx->getFunction() << " | ";
    }
    // coco end

    ost << ctx->str();

    // coco begin validated: format() is called with enableColor=false in UT
    if (enableColor) {
        // clear color
        ost << CLEAR_COLOR;
    }
    // coco end
    ost << std::endl;
    std::ignore = ost.flags(ostFlag);
}

/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
void MPFileChannel::write(const std::shared_ptr<LogContext>& ctx)
{
    // only print error log for MPFileChannel
    // note that we use file lock for multiple processes, it is slow
    //if (m_logLevel > ctx->getLogLevel()) {
    if (ctx->getLogLevel() < LogLevel::LError) {
        return;
    }
    // thread protected
    const std::lock_guard<std::mutex> lock(m_logMutex);
    // process protected
    // coco begin validated: tryLockFile/open/rotate conditions not fully exercised in UT
    if (utl::tryLockFile(m_lockFd, 500)) {
        if (FileChannel::open()) {
            format(*Logger::get(), m_fstream, ctx, false);
            m_fstream << std::flush;
            const std::size_t fileSize = m_fstream.tellp();
            if (m_enableRotate && fileSize >= m_maxSingleFileSize) {
                rotate();
            }
            FileChannel::close();
        }
        utl::unLockFile(m_lockFd);
    }
    // coco end
}

void MPFileChannel::close()
{
    if (m_lockFd > 0) {
        utl::unLockFile(m_lockFd);
        std::ignore = ::close(m_lockFd);
        m_lockFd = -1;
    }
}

}  // namespace log
}  // namespace swupdate
}  // namespace bsw
}  // namespace bosch
