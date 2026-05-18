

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

/// @file         src/lib/utl/sourcelocation.h
/// @brief
/// @copyright    Robert Bosch GmbH 2022
/// @author       XQU7SGH
/// @version
/// @remarks

#ifndef SOURCELOCATION_HPP
#define SOURCELOCATION_HPP
#include <cstdint>
#include <string>
#include <cstddef>
#include <ostream>

namespace bosch
{
namespace bsw
{
namespace swupdate
{
namespace utl
{
/* PRQA S 2113 EOF #RB_DEVIATION_PJ-W3_qacpp_2113 */
// PRQA S 2442, 5003 EOF # This is a built-in macro/feature provided by the compiler, which developers cannot avoid using and is safe to use.
class SourceLocation
{
public:
    /**
	 * @brief Get current source location
	 * @param filename
	 * @param function
	 * @param line
	 * @return
	 */
    static constexpr SourceLocation current(const char* filename = __builtin_FILE(), const char* function = __builtin_FUNCTION(), std::uint32_t line = static_cast<std::uint32_t>(__builtin_LINE()))
    {
        return SourceLocation(filename, function, line);
    }

    /** Init current source location
	 * @brief
	 * @param filename
	 * @param function
	 * @param line
	 */
    explicit constexpr SourceLocation(const char* filename = __builtin_FILE(), const char* function = __builtin_FUNCTION(), std::uint32_t line = static_cast<std::uint32_t>(__builtin_LINE()))
    {
        m_filename = filename;
        m_function = function;
        m_line = line;
    }

public:
    std::uint32_t getLine() const;
    const char* getFilename() const;
    const char* getFunction() const;

private:
    std::uint32_t m_line{0U};
    const char* m_filename{nullptr};
    const char* m_function{nullptr};
};

inline std::ostream& operator<<(std::ostream& os, const SourceLocation& location)
{
    os << location.getFunction() << ":" << location.getLine() << std::endl;
    return os;
}

}  // namespace utl
}  // namespace swupdate
}  // namespace bsw
}  // namespace bosch

#endif  //SOURCELOCATION_HPP
