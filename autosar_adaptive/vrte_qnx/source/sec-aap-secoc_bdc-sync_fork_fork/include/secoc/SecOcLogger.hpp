//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// © 2023 ETAS GmbH . All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

#ifndef SEC_AAP_SECOC_INCLUDE_SECOC_SECOCLOGGER_HPP_
#define SEC_AAP_SECOC_INCLUDE_SECOC_SECOCLOGGER_HPP_

#include "ara/core/string_view.h"
#include "ara/log/logger.h"
#include <sstream>
#include <string>

#ifndef __UT__

// namespace secoc
//{
namespace utils
{
/// Return the filename and its first parent directory(if present) of the given filepath
///
/// Examples:
/// Filename("/foo/bar/baz") = "bar/baz"
/// Filename("foo") = "foo"
inline const char* Filename(ara::core::StringView filepath)
{
    
    const size_t n {ara::core::StringView::npos};
    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] #52378: type auto shall not be initialized with {} AUTOSAR.8.5.3A
    auto first = filepath.find_last_of('/');
    if (first == n)
    {
        return filepath.data();
    }
    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] #52378: type auto shall not be initialized with {} AUTOSAR.8.5.3A
    auto second = filepath.find_last_of('/', first - 1U);
    if (second == n)
    {
        // coverity[autosar_cpp14_m5_0_15_violation:FALSE] -> False positive, bracket operator is used, not pointer arithmetic
        return &(filepath.data()[second + 1]);
    }
    // coverity[autosar_cpp14_m5_0_15_violation:FALSE] -> False positive, bracket operator is used, not pointer arithmetic
    return &(filepath.data()[second + 1]);
}

} // namespace utils
    //} // namespace secoc

#endif

#ifdef __UT__
    #define __FILENAME__ __FILE__
#else
    #define __FILENAME__ utils::Filename(ara::core::StringView{__FILE__})
#endif

#ifdef __UT__

// Use std::cout for UT code

namespace bosch
{
namespace vrte
{
namespace sec
{
namespace secoc
{
namespace log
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

} // namespace log
} // namespace secoc
} // namespace sec
} // namespace vrte
} // namespace bosch

#else

namespace bosch
{
namespace vrte
{
namespace sec
{
namespace secoc
{
namespace log
{

inline ara::log::Logger& GetLogger()
{
    const ara::core::StringView ctxId{"SECO"};
    const ara::core::StringView ctxDescription{"context for secoc dlt logging"};
    // LogLevel should not be hardcoded, it will taken from the configuration
    // clang-format off
    // RULECHECKER_comment(2, 1, check_static_object_dynamic_initialization, "singleton implemented with construct on first use idiom, init/deinit order problems not possible", true)
    // clang-format on
    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] #52378: type auto shall not be initialized with {} AUTOSAR.8.5.3A
    static auto l = ara::log::CreateLogger(ctxId, ctxDescription);
    return l;
}

} // namespace log
} // namespace secoc
} // namespace sec
} // namespace vrte
} // namespace bosch

#endif

#define LOG(level)                                         \
    bosch::vrte::sec::secoc::log::GetLogger().Log##level() \
        << pthread_self() << __FILENAME__ << __LINE__ << "|"

#define LOG_FATAL LOG(Fatal)
#define LOG_ERROR LOG(Error)
#define LOG_WARN LOG(Warn)
#define LOG_INFO LOG(Info)
#define LOG_DEBUG LOG(Debug)
#define LOG_VERBOSE LOG(Verbose)

namespace util
{
namespace bytes
{
inline std::string ToHex(const std::uint8_t* buf, const std::size_t len)
{
    if (buf == nullptr)
    {
        return "";
    }
    static constexpr std::array<std::uint8_t, 16> hexTable{
        {0x30U, 0x31U, 0x32U, 0x33U, 0x34U, 0x35U, 0x36U, 0x37U, 0x38U, 0x39U, 0x61U, 0x62U, 0x63U, 0x64U, 0x65U, 0x66U}};
    // coverity[autosar_cpp14_a4_7_1_violation] data loss not possible
    const size_t outLen {static_cast<size_t>(len * 2U)};
    std::string out{};
    out.reserve(outLen);
    // clang-format off
    // RULECHECKER_comment(4, 2, check_underlying_widening_cast_int, "Widening and conversion to char needed for utility function", true)
    // clang-format on
    for (std::size_t i {0U}; i < len; ++i)
    {
        // coverity[autosar_cpp14_m5_0_15_violation:FALSE] -> False positive, at is used, not pointer arithmetic
        out.push_back(static_cast<char>(hexTable.at(static_cast<std::size_t>((buf[i] >> 4U) & 0x0fU))));
        // coverity[autosar_cpp14_m5_0_15_violation:FALSE] -> False positive, at is used, not pointer arithmetic
        out.push_back(static_cast<char>(hexTable.at(static_cast<std::size_t>(buf[i] & 0x0fU))));
    }
    return out;
}

} // namespace bytes

} // namespace util

#endif /* SEC_AAP_SECOC_INCLUDE_SECOC_SECOCLOGGER_HPP_ */
