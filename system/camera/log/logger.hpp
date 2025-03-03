#pragma once

#include <string>
#include <sstream>
#include <fstream>

#ifndef TAG
#define TAG ""
#endif
#define LOGGER_TAG TAG

enum LoggerLevel
{
    LOGGER_LEVEL_VERBOSE,
    LOGGER_LEVEL_DEBUG,
    LOGGER_LEVEL_INFO,
    LOGGER_LEVEL_WARN,
    LOGGER_LEVEL_ERROR,
    LOGGER_LEVEL_CRITICAL,
    LOGGER_LEVEL_DEFAULT = LOGGER_LEVEL_INFO,
};

class LoggerContext
{
public:
    LoggerContext(const char *file="", const char *function="", int line = -1)
        : line(line), file(file), function(function) {}

    LoggerContext& operator=(const LoggerContext &cxt) {
        file = cxt.file;
        line = cxt.line;
        function = cxt.function;
        return *this;
    }

protected:
    int line;
    const char *file;
    const char *function;

    friend class LoggerStream;
};

class LoggerStream
{
public:
    LoggerStream();
    LoggerStream(LoggerStream& ls);
    virtual ~LoggerStream();

    LoggerStream& setTag(std::string tag);

    // customize template specialization
    template <typename T>
    inline LoggerStream& operator<<(T t) {
        if (!isValid) { return *this; }
        ss << (t); return maybeSpace();
    }
    inline LoggerStream& space(bool b) { mSpace = b; return *this; }
    inline LoggerStream& maybeSpace() { if (mSpace) ss << ' '; return *this; }

    void mkOuput(const std::string &logBuffer,
                 const std::ostringstream &sstimestamp, std::ostringstream&);

    void mkTag(std::ostringstream& ss);
    void mkTimeSpec(std::ostringstream& ss);
    void mkBannaer(std::ostringstream& ss);
    void mkType(std::ostringstream& ss);

public:
    std::string tag;
    std::ostringstream ss;
    LoggerLevel loggerLevel;
    LoggerContext context;
    bool mSpace = true;
    bool isValid = true;
};

// bool type template specialization
inline LoggerStream& operator<<(LoggerStream &ls, bool b) {
    ls.ss<<(b ? "true" : "false");
    return ls.maybeSpace();
}

class Logger
{
public:
    class LoggerSink {
    public:
        virtual ~LoggerSink() = default;
        virtual void output(LoggerStream &, const std::ostringstream &) = 0;
    };

    Logger() : context(){}
    Logger(const char *fileName, const char *functionName, int lineNumber)
        : context(fileName, functionName, lineNumber) {}
    Logger(const char *functionName, int lineNumber)
        : context("", functionName, lineNumber) {}
    virtual ~Logger();

    LoggerStream& Verbose();
    LoggerStream& Debug();
    LoggerStream& Info();
    LoggerStream& Warning();
    LoggerStream& Error();
    LoggerStream& Critical();

    static void setLogLevel(std::string level);
    static void setLogGlobalTag(std::string tag);

protected:
    LoggerStream& getLoggerStream(enum LoggerLevel type);

protected:
    LoggerStream loggerStream;
    LoggerContext context;
};

// c++ style: ostream, LogD << text;
// TODO: rise as build error
// undefined: auto &logger = Log*; logger refer to a variable which is dead
#define LogV Logger(__FILE__, __FUNCTION__, __LINE__).Verbose().setTag(LOGGER_TAG)
#define LogD Logger(__FILE__, __FUNCTION__, __LINE__).Debug().setTag(LOGGER_TAG)
#define LogI Logger(__FILE__, __FUNCTION__, __LINE__).Info().setTag(LOGGER_TAG)
#define LogW Logger(__FILE__, __FUNCTION__, __LINE__).Warning().setTag(LOGGER_TAG)
#define LogE Logger(__FILE__, __FUNCTION__, __LINE__).Error().setTag(LOGGER_TAG)
#define LogC Logger(__FILE__, __FUNCTION__, __LINE__).Critical().setTag(LOGGER_TAG)
// c style: printf, logd("%d", text);
#define __LogFormater(...) char buffer[512]; snprintf(buffer, sizeof(buffer), __VA_ARGS__);
#define logv(...) {__LogFormater(__VA_ARGS__); LogV<<buffer;}
#define logd(...) {__LogFormater(__VA_ARGS__); LogD<<buffer;}
#define logi(...) {__LogFormater(__VA_ARGS__); LogI<<buffer;}
#define logw(...) {__LogFormater(__VA_ARGS__); LogW<<buffer;}
#define loge(...) {__LogFormater(__VA_ARGS__); LogE<<buffer;}
#define logc(...) {__LogFormater(__VA_ARGS__); LogC<<buffer;}

// ScopeLogger
class ScopeLoggerImpl : public Logger {
public:
    ScopeLoggerImpl(std::string text, const char*, const char*, int, LoggerLevel t = LOGGER_LEVEL_DEFAULT);
    virtual ~ScopeLoggerImpl();

protected:
    std::string text;
    LoggerLevel loggerLevel;
};

#define DECLARE_UNIQUE_VAR__(x, y) x##y
#define DECLARE_UNIQUE_VAR_(x, y) DECLARE_UNIQUE_VAR__(x, y)
#define DECLARE_UNIQUE_VAR(unique_prefix) DECLARE_UNIQUE_VAR_(unique_prefix, __LINE__)

#define ScopeLogger(text, type) \
    ScopeLoggerImpl DECLARE_UNIQUE_VAR(scope_) (text, __FILE__, __FUNCTION__, __LINE__, type)
#define ScopeLoggerV(text) ScopeLoggerImpl ScopeLogger(text, LOGGER_LEVEL_VERBOSE)
#define ScopeLoggerD(text) ScopeLoggerImpl ScopeLogger(text, LOGGER_LEVEL_DEBUG)
#define ScopeLoggerI(text) ScopeLoggerImpl ScopeLogger(text, LOGGER_LEVEL_INFO)
#define ScopeLoggerW(text) ScopeLoggerImpl ScopeLogger(text, LOGGER_LEVEL_WARN)
#define ScopeLoggerE(text) ScopeLoggerImpl ScopeLogger(text, LOGGER_LEVEL_ERROR)
#define ScopeLoggerC(text) ScopeLoggerImpl ScopeLogger(text, LOGGER_LEVEL_CRITICAL)

//#define UNUSED(declaration) __attribute__((unused)) declaration
#define UNUSED(v) for (;;) { (void)(1 ? (void)0 : ( (void)(v) ) ); break; }