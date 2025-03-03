//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2021-2022 by DENSO CORPORATION. All rights reserved.
//
// This file is property of DENSO CORPORATION. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

#ifndef NM_LOG_MANAGER_H_INCLUDED
#define NM_LOG_MANAGER_H_INCLUDED

#include <ara/log/logger.h>
#include <iomanip>
#include <sstream>
#include <unistd.h>

namespace nm
{
class CLogManager
{
public:
    //=============================================================================================
    /// Initializes the ara::log::Logger.
    ///
    /// This function is called to initialize the ara::log::Logger.
    //---------------------------------------------------------------------------------------------
    void init();

    //=============================================================================================
    /// Gets the instance of ara::log::Logger.
    ///
    /// \return ara::log::Logger instance
    ///
    /// This function is called to get the instance of ara::log::Logger.
    //---------------------------------------------------------------------------------------------
    ara::log::Logger* getLogger();

    //=============================================================================================
    /// Get base file name of full path name.
    ///
    /// \param[in] f_fullpath full path name.
    /// \return ara::core::String base filename of full path.
    //---------------------------------------------------------------------------------------------
    static ara::core::String getBaseFilename(const ara::core::String& f_fullpath);

    //=============================================================================================
    /// Sync console log messages from buffers to stdout
    ///
    /// This call will block until all messages that were in the buffer are forwarded to the OS.
    /// If the process segfaults directly after the call returned, then all messages should still
    /// appear on the console. This function is enabled when ara::log::LogLevel is kVerbose.
    //---------------------------------------------------------------------------------------------
    void Sync() const;

private:
    ara::log::Logger* m_logger_p{nullptr}; ///< Member variable for the ara::log::Logger instance
};

extern CLogManager s_logManager;

//=================================================================================================
/// CLogPrefix struct for containing log prefix members.
///
/// This struct contains members for detailed description of each logs,
/// contains the tag, function name, file name and line number.
//-------------------------------------------------------------------------------------------------
struct CLogPrefix
{
    const char* m_functionName; ///< Variable corresponding to the function name where the log is printed.
    const char* m_filename;     ///< Variable corresponding to the file name where the log is printed.
    int32_t m_lineNumber;       ///< Variable corresponding to the line number where the log is printed.
};

//=============================================================================================
/// Writes CLogPrefix parameter into message.
///
/// \param[out] f_buffer current internal message buffer
/// \param[out] f_value value to be appended to the internal message buffer
/// \return ara::log::LogStream& Updated internal message buffer
///
/// This function is used to include values of the members of CLogPrefix in each log messages.
//---------------------------------------------------------------------------------------------
inline ara::log::LogStream& operator<<(ara::log::LogStream& f_buffer, const CLogPrefix& f_value)
{
    std::ostringstream stream;
    stream << "[ pid:" << std::setfill(' ') << std::setw(3) << std::dec << getpid() << " ] "
           << " " << f_value.m_functionName << "()"
           << ":" << nm::CLogManager::getBaseFilename(f_value.m_filename) << ":" << f_value.m_lineNumber << "  :";

    return (f_buffer << stream.str().c_str());
}

} // namespace nm

#endif
