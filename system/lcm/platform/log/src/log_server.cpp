#include <getopt.h>
#include <map>
#include <string>
#include <memory>

#include "log_server.hpp"
#include "logging_file.hpp"
#include "ara/log/logger.h"

namespace stm
{

struct loggerContainer
{
    ara::core::String                 ctxId;
    ara::core::String                 ctxDescription;
    std::shared_ptr<ara::log::Logger> logger;
};

static std::map<Context, loggerContainer> g_loggerContexts = {
    {Context::ALL, {"STM", "State Management", nullptr}}
    };

static std::map<std::string, CLogger::LogLevel> g_logMap = {
    {"verbose", CLogger::LogLevel::Verbose}, {"debug", CLogger::LogLevel::Debug},
    {"info", CLogger::LogLevel::Info},       {"warn", CLogger::LogLevel::Warn},
    {"error", CLogger::LogLevel::Error},     {"fatal", CLogger::LogLevel::Fatal},
    {"off", CLogger::LogLevel::Off}};

static ara::log::Logger& get_logger(Context f_context)
{
    std::ignore = f_context;
    g_loggerContexts[Context::ALL].logger = std::make_shared<ara::log::Logger>(ara::log::CreateLogger(
                g_loggerContexts[Context::ALL].ctxId, g_loggerContexts[Context::ALL].ctxDescription));
    return *(g_loggerContexts[Context::ALL].logger);
}

static void log_callback(Context f_context, CLogger::LogLevel f_level, const std::string& f_message)
{
    LogToFile::getInstance().writeLog(f_context, f_level, f_message);
}

static void log_callback_aralog(Context f_context, CLogger::LogLevel f_level, const std::string& f_message)
{
    ara::log::Logger& logger = get_logger(f_context);

    const std::string default_context{"???"};
    std::string context_str = Context_Enum_To_String(f_context, default_context);

    switch (f_level)
    {
    case CLogger::LogLevel::Fatal:
    {
        logger.LogFatal() << context_str << f_message;
    }
    break;
    case CLogger::LogLevel::Error:
    {
        logger.LogError() << context_str << f_message;
    }
    break;
    case CLogger::LogLevel::Warn:
    {
        logger.LogWarn() << context_str << f_message;
    }
    break;
    case CLogger::LogLevel::Info:
    {
        logger.LogInfo() << context_str << f_message;
    }
    break;
    case CLogger::LogLevel::Debug:
    {
        logger.LogDebug() << context_str << f_message;
    }
    break;
    case CLogger::LogLevel::Verbose:
    default:  // Just in case we missed a log level.
    {
        logger.LogVerbose() << context_str << f_message;
    }
    break;
    }

#ifdef ENABLE_FILE_LOG
    log_callback(f_context, f_level, f_message);
#endif
}


static void print_help(const char* f_binaryName)
{
    std::cout << f_binaryName << " : State Management" << std::endl;
    std::cout << "Options:" << std::endl;
    std::cout << "  --disable-logs   Disable all log traces." << std::endl;
    std::cout << "  --stdout         Redirect log traces to stdout instead of ara:log." << std::endl;
    std::cout << "  --help           Show this help." << std::endl;
    std::cout << "  --log-level      <verbose|debug|info|warn|error|fatal|off>" << std::endl;
    std::cout << "                   Specify minimum log level." << std::endl;
}

/// @brief Get log level by string.
/// @param f_str        log level as string
/// @param f_level      [out] parsed log level or undefined
/// @return             true if log level could be parsed.
///                     false if log level could not be parsed
///                     (f_level is undefined in that case).
static bool get_log_level(const char* f_str, CLogger::LogLevel& f_level)
{
    const std::string logLevelStr(f_str);

    auto success(true);
    const auto it = g_logMap.find(logLevelStr);
    if (it != g_logMap.end())
    {
        f_level = it->second;
    }
    else
    {
        success = false;
    }

    return success;
}

int32_t init_log(int32_t f_argc, char** f_argv)
{
    int32_t           returnCode {EXIT_SUCCESS};
    bool              logToStdout{false};
    CLogger::LogLevel minLogLevel{CLogger::LogLevel::Verbose};

    const char* const envLogStdout = ::getenv("STM_LOG_TO_STDOUT"); /*PRQA S 5024*/
    if (envLogStdout != nullptr)
    {
        logToStdout = true;
    }

    const char* const envMinLogLevel = ::getenv("STM_MIN_LOG_LEVEL"); /*PRQA S 5024*/
    if (envMinLogLevel != nullptr)
    {
        CLogger::LogLevel logLevel{CLogger::LogLevel::Verbose};

        if (get_log_level(envMinLogLevel, logLevel))
        {
            minLogLevel = logLevel;
        }
        // Simply ignore the value if it was not parse-able.
    }

    const char* const envDisableLog = ::getenv("STM_DISABLE_LOG"); /*PRQA S 5024*/
    if (envDisableLog != nullptr)
    {
        minLogLevel = CLogger::LogLevel::Off;
    }

    while (true)
    {
        int32_t                  logDisabledFlag = 0;
        int32_t                  logToStdoutFlag = 0;
        int32_t                  showHelpFlag    = 0;
        const  struct option options[] = {{"disable-logs", no_argument, &logDisabledFlag, 1},
                                          {"stdout", no_argument, &logToStdoutFlag, 1},
                                          {"help", no_argument, &showHelpFlag, 1},
                                          {"log-level", required_argument, nullptr, static_cast<int32_t>('l')},
                                          {nullptr, 0, nullptr, 0}};

        int32_t  optionIndex = 0;
        const int32_t  c = ::getopt_long(f_argc, f_argv, "l:", &options[0], &optionIndex);
        bool printHelp   = false;

        if (0 == optionIndex)
        {
            optionIndex = 0;// non used code to avoid qacpp-5.3.0:4126
        }

        if (-1 == c)
        {
            break;  // All options parsed.
        }

        switch (c)
        {
        case (static_cast<int32_t>('l')):
        {
            if ((nullptr == optarg) || (false == get_log_level(optarg, minLogLevel))) {     /*PRQA S 3230*/
                printHelp = true;
            } else {
                printHelp = false;
            }
        }
        break;
        case (static_cast<int32_t>('?')):
        {
            printHelp = true;
        }
        break;
        default:
        {
        }
        break;
        }

        if ((1 == showHelpFlag) || printHelp)
        {
            print_help(f_argv[0]);
            returnCode = EXIT_FAILURE;
            break;
        }

        if (1 == logDisabledFlag)
        {
            minLogLevel = CLogger::LogLevel::Off;
        }

        if (1 == logToStdoutFlag)
        {
            logToStdout = true;
        }
    }

    if ((returnCode == EXIT_SUCCESS) && (CLogger::LogLevel::Off != minLogLevel))
    {
        if (logToStdout)
        {
            const CLogger::callback_t callback = std::bind(log_callback_stdout, std::ref(std::cout), std::placeholders::_1,
                                                     std::placeholders::_2, std::placeholders::_3);
            CLogger::Init(callback, minLogLevel);
        }
        else
        {
            //file log
        #ifdef ENABLE_FILE_LOG
            LogToFile::getInstance().setOutputFile();
        #endif
            CLogger::Init(CLogger::callback_t(&log_callback_aralog), minLogLevel); // PRQA S 3058
        }
    }

    return returnCode;
}

}//namespace stm

