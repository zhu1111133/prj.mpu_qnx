#ifndef COM_UTILS_LOGGER_HPP
#define COM_UTILS_LOGGER_HPP

#include "logger/AraLogLogger.hpp"

namespace com
{
namespace utils
{
inline namespace fake
{
using Logger = ::ara::log::Logger;

} // namespace fake
} // namespace utils
} // namespace com

#endif // COM_UTILS_LOGGER_HPP
