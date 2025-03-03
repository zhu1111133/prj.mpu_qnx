#ifndef COM_UTILS_LOGGER_HPP
#define COM_UTILS_LOGGER_HPP

#include "logger/StdoutLogger.hpp"

namespace com
{
namespace utils
{
inline namespace fake
{
using Logger = ::com::test::StdoutLogger;

} // namespace fake
} // namespace utils
} // namespace com

#endif // COM_UTILS_LOGGER_HPP
