// @copyright (c) 2023 ETAS GmbH . All rights reserved.

#ifndef IAMLOGGER_HPP
#define IAMLOGGER_HPP

#include "ara/core/string_view.h"
#include "ara/log/logger.h"

namespace api {
namespace utils {

/// Return the filename and its first parent directory(if present) of the given
/// filepath
///
/// Examples:
/// Filename("/foo/bar/baz") = "bar/baz"
/// Filename("foo") = "foo"
inline const char *Filename(ara::core::StringView filepath) {
  const auto n = ara::core::StringView::npos;
  auto first = filepath.find_last_of('/');
  if (first == n) {
    return filepath.data();
  }
  auto second = filepath.find_last_of('/', first - 1U);
  if (second == n) {
    return filepath.data() + first + 1;
  }
  return filepath.data() + second + 1;
}

} // namespace utils
} // namespace api

#define __FILENAME__ api::utils::Filename(ara::core::StringView{__FILE__})

namespace ara {
namespace iam {

/// @brief Returns the instance of the Logger for the IAM logging context.
///
/// This function returns a reference to a static Logger object created using
/// the construct on first use idiom. The Logger is initialized with the
/// specified context ID, context description, and log level.
///
/// @returns A reference to the Logger object for the IAM logging context.

inline ara::log::Logger &GetLogger() {
  const core::StringView ctxId{"IAM"};
  const core::StringView ctxDescription{"FC IAM logging context"};
  // clang-format off
    // RULECHECKER_comment(2, 1, check_static_object_dynamic_initialization, "singleton implemented with construct on first use idiom, init/deinit order problems not possible", true)
  // clang-format on
  static auto l = ara::log::CreateLogger(ctxId, ctxDescription,
                                         ara::log::LogLevel::kVerbose);
  return l;
}

} // namespace iam
} // namespace ara

#define LOG(level)                                                             \
  ara::iam::GetLogger().Log##level()                                           \
      << pthread_self() << __FILENAME__ << __LINE__ << "|"

#define LOG_FATAL LOG(Fatal)
#define LOG_ERROR LOG(Error)
#define LOG_WARN LOG(Warn)
#define LOG_INFO LOG(Info)
#define LOG_DEBUG LOG(Debug)
#define LOG_VERBOSE LOG(Verbose)

#endif // IAMLOGGER_HPP
