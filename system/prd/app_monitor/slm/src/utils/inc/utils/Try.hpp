#ifndef UTILS_TRY_HPP_INCLUDED
#define UTILS_TRY_HPP_INCLUDED

#include "log/Log.hpp"

#define TRY(result)                                  \
    do                                               \
    {                                                \
        const bool actual_result = (result); \
        if (actual_result != true)       \
        {                                            \
            return actual_result;                     \
        }                                            \
    } while (false)

#define TRY_MSG(result, msg, ...)                    \
    do                                               \
    {                                                \
        const bool actual_result = (result); \
        if (actual_result != true)       \
        {                                            \
            PRD_Log(prd::Severity::ERROR, msg, ##__VA_ARGS__);     \
            return actual_result;                     \
        }                                            \
    } while (false)

#define TRY_APP_MSG(result, app_id, msg, ...)                      \
    do                                                                  \
    {                                                                   \
        const bool actual_result = (result);                             \
        if (actual_result != true)                                       \
        {                                                               \
            PRD_AppLog(prd::Severity::ERROR, app_id, msg, ##__VA_ARGS__);    \
            return actual_result;                                        \
        }                                                               \
    } while (false)


// Helper: print error log and continue
#define TRY_MSG_AND_CONTINUE(result, msg, ...)                        \
do                                                                      \
    {                                                                   \
        const bool actual_result = (result);                             \
        if (actual_result != true)                                       \
        {                                                               \
            PRD_Log(prd::Severity::ERROR, msg, ##__VA_ARGS__);    \
        }                                                               \
    } while (false)

#endif
