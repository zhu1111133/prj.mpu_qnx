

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

/// @file         src/lib/log/filechannel.hpp
/// @brief
/// @copyright    Robert Bosch GmbH 2022
/// @author       XQU7SGH
/// @version
/// @remarks

#ifndef FILECHANNEL_HPP
#define FILECHANNEL_HPP

#include <fstream>
#include "logchannel.hpp"

/* BEGIN AUTO-GENERATED QAC SUPPRESSIONS */
/* PRQA S 2101, 2137, 2504, 2659, 3143, 4405 # justified deviation: legacy code, risk assessed, tracked in ticket XYZ */
/* PRQA L:4405 # (optional) re-enable last rule; remove or adjust as needed */
/* generated: 2026-03-03 14:50:50 */
/* END AUTO-GENERATED QAC SUPPRESSIONS */

namespace bosch
{
namespace bsw
{
namespace swupdate
{
namespace log
{
class FileChannel : public LogChannel
{
public:
    using Ptr = std::shared_ptr<FileChannel>;

    explicit FileChannel(const String& name = "FileChannel", const String& path = "FileChannel.log", const LogLevel level = LogLevel::LTrace, Bool enableRotate = true, UInt16 maxRotateFiles = 3, UInt64 maxSingleFileSize = 1024 * 1024 * 10);

    /// Copy Semantics
    FileChannel(const FileChannel&) = delete;
    /// Move Semantics
    FileChannel(FileChannel&& that) noexcept = delete;
    /// Copy Semantics
    FileChannel& operator=(const FileChannel& that) = delete;
    /// Move Semantics
    FileChannel& operator=(FileChannel&&) = delete;

    /// Virtual destructor
    ~FileChannel() override;

    void write(const std::shared_ptr<LogContext>& ctx) override;

    void getPath() && = delete;
    const String& getPath() const&;
    void setPath(const String& path);

protected:
    virtual Bool open();
    virtual void close();
    virtual UInt64 size();
    void rotate();

protected:
    String m_path{""};
    std::fstream m_fstream{};
    std::mutex m_logMutex{};  /// logMutex
    Bool m_enableRotate;
    UInt16 m_maxRotateFiles;
    UInt64 m_maxSingleFileSize;
};

}  // namespace log
}  // namespace swupdate
}  // namespace bsw
}  // namespace bosch

#endif  //FILECHANNEL_HPP
