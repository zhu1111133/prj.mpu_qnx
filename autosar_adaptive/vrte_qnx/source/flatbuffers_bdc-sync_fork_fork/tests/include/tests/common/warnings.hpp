/// @copyright 2024 Robert Bosch GmbH. All rights reserved.

#ifndef TESTS_COMMON_WARNINGS_HPP
#define TESTS_COMMON_WARNINGS_HPP


// usable repeatably in all scopes
#ifndef REQUIRE_SEMICOLON
#define REQUIRE_SEMICOLON() static_assert(true)
#endif


// push and pop warnings
#if defined(__GNUC__)
  #define WARNINGS_PUSH() _Pragma("GCC diagnostic push")
  #define WARNINGS_POP()  _Pragma("GCC diagnostic pop")
#elif defined(_MSC_VER)
  #define WARNINGS_PUSH() _Pragma("warning(push)")
  #define WARNINGS_POP()  _Pragma("warning(pop)")
#else
  #define WARNINGS_PUSH() REQUIRE_SEMICOLON()
  #define WARNINGS_POP()  REQUIRE_SEMICOLON()
#endif


// deprecated declarations
#if defined(_MSC_VER)
  #define WARNINGS_DISABLE_DEPRECATED_DECLARATIONS() \
    _Pragma("warning(disable : 4996)")
#elif defined(__GNUC__) && !defined(__clang__)  // GCC
  #define WARNINGS_DISABLE_DEPRECATED_DECLARATIONS() \
    _Pragma("GCC diagnostic ignored \"-Wdeprecated-declarations\"")
#elif defined(__has_warning)  // GCC doesn't support __has_warning
  #if __has_warning("-Wdeprecated-declarations")
    #define WARNINGS_DISABLE_DEPRECATED_DECLARATIONS() \
      _Pragma("GCC diagnostic ignored \"-Wdeprecated-declaratinos\"")
  #endif
#endif
#ifndef WARNINGS_DISABLE_DEPRECATED_DECLARATIONS
  #define WARNINGS_DISABLE_DEPRECATED_DECLARATIONS() \
    REQUIRE_SEMICOLON()
#endif


#endif  // TESTS_COMMON_WARNINGS_HPP
