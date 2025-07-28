/// @copyright 2023 Robert Bosch GmbH. All rights reserved.

#ifndef UTILS_COMMON_H
#define UTILS_COMMON_H

// Add to the end of a macro definition to force using a macro as a statement
#define REQUIRE_SEMICOLON static_assert(true, "")

// Necessary because _Pragma("x" "y") won't work directly
#define DO_PRAGMA_(x) _Pragma(#x)
#define DO_PRAGMA(x) DO_PRAGMA_(x)

#ifdef __CTC__
    #define CTC_ANNOTATION(justification_literal) \
        DO_PRAGMA(CTC ANNOTATION justification_literal) REQUIRE_SEMICOLON
#else
    #define CTC_ANNOTATION(justification_literal) REQUIRE_SEMICOLON
#endif

#ifdef __CTC__
    #define EXCLUDE_COVERAGE_START(justification_literal) \
        CTC_ANNOTATION(justification_literal); _Pragma("CTC SKIP") REQUIRE_SEMICOLON
#else
    #define EXCLUDE_COVERAGE_START(justification_literal) REQUIRE_SEMICOLON
#endif

#ifdef __CTC__
    #define EXCLUDE_COVERAGE_END() _Pragma("CTC ENDSKIP") REQUIRE_SEMICOLON
#else
    #define EXCLUDE_COVERAGE_END() REQUIRE_SEMICOLON
#endif

/// @brief Specify behaviour for validity checks when opening files/storages. In some cases(e.g. explicit recovery
// functions have been called), we don't want to check if the storage or files are valid so that a recovery can be
// attempted.
enum class CheckValidity
{
    SKIP,
    ENABLE
};

#endif  // UTILS_COMMON_H
