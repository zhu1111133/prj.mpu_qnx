#ifndef LIBS_SRC_CRYPTO_API_INCLUDE_UTIL_CRYPTOLOG_HPP_
#define LIBS_SRC_CRYPTO_API_INCLUDE_UTIL_CRYPTOLOG_HPP_

#include <cstdio>
#include <cstring>
#include <thread>

#include "BytesUtil.hpp"
#include "ara/core/string_view.h"
#include "ara/log/logger.h"

#ifndef __UT__

namespace api
{
namespace utils
{
/// Return the filename and its first parent directory(if present) of the given filepath
///
/// Examples:
/// Filename("/foo/bar/baz") = "bar/baz"
/// Filename("foo") = "foo"
inline const char* Filename(ara::core::StringView filepath)
{
    const size_t n{ara::core::StringView::npos};
    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    auto first = filepath.find_last_of('/');
    if (first == n)
    {
        return filepath.data();
    }
    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    auto second = filepath.find_last_of('/', first - 1U);
    if (second == n)
    {
        // clang-format off
        // coverity[autosar_cpp14_m5_0_15_violation:FALSE] Pointer arithmetic needed - PWI #62176
        return filepath.data() + first + 1;
    }
    // coverity[autosar_cpp14_m5_0_15_violation:FALSE] Pointer arithmetic needed - PWI #62176
    return filepath.data() + second + 1;
    // clang-format on
}

} // namespace utils
} // namespace api

#endif

#ifdef __UT__
    #define __FILENAME__ __FILE__
#else
    #define __FILENAME__ api::utils::Filename(ara::core::StringView{__FILE__})
#endif

#ifdef __UT__

// Use std::cout for UT code

namespace ara
{
namespace crypto
{
class CoutStream final
{
public:
    ~CoutStream()
    {
        std::cout << '\n';
        fflush(stdin);
    }

    template<typename T>
    CoutStream& operator<<(const T& v)
    {
        std::cout << v << " ";
        return *this;
    }
};

class CoutLogger final
{
public:
    CoutStream LogFatal()
    {
        return log("FATAL");
    }

    CoutStream LogError()
    {
        return log("ERROR");
    }

    CoutStream LogWarn()
    {
        return log("WARN");
    }

    CoutStream LogInfo()
    {
        return log("INFO");
    }

    CoutStream LogDebug()
    {
        return log("DEBUG");
    }

    CoutStream LogVerbose()
    {
        return log("VERBOSE");
    }

private:
    CoutStream log(const char* type)
    {
        CoutStream s;
        s << type << "|";
        return s;
    }
};

inline CoutLogger& GetLogger()
{
    static CoutLogger l;
    return l;
}

} // namespace crypto
} // namespace ara

#else

namespace ara
{
namespace crypto
{
inline log::Logger& GetLogger()
{
    const core::StringView ctxId{"CRYP"};
    const core::StringView ctxDescription{"FC CRYPTO logging context"};

    #ifdef VERBOSE_LOGGING
    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    static auto l = log::CreateLogger(ctxId, ctxDescription, log::LogLevel::kVerbose);
    #else
    // clang-format off
    // RULECHECKER_comment(3, 1, check_static_object_dynamic_initialization, "singleton implemented with construct on first use idiom, init/deinit order problems not possible", true)
    // clang-format on
    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI 52378
    static auto l = log::CreateLogger(ctxId, ctxDescription);
    #endif

    return l;
}

} // namespace crypto
} // namespace ara

#endif

#define LOG(level) \
    ara::crypto::GetLogger().Log##level() << pthread_self() << __FILENAME__ << __LINE__ << "|"

#define LOG_FATAL LOG(Fatal)
#define LOG_ERROR LOG(Error)
#define LOG_WARN LOG(Warn)
#define LOG_INFO LOG(Info)
#define LOG_DEBUG LOG(Debug)
#define LOG_VERBOSE LOG(Verbose)

#endif
