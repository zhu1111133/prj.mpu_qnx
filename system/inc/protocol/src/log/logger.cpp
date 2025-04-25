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

#include <cassert>
#include <memory>
#include <thread>
#include "log/logger.h"

namespace platform {
namespace inc {
void ThreadHelper::setThreadName(const std::string& name)
{
    // on linux platform, thread name max length is 16
    assert(name.length() < 16);
    std::ignore = pthread_setname_np(pthread_self(), name.c_str());
}

std::string ThreadHelper::getThreadName()
{
    /*PRQA S 3137 EOF #The is Risk-Free.*/
    char buff[32] = {0};
    const auto tid = pthread_self();
    /*PRQA S 3840 EOF #The size of the array is dynamic and cannot be determined in advance.*/
    std::ignore = pthread_getname_np(tid, buff, 31);
    std::string ret{buff}; 
    if (!ret.empty()) {
        return ret;
    }
    return std::to_string(static_cast<uint64_t>(tid));
}

uint64_t ThreadHelper::getCurrentThreadId()
{
    return static_cast<uint64_t>(pthread_self());
}

LogContext::LogContext(const char* file, const char* function, uint32_t line)
    : std::ostringstream{} /* PRQA S 4052 EOF #RB_DEVIATION_PJ-W3_qacpp_4052 */
{
    *this << "[" << std::setw(PROGRESS_ID_LENGTH) << std::left << getpid() << "-" << std::setw(THREAD_NAME_LENGTH) << ThreadHelper::getThreadName() << "]";
    std::string filename = file;
    if (filename.size() > FILENAME_LENGTH) {
        filename = filename.substr(0, FILENAME_LENGTH);
    }
    std::string funname = function;
    if (funname.size() > FUN_NAME_LENGTH) {
        funname = funname.substr(0, FUN_NAME_LENGTH);
    }
    *this << "[" << std::setw(FILENAME_LENGTH) << std::right << filename << ":" << std::left << std::setw(CODE_LINE_LENGTH) << line << "|" << std::left << std::setw(FUN_NAME_LENGTH) << funname << "] ";
}


std::shared_ptr<inc_logger> LogContextCapturer::m_logger = nullptr;
LogContextCapturer::LogContextCapturer(LogLevel level, const char* file, const char* function, uint32_t line)
    /* PRQA S 4126 EOF #RB_DEVIATION_PJ-W3_qacpp_4126 */
    : m_level(level)
    , m_context(std::make_shared<LogContext>(file, function, line))
{
}

LogContextCapturer::~LogContextCapturer()
{
    *this << std::endl;
}

// PRQA S 2023 EOF # RB_DEVIATION_PJ-W3_qacpp_2023
// PRQA S 4222 EOF # RB_DEVIATION_PJ-W3_qacpp_4222
LogContextCapturer& LogContextCapturer::operator<<(std::ostream& (*f)(std::ostream&)) noexcept
{
    try {
        std::ignore = f;
        if (m_context == nullptr)
        {
            return *this;
        }

        if (m_logger != nullptr)
        {
            m_logger->logout(m_level, m_context->str());
        }
        else
        {
            std::cout << m_context->str() << std::endl;
        }

        m_context.reset();
        return *this;
    }
    catch (...) {
        return *this;
    }
}

/**
 * @brief Construct a new Einc Log Util:: Einc Log Util object
 * 
 */
void IncLogUtil::traceMsgData(const uint8_t* msg_buf, uint32_t msg_len)
{
    INC_LOGD << "Trace msg buf";
    std::string recv_str;
    char byte_str[4] = {'\0'};
    for(ssize_t i = 0; i < msg_len; i ++)
    {
        /*PRQA S 3840 EOF #The size of the array is dynamic and cannot be determined in advance.*/
        std::ignore = sprintf(byte_str, "%02x ", msg_buf[i]);
        recv_str += byte_str;
    }
    INC_LOGD << recv_str;
}

void IncLogUtil::traceMsgData(const std::vector<uint8_t>& msg_data)
{
    INC_LOGD << "Trace msg data";
    std::string msg_str;
    char byte_str[4] = {'\0'};
    /* PRQA S 4687 EOF #RB_DEVIATION_PJ-W3_qacpp_4687 */
    for(size_t i = 0; i < msg_data.size(); i ++)
    {
        /*PRQA S 3840 EOF #The size of the array is dynamic and cannot be determined in advance.*/
        std::ignore = sprintf(byte_str, "%02x ", msg_data[i]);
        msg_str += byte_str;
    }
    INC_LOGD << msg_str;
}

}
}
