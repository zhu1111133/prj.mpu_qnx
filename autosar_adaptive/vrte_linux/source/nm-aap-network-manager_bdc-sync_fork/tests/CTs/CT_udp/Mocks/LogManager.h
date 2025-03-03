#ifndef NM_LOG_MANAGER_H
#define NM_LOG_MANAGER_H

#ifdef __USE_FORTIFY_LEVEL
#undef __USE_FORTIFY_LEVEL
#endif
// for call Mock recvfrom function.(if __USE_FORTIFY_LEVEL > 0, called real inline function)
#define __USE_FORTIFY_LEVEL  0

#include <iostream>
#include <sstream>

namespace nm
{
#define LOG_FATAL(fmt)
#define LOG_ERROR(fmt)
#define LOG_WARN(fmt)
#define LOG_INFO(fmt)
#define LOG_DEBUG(fmt)
#define LOG_TRACE(fmt)

struct CLogPrefix
{
    const char* m_functionName; ///< Variable corresponding to the function name where the log is printed.
    const char* m_filename;     ///< Variable corresponding to the file name where the log is printed.
    int32_t m_lineNumber;       ///< Variable corresponding to the line number where the log is printed.
};

class DummyStream : public std::ostringstream
{
public:
    DummyStream& operator<<(const CLogPrefix&)
    {
        std::cout << std::endl;
        return *this;
    }
    template <typename T>
    DummyStream& operator<<(const T str)
    {
        std::cout << str;
        return *this;
    }
};

class DummyLogger
{
public:
    DummyLogger() {}
    DummyStream& LogDebug() { return getDummyLogger(); }
    DummyStream& LogError() { return getDummyLogger(); }
    DummyStream& LogFatal() { return getDummyLogger(); }
    DummyStream& LogInfo()  { return getDummyLogger(); }
    DummyStream& LogTrace() { return getDummyLogger(); }
    DummyStream& LogWarn()  { return getDummyLogger(); }
private:
    DummyStream& getDummyLogger()
    {
        static DummyStream  _dummyStream;
        _dummyStream.str("");   // Clear stream text.
        return _dummyStream;
    }
};

class CLogManager
{
public:
    static DummyLogger* getLogger()
    {
        static DummyLogger dummyLogger;
        return &dummyLogger;
    }
};

extern CLogManager s_logManager;

} // namespace nm
#endif
