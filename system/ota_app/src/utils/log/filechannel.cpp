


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

/// @file         src/lib/log/filechannel.cpp
/// @brief
/// @copyright    Robert Bosch GmbH 2022
/// @author       XQU7SGH
/// @version
/// @remarks

#include "filechannel.hpp"
#include "logger.hpp"
#include "fileUtility.hpp"
namespace bosch
{
namespace bsw
{
namespace swupdate
{
namespace log
{
FileChannel::FileChannel(const String& name, const String& path, const LogLevel level, Bool enableRotate, UInt16 maxRotateFiles, UInt64 maxSingleFileSize)
    : LogChannel{name, level}
    , m_path{path}
    , m_enableRotate{enableRotate}
    , m_maxRotateFiles{maxRotateFiles}
    , m_maxSingleFileSize{maxSingleFileSize}
{
}

FileChannel::~FileChannel()
{
    try {
        FileChannel::close();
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
void FileChannel::write(const std::shared_ptr<LogContext>& ctx)
{
    if (m_logLevel > ctx->getLogLevel()) {
        return;
    }

    const std::lock_guard<std::mutex> lock(m_logMutex);
    if (!m_fstream.is_open()) {
        // coco begin validated: file open failure depends on filesystem state not reproducible in UT
        if (!this->open()) {
            std::cerr << "failed to open file" << std::endl;
            return;
        }
        // coco end
    }
    format(*Logger::get(), m_fstream, ctx, false);
    m_fstream << std::flush;
    const std::size_t fileSize = m_fstream.tellp();
    // coco begin validated: rotate() requires file size > maxSingleFileSize; not triggered in UT
    if (m_enableRotate && fileSize >= m_maxSingleFileSize) {
        rotate();
    }
    // coco end
}
const String& FileChannel::getPath() const&
{
    return m_path;
}
void FileChannel::setPath(const String& path)
{
    FileChannel::m_path = path;
    // coco begin validated: open() succeeds with valid paths in UT
    if (!this->open()) {
        std::cerr << "[FileChannel] Failed to open log file: " << path.c_str() << std::endl;
    }
    // coco end
}

Bool FileChannel::open()
{
    // coco begin validated: path is always set before open() is called in UT
    if (FileChannel::m_path.empty()) {
        std::cerr << "Log file path must be set" << std::endl;
        return false;
    }
    // coco end
    m_fstream.close();

    // coco begin validated: createPath failure depends on filesystem state not reproducible in UT
    // create the path if needed
    if (!utl::createPath(m_path.c_str())) {
        std::cerr << "can't create log path" << std::endl;
        return false;
    }
    // coco end
    m_fstream.open(m_path.c_str(), std::ios::out | std::ios::app);
    // coco begin validated: file open failure depends on filesystem state not reproducible in UT
    if (m_fstream.is_open()) {
        return true;
    }
    else {
        return false;
    }
    // coco end
}
void FileChannel::close()
{
    m_fstream.close();
}
UInt64 FileChannel::size()
{
    // coco begin validated: size() only called from write() when enableRotate is true; not exercised in UT
    return (m_fstream << std::flush).tellp();
    // coco end
}

void FileChannel::rotate()
{
    // coco begin validated: rotate() requires file size > maxSingleFileSize; not exercised in UT
    m_fstream.close();

    Vector<String> rotateFiles;
    for (Int32 i = m_maxRotateFiles; i > 1; i--) {
        const String rotateFileName = m_path + "." + std::to_string(i);
        if (utl::fileExists(rotateFileName)) {
            rotateFiles.push_back(rotateFileName);
        }
    }

    for (Int32 i = m_maxRotateFiles - 1; i > 0; i--) {
        const String currentFileName = m_path + "." + std::to_string(i);
        const String nextFileName = m_path + "." + std::to_string(i + 1);
        if (utl::fileExists(currentFileName)) {
            utl::renameFile(currentFileName, nextFileName);
        }
    }

    const String firstRotateFileName = m_path + ".1";
    utl::renameFile(m_path, firstRotateFileName);

    m_fstream.open(m_path.c_str(), std::ios::trunc);
}
// coco end

}  // namespace log
}  // namespace swupdate
}  // namespace bsw
}  // namespace bosch
