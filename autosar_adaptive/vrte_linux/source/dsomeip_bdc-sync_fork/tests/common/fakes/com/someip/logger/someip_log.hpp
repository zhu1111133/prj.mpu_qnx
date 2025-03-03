#ifndef SOMEIP_LOG_HPP
#define SOMEIP_LOG_HPP

#include "logger/StdoutLogger.hpp"

namespace com
{
namespace someip
{
inline namespace fake
{
using Logger = ::com::test::StdoutLogger;

} // namespace fake
} // namespace someip
} // namespace com
#endif
