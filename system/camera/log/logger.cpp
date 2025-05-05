#include <time.h>
#if defined(__QNX__)
#include <sys/time.h>
#endif
#include <fstream>
#include <iostream>
#include <algorithm>
#include <map>
#include <vector>
#include <memory>
#include <iomanip>
#include "logger.hpp"
#include <chrono>
#include <ctime>
#include <sstream>

#if defined __linux__
#ifndef _GNU_SOURCE
#define _GNU_SOURCE
#endif
#include <unistd.h>
#include <linux/unistd.h>
#include <sys/syscall.h>   /* For SYS_xxx definitions */
#ifndef gettid
#define gettid() syscall(__NR_gettid)
#endif
#else
#define gettid() (0)
#endif

#ifdef __ANDROID__
#ifndef CONFIG_LOGCAT_ENABLE
#define CONFIG_LOGCAT_ENABLE
#endif
#endif
#ifdef CONFIG_LOGCAT_ENABLE
#include <log/Log.h>
#endif

#ifdef __QNX__
#ifndef CONFIG_SLOG_ENABLE
#define CONFIG_SLOG_ENABLE
#endif
#endif
#ifdef CONFIG_SLOG_ENABLE
#include <sys/slog2.h>
#endif

// NOTES: The "\e" escape sequence will cause a complier warning if printf is builtin, use \x1b instead of it.
// "\x1b[0m" or "\e[0m"
#define NONE      "\x1b[0m"
#define BLACK     "\x1b[0;30m"
#define L_BLACK   "\x1b[1;30m"
#define RED       "\x1b[0;31m"
#define L_RED     "\x1b[1;31m"
#define GREEN     "\x1b[0;32m"
#define L_GREEN   "\x1b[1;32m"
#define BROWN     "\x1b[0;33m"
#define YELLOW    "\x1b[1;33m"
#define BLUE      "\x1b[0;34m"
#define L_BLUE    "\x1b[1;34m"
#define PURPLE    "\x1b[0;35m"
#define L_PURPLE  "\x1b[1;35m"
#define CYAN      "\x1b[0;36m"
#define L_CYAN    "\x1b[1;36m"
#define GRAY      "\x1b[0;37m"
#define WHITE     "\x1b[1;37m"

#define BOLD      "\x1b[1m"
#define UNDERLINE "\x1b[4m"
#define BLINK     "\x1b[5m"
#define REVERSE   "\x1b[7m"
#define HIDE      "\x1b[8m"
#define CLEAR     "\x1b[2J"
#define CLRLINE   "\r\x1b[K" //or "\x1b[1K\r"

#define ANSI_RED(fmt) (RED##fmt##NONE)
#define ANSI_GREEN(fmt) (GREEN##fmt##NONE)
#define ANSI_BROWN(fmt) (BROWN##fmt##NONE)
#define ANSI_BLUE(fmt) (BLUE##fmt##NONE)
#define ANSI_YELLOW(fmt) (YELLOW##fmt##NONE)
#define ANSI_WHITE(fmt) (WHITE##fmt##NONE)

#ifdef WIN32
#define ANSI_NONE ""
#define _ANSI_RED ""
#define _ANSI_GREEN ""
#define _ANSI_L_GREEN ""
#define _ANSI_BROWN ""
#define _ANSI_GRAY ""
#define _ANSI_WHITE ""
#define _ANSI_L_RED ""
#define _ANSI_YELLOW ""
#else
#define ANSI_NONE NONE
#define _ANSI_RED RED
#define _ANSI_GREEN GREEN
#define _ANSI_L_GREEN L_GREEN
#define _ANSI_BROWN BROWN
#define _ANSI_GRAY GRAY
#define _ANSI_WHITE WHITE
#define _ANSI_L_RED L_RED
#define _ANSI_YELLOW YELLOW
#endif

// https://en.wikipedia.org/wiki/ANSI_escape_code
// https://github.com/shiena/ansicolor/blob/
struct AnsiColor {
};

static struct {
    LoggerLevel type;
    const std::string str;
    const char *ansiColor;
} LoggerLevelMapping[] = {
    {LOGGER_LEVEL_VERBOSE, "V", ANSI_NONE},
    {LOGGER_LEVEL_DEBUG, "D", _ANSI_GRAY},
    {LOGGER_LEVEL_INFO, "I", _ANSI_WHITE},
    {LOGGER_LEVEL_WARN, "W", _ANSI_BROWN},
    {LOGGER_LEVEL_ERROR, "E", _ANSI_RED},
    {LOGGER_LEVEL_CRITICAL, "C", _ANSI_L_RED},
};

class LoggerLevelTranslator {
public:
    std::string operator()(LoggerLevel type) {
        for (auto &item : LoggerLevelMapping) {
            if (item.type == type) {
                return item.str;
            }
        }
        return "*";
    }
    LoggerLevel operator()(std::string str) {
        for (auto &item : LoggerLevelMapping) {
            if (item.str == str) {
                return item.type;
            }
        }
        return LOGGER_LEVEL_DEFAULT;
    }
    static const char* getAnsiColor(LoggerLevel type) {
        for (auto &item : LoggerLevelMapping) {
            if (item.type == type) {
                return item.ansiColor;
            }
        }
        return "";
    }
};

class LoggerOptions {
public:
    template<typename T, T DEFAULT, int INDEX>
    struct Type {
        T v = DEFAULT;
        inline T operator()() {return v;}
        int index = INDEX;
    };
    using TIDType = Type<bool, false, __LINE__>;
    using ADDRType = Type<bool, true, __LINE__>;

    LoggerOptions() {
        char* str = getenv("LOG_TID");
        if (str) {
            enableTid.v = atoi(str);
        }

        str = getenv("LOG_ADDR");
        if (str) {
            enableAddr.v = atoi(str);
        }

        str = getenv("LOG_LEVEL");
        if (str) {
            for (auto &item : LoggerLevelMapping) {
                if (item.str == str) {
                    limitLevel = item.type;
                    break;
                }
            }
        }
    }

    inline void operator()(LoggerLevel type) {
        limitLevel = type;
    }

    inline operator LoggerLevel() {
        return limitLevel;
    }

    inline operator TIDType() {
        return enableTid;
    }

    inline operator ADDRType() {
        return enableAddr;
    }

protected:
    TIDType enableTid;
    ADDRType enableAddr;
    LoggerLevel limitLevel = LOGGER_LEVEL_DEFAULT;
};

static LoggerOptions loggerOptions;

class LoggerConsoleSink : public Logger::LoggerSink {
public:
    void output(LoggerStream& ls, const std::ostringstream &sstimestamp) override {
        std::ostringstream ss;
        ls.mkOuput(ls.ss.str(), sstimestamp, ss);

        switch (ls.loggerLevel) {
        default:
        case LOGGER_LEVEL_VERBOSE:
        case LOGGER_LEVEL_DEBUG:
        case LOGGER_LEVEL_INFO:
            std::cout << ss.str() << std::endl; break;
        case LOGGER_LEVEL_WARN:
        case LOGGER_LEVEL_ERROR:
        case LOGGER_LEVEL_CRITICAL:
            std::cerr << ss.str() << std::endl; break;
        };
    }
};

class LoggerFileSink : public Logger::LoggerSink {
public:
    LoggerFileSink() {
        char* str = getenv("LOG_TOFILE");
        if (str != NULL) {
            if (std::string("1") == str) {
                useFileBackEnd = true;
            }
        }
        str = getenv("LOG_FILE_PATH");
        if (str != NULL) {
            logPath = str;
        }
        str = getenv("LOG_FILE_MAXSIZE");
        if (str) {
            int size = atoi(str);
            if (size != 0) {
                fileMaxSize = size;
            }
        }
    }

    void output(LoggerStream& ls, const std::ostringstream &sstimestamp) override {
        if (!useFileBackEnd) {
            return;
        }

        std::ostringstream ss;
        ls.mkOuput(ls.ss.str(), sstimestamp, ss);

        if (!ofs.is_open()) {
            ofs.open(logPath.c_str(), std::ios::app);
        }

        // relocation
        if (ofs.tellp() > fileMaxSize) {
            ofs.seekp(0);
        }

        ofs << ss.str() << std::endl;
    }

protected:
    std::ofstream ofs;
    int fileMaxSize = 40 * 1024 *1024; // default: 40M
    bool useFileBackEnd = false;
    std::string logPath = "log.txt";
};

class LoggerLogcatSink : public Logger::LoggerSink {
public:
    LoggerLogcatSink() {
        useLogcat = true;
    }

    void output(LoggerStream& ls, const std::ostringstream &sstimestamp) override {
        if (!useLogcat) {
            return;
        }
        UNUSED(ls);
        UNUSED(sstimestamp);
#ifdef CONFIG_LOGCAT_ENABLE
#ifndef LOG_TAG
#define LOG_TAG (LOGGER_TAG)
#endif
        std::ostringstream ss;
        ss << sstimestamp.str();
        ls.mkBannaer(ls.context, ss);
        ss << ls.ss.str();

        auto c_str = ss.str().c_str();
        switch (ls.loggerLevel) {
        default:
        case LOGGER_LEVEL_VERBOSE: LOG_D("%s", c_str); break;
        case LOGGER_LEVEL_DEBUG: LOG_D("%s", c_str); break;
        case LOGGER_LEVEL_INFO: LOG_I("%s", c_str); break;
        case LOGGER_LEVEL_WARN: LOG_W("%s", c_str); break;
        case LOGGER_LEVEL_ERROR: LOG_E("%s", c_str); break;
        case LOGGER_LEVEL_CRITICAL: LOG_E("%s", c_str); break;
        }
#endif
    }

protected:
    bool useLogcat = false;
};

extern "C" char *__progname;

#ifdef CONFIG_SLOG_ENABLE
class LoggerSLogSink : public Logger::LoggerSink {
public:
    LoggerSLogSink() {
        useSlog = true;

        m_buffer_set.buffer_set_name = __progname;
        m_buffer_set.num_buffers = 1;
        m_buffer_set.verbosity_level = toSlogLevel(LoggerLevel(loggerOptions));

        m_buffer_set.buffer_config[0].buffer_name = __progname;
        m_buffer_set.buffer_config[0].num_pages = 3; // 3pages = 3*4k

        slog2_register(&m_buffer_set, m_buffer, 0);
    }
    virtual ~LoggerSLogSink() {
        ;
    }

    void output(LoggerStream& ls, const std::ostringstream &sstimestamp) override {
        if (!useSlog) {
            return;
        }
        UNUSED(ls);
        UNUSED(sstimestamp);
        std::ostringstream ss;
        ls.mkBannaer(ss);
        ss << ls.ss.str();

        auto loggerLevel = ls.loggerLevel;
        auto slog_level = toSlogLevel(loggerLevel);

	slog2c(m_buffer[0], loggerLevel, slog_level, ss.str().c_str());
    }

    const struct {
        LoggerLevel level;
        int slog_level;
    }levelMapping[6] = {
        {LOGGER_LEVEL_VERBOSE, SLOG2_DEBUG2},
        {LOGGER_LEVEL_DEBUG, SLOG2_DEBUG1},
        {LOGGER_LEVEL_INFO, SLOG2_INFO},
        {LOGGER_LEVEL_WARN, SLOG2_WARNING},
        {LOGGER_LEVEL_ERROR, SLOG2_ERROR},
        {LOGGER_LEVEL_CRITICAL, SLOG2_CRITICAL},
    };

    int toSlogLevel(LoggerLevel level) {
        for (auto &item : levelMapping) {
            if (item.level == level) {
                return item.slog_level;
            }
        }
        return SLOG2_INFO;
    }

    LoggerLevel toLoggerLevel(int slog_level) {
        for (auto &item : levelMapping) {
            if (item.slog_level == slog_level) {
                return item.level;
            }
        }
        return LOGGER_LEVEL_INFO;
    }

protected:
    slog2_buffer_set_config_t m_buffer_set;
    slog2_buffer_t m_buffer[SLOG2_MAX_BUFFERS];
    bool useSlog = false;
};
#endif

static std::string globalTag;

static
std::vector<std::shared_ptr<Logger::LoggerSink>> loggerSinks = {
    std::make_shared<LoggerConsoleSink>(),
    std::make_shared<LoggerFileSink>(),
#ifdef CONFIG_LOGCAT_ENABLE
    std::make_shared<LoggerLogcatSink>(),
#endif
#ifdef CONFIG_SLOG_ENABLE
    std::make_shared<LoggerSLogSink>(),
#endif
};

// class LoggerStream
LoggerStream::LoggerStream()
{
    ;
}

LoggerStream::LoggerStream(LoggerStream& ls)
{
    tag = ls.tag;
    ss << ls.ss.str();
    loggerLevel = ls.loggerLevel;
    context = ls.context;
    mSpace = ls.mSpace;
    isValid = ls.isValid;
    ls.isValid = false;
}

LoggerStream::~LoggerStream()
{
    if (!isValid) {
        return;
    }

    std::ostringstream sstimestamp;
    mkTimeSpec(sstimestamp);

    for (auto loggerSink : loggerSinks) {
        loggerSink->output(*this, sstimestamp);
    }
}

LoggerStream&
LoggerStream::setTag(std::string tag)
{
    this->tag = tag;
    return *this;
}

void
LoggerStream::mkTag(std::ostringstream& ss)
{
    if (!tag.empty()) {
        ss << tag;
    } else if (!globalTag.empty()) {
        ss << globalTag;
    }
}

#if defined __QNX__ || defined __LINUX__
void
LoggerStream::mkTimeSpec(std::ostringstream& ss)
{
    static const char *timeSpecFmt = "%Y-%m-%d %H:%M:%S.";
    struct timeval tv;

    struct tm *ptm;
    char buf[40];
    time_t lt;

    time(&lt);
    ptm = localtime(&lt);
    strftime(buf, sizeof(buf), timeSpecFmt, ptm);
    gettimeofday(&tv, 0);
    ss << buf << std::setw(3) << std::setfill('0') << (int)(tv.tv_usec/1000);
}
#else
void
LoggerStream::mkTimeSpec(std::ostringstream& ss)
{
    using namespace std::chrono;
    using clock = system_clock;

    const auto current_time_point {clock::now()};
    const auto current_time {clock::to_time_t (current_time_point)};
    const auto current_localtime {*std::localtime (&current_time)};
    const auto current_time_since_epoch {current_time_point.time_since_epoch()};
    const auto current_milliseconds {duration_cast<milliseconds> (current_time_since_epoch).count() % 1000};

    ss << std::put_time (&current_localtime, "%T") << "." << std::setw (3) << std::setfill ('0') << current_milliseconds;
}
#endif

void
LoggerStream::mkType(std::ostringstream& ss)
{
    LoggerLevel level = loggerLevel;
    ss << "[" << LoggerLevelTranslator()(level) << "]" << LoggerLevelTranslator::getAnsiColor(level);
}

static const char* skipFilePathDir(const char* s)
{
    class map_finder
    {
    public:
        map_finder(const char* _s):str(_s){}
        bool operator ()(const std::map<const char*, int>::value_type &pair){
            return pair.first == str;
        }
    private:
        const char* str;
    };

    std::map<const char*, int> mapFiles; //Could define the path prefix
    const std::map<const char*, int>::iterator iter
        = std::find_if(mapFiles.begin(), mapFiles.end(), map_finder(s));
    if (iter == mapFiles.end()) {
        mapFiles[s] = 1+std::string(s).rfind('/'); // linux
        // mapFiles[s] = 1+std::string(s).rfind('\\'); // windows
        return s+mapFiles[s];
    }
    return &s[iter->second];
}

void
LoggerStream::mkBannaer(std::ostringstream& ss)
{
    if (!LoggerOptions::ADDRType(loggerOptions)()) {
        return;
    }

    // " funtion,file+Lno: "
    ss << " " << context.function << ","
       << skipFilePathDir(context.file)
       << ",L" << context.line << ": ";
}

void
LoggerStream::mkOuput(
    const std::string &logBuffer, const std::ostringstream &sstimestamp, std::ostringstream& ss)
{
    ss << _ANSI_GREEN << sstimestamp.str() << ANSI_NONE;
    ss << _ANSI_L_GREEN << ' ';
    mkTag(ss);
    if (LoggerOptions::TIDType(loggerOptions)()) {
        ss << '.' << gettid();
    }
    ss << ANSI_NONE;
    mkType(ss);
    mkBannaer(ss);
    ss << logBuffer;
    ss << ANSI_NONE;
}

// class Logger
Logger::~Logger()
{
    ;
}

LoggerStream& Logger::Verbose()
{
    return getLoggerStream(LOGGER_LEVEL_VERBOSE);
}

LoggerStream& Logger::Debug()
{
    return getLoggerStream(LOGGER_LEVEL_DEBUG);
}

LoggerStream& Logger::Info()
{
    return getLoggerStream(LOGGER_LEVEL_INFO);
}

LoggerStream& Logger::Warning()
{
    return getLoggerStream(LOGGER_LEVEL_WARN);
}

LoggerStream& Logger::Error()
{
    return getLoggerStream(LOGGER_LEVEL_ERROR);
}

LoggerStream& Logger::Critical()
{
    return getLoggerStream(LOGGER_LEVEL_CRITICAL);
}

LoggerStream& Logger::getLoggerStream(enum LoggerLevel loggerLevel)
{
    loggerStream.isValid = LoggerLevel(loggerOptions) <= loggerLevel;
    loggerStream.context = context;
    loggerStream.loggerLevel = loggerLevel;
    return loggerStream;
}

void Logger::setLogLevel(std::string level)
{
    loggerOptions(LoggerLevelTranslator()(std::string(level)));
}

void Logger::setLogGlobalTag(std::string tag)
{
    globalTag = tag;
}

// class ScopeLoggerImpl
ScopeLoggerImpl::ScopeLoggerImpl(
    std::string text, const char* file, const char* func, int line, LoggerLevel loggerLevel)
    : Logger(file, func, line)
    , text(text)
    , loggerLevel(loggerLevel)
{
    getLoggerStream(loggerLevel) << text << "start";
}

ScopeLoggerImpl::~ScopeLoggerImpl()
{
    getLoggerStream(loggerLevel) << text << "done";
}
