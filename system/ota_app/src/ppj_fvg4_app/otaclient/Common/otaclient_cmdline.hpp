/// ==============================================================================
/// C O P Y R I G H T
/// ------------------------------------------------------------------------------
/// Copyright (c) 2023 by Robert Bosch GmbH. All rights reserved.
///
/// The reproduction, distribution and utilization of this file as
/// well as the communication of its contents to others without express
/// authorization is prohibited. Offenders will be held liable for the
/// payment of damages. All rights reserved in the event of the grant
/// of a patent, utility model or design.
/// ==============================================================================

/// @file         src/lib/app/otaclient_cmdline.hpp
/// @brief
/// @copyright    Robert Bosch GmbH 2024
/// @author       IGE1SZH
/// @version
/// @remarks

#ifndef OTACLIENT_CMDLINE_HPP
#define OTACLIENT_CMDLINE_HPP

#include "typesdefine.hpp"
#include <array>
#include <charconv>
#include <fcntl.h>
#include <iterator>
#include <string.h> // PRQA S 1014 # strlen/strcmp from <cstring> used directly in this file; explicit include required for portability
#include <unistd.h>
// PRQA S 5029, 5017 EOF # strlen/strcmp from <cstring> used for bounded JSON field parsing
// PRQA S 2839, 5223 EOF # The cmdline is explicitly marked as ending with '\0'
// PRQA S 1068, 2303 EOF # local static, safe for this function
// PRQA S 3137 EOF # The actual content of proc/cmdline is text
// PRQA S 3600 EOF # Use O_RDONLY is a POSIX recommended writing style
// PRQA S 3840 EOF # array decays to pointer, safe usage
// PRQA S 4117 EOF # variable is intentionally immutable, it serves as a safe intermediate
// PRQA S 4677 EOF # This is an intentionally designed output parameter to meet the function interface
// PRQA S 2336 EOF # No local static storage duration objects are used
// PRQA S 2427 EOF # Command-line parsing relies on standard integral conversions; reviewed for bounded values.
namespace bosch
{
namespace bsw
{
namespace otaclient
{
// cmdline paths
constexpr const Char* CMDLINE_PATH = "/sys/class/boardinfo/cmdline";
constexpr const Char* SECUREBOOT_OPTION = "hobotboot.secureboot";
constexpr const Char* SLOT_SUFFIX_OPTION = "hobotboot.slot_suffix";

//Parse error code enumeration
enum class CmdlineParseError : int32_t {
    Success = 0,        // Parse successful
    OpenFailed = -1,    // Failed to open /proc/cmdline
    CacheFailed = -2,   // Cache initialization failed
    OptionTooLong = -3, // Option name is too long
    InvalidOption = -4, // Specified option not found
    InvalidValue = -5,  // Option value format is invalid
    BufferTooSmall = -6 // Output buffer is too small
};

struct CmdlineResult {
    const char* cmdline;
    size_t len;
    CmdlineParseError error;
};

struct ParseIntResult {
    bool success;
    int32_t value;
    CmdlineParseError error;
};

struct ParseStrResult {
    bool success;
    std::string value;
    CmdlineParseError error;
};

struct GetCurSlotResult {
    bool success;
    int32_t slot;
    CmdlineParseError error;
};

struct IsSecurebootResult {
    bool is_secureboot;
    CmdlineParseError error;
};

//Searching for substrings in a finite length string
//@return pointer to location where the needle first appeared or return nullptr if not found
inline const char* strnstr(const char* haystack, const char* needle, size_t n) {
    // When an empty string is used as the search target, the original string is directly returned
    if (needle[0] == '\0') {
        return haystack;
    }
    
    // Traverse the haystack, but do not exceed the range of n
    for (size_t i = 0; i < n && haystack[i] != '\0'; i++) {
        size_t j = 0;
        
        // Compare the substring while checking the boundaries
        while (needle[j] != '\0' && 
               i + j < n && 
               haystack[i + j] == needle[j]) {
            j++;
        }
        
        // If all characters of needle match successfully
        if (needle[j] == '\0') {
            return &haystack[i];
        }
    }
    
    return nullptr;
}

//Read cmdline content
//@return struct containing pointer to cmdline, its length, and error code
inline CmdlineResult ota_get_cached_cmdline(std::array<char, 2048>& cmdline_cache)
{
    const int32_t fd = open(CMDLINE_PATH, O_RDONLY);
    if (fd < 0) {
        return {nullptr, 0, CmdlineParseError::OpenFailed};
    }

    size_t cmdline_len = 0;
    const ssize_t count = read(fd, cmdline_cache.data(), cmdline_cache.size() - 1U);
    if (count > 0) {
        const size_t count_as_size = static_cast<size_t>(count); /*PRQA S 3000 # Explicit static_cast after positive check (count > 0) ensures safe signed-to-unsigned conversion */
        cmdline_cache[count_as_size] = '\0';
        cmdline_len = count_as_size;
    }
    else {
        cmdline_cache[0] = '\0';
    }
    if (close(fd) != 0) {
        //Do nothing if failed to close, since cmdline has been read
    }

    return {cmdline_cache.data(), cmdline_len, CmdlineParseError::Success};
}

//Parse an integer option value from cmdline
//param option_name Option name (e.g., "hobotboot.secureboot")
//param default_val Default value (used when option is missing or parse fails)
//param error Output parameter: error information (optional, may be nullptr)
//@return struct containing parse success flag, parsed value, and error code
inline ParseIntResult ota_parse_cmdline_int(const char* option_name, int32_t default_val)
{
    // Parameter validation
    if (option_name == nullptr) {
        return {false, default_val, CmdlineParseError::InvalidOption};
    }
    
    // Read cmdline
    std::array<char, 2048> cmdline_cache{};
    const CmdlineResult cmdline_result = ota_get_cached_cmdline(cmdline_cache);
    if (cmdline_result.cmdline == nullptr) {
        return {false, default_val, cmdline_result.error};
    }
    
    // Build full option string: "option_name="
    std::array<char, 512> search_str{};
    const int32_t ret = snprintf(search_str.data(), search_str.size(), "%s=", option_name);
    if (ret < 0 || static_cast<size_t>(ret) >= search_str.size()) {
        return {false, default_val, CmdlineParseError::OptionTooLong};
    }
    
    // Find option
    const char* const c_option = strnstr(cmdline_result.cmdline, search_str.data(), cmdline_result.len);
    if (c_option == nullptr) {
        return {false, default_val, CmdlineParseError::InvalidOption};
    }
    
    // Move to value position
    const size_t search_len = strnlen(search_str.data(), search_str.size());
    const char* p = &c_option[search_len];
    
    // Skip leading spaces
    while (*p == ' ' || *p == '\t') {
        p++;
    }
    
    // Parse number with base autodetection (compatible with strtol(..., base=0))
    const std::string_view value_view{p};
    size_t sign_offset = 0U;
    bool is_negative = false;
    if (!value_view.empty() && ((value_view[0] == '+') || (value_view[0] == '-'))) {
        is_negative = (value_view[0] == '-');
        sign_offset = 1U;
    }

    size_t digits_offset = sign_offset;
    int32_t base = 10;
    if ((value_view.size() > (sign_offset + 2U)) && (value_view[sign_offset] == '0')
        && ((value_view[sign_offset + 1U] == 'x') || (value_view[sign_offset + 1U] == 'X'))) {
        base = 16;
        digits_offset = sign_offset + 2U;
    }
    else if ((value_view.size() > (sign_offset + 1U)) && (value_view[sign_offset] == '0')
             && (value_view[sign_offset + 1U] >= '0') && (value_view[sign_offset + 1U] <= '9')) {
        base = 8;
        digits_offset = sign_offset;
    }
    else {
    }

    const std::string_view digits_view = value_view.substr(digits_offset);
    const char* const parse_begin = digits_view.data();
    const char* parse_end = parse_begin;
    std::advance(parse_end, static_cast<std::ptrdiff_t>(digits_view.size()));

    int64_t parsed_value = 0;
    const auto parse_result = std::from_chars(parse_begin, parse_end, parsed_value, static_cast<int>(base));
    if (parse_result.ec == std::errc::result_out_of_range) {
        return {false, default_val, CmdlineParseError::InvalidValue};
    }
    if (parse_result.ec != std::errc{}) {
        return {false, default_val, CmdlineParseError::InvalidValue};
    }

    // Check parse success (no digit consumed)
    if (parse_result.ptr == parse_begin) {
        return {false, default_val, CmdlineParseError::InvalidValue};
    }

    if (is_negative) {
        parsed_value = -parsed_value;
    }
    if ((parsed_value > static_cast<int64_t>(INT32_MAX)) || (parsed_value < static_cast<int64_t>(INT32_MIN))) {
        return {false, default_val, CmdlineParseError::InvalidValue};
    }
    const int32_t value = static_cast<int32_t>(parsed_value);
    
    // Parse successful
    return {true, value, CmdlineParseError::Success};
}


//Parse a string option value from cmdline
//param option_name Option name
//@return struct containing parse success flag, parsed value, and error code
inline ParseStrResult ota_parse_cmdline_str(const char* option_name)
{
    // Parameter validation
    if (option_name == nullptr) {
        return {false, "", CmdlineParseError::InvalidOption};
    }
    
    // Read cmdline
    std::array<char, 2048> cmdline_cache{};
    const CmdlineResult cmdline_result = ota_get_cached_cmdline(cmdline_cache);
    if (cmdline_result.cmdline == nullptr) {
        return {false, "", cmdline_result.error};
    }
    const char* const cmdline = cmdline_result.cmdline;
    const size_t cmdline_len = cmdline_result.len;
    
    // Build full option string: "option_name="
    std::array<char, 512> search_str{};
    const int32_t ret = snprintf(search_str.data(), search_str.size(), "%s=", option_name);
    if (ret < 0 || static_cast<size_t>(ret) >= search_str.size()) {
        return {false, "", CmdlineParseError::OptionTooLong};
    }
    
    // Find option
    const char* const c_option = strnstr(cmdline, search_str.data(), cmdline_len);
    if (c_option == nullptr) {
        return {false, "", CmdlineParseError::InvalidOption};
    }
    
    // Move to value position
    const size_t search_len = strnlen(search_str.data(), search_str.size());
    const char* p = &c_option[search_len];
    
    // Skip leading spaces
    while (*p == ' ' || *p == '\t') {
        p++;
    }
    
    // Copy value until whitespace or end of string
    std::string value;
    while (*p != '\0' && *p != ' ' && *p != '\t') {
        value.push_back(*p);
        p++;
    }
    
    return {true, value, CmdlineParseError::Success};
}

//Get current boot slot (specifically handles _a/_b/_c format)
//@return struct containing parse success flag, slot value, and error code
inline GetCurSlotResult ota_get_cur_slot()
{
    const auto parse_result = ota_parse_cmdline_str(SLOT_SUFFIX_OPTION);
    
    if (!parse_result.success) {
        return {false, 0, parse_result.error};
    }
    
    const std::string& slot_suffix = parse_result.value;
    
    if (slot_suffix == "_a") {
        return {true, 0, CmdlineParseError::Success};
    } else if (slot_suffix == "_b") {
        return {true, 1, CmdlineParseError::Success};
    } else if (slot_suffix == "_c") {
        return {true, 2, CmdlineParseError::Success};
    } else {
        return {false, 0, CmdlineParseError::InvalidValue};
    }
}

//Check whether current mode is secureboot (convenience function)
//@return struct containing secureboot flag and error code
inline IsSecurebootResult ota_is_secureboot()
{
    const auto result = ota_parse_cmdline_int(SECUREBOOT_OPTION, 0);
    
    if (result.success) {
        return {result.value == 1, CmdlineParseError::Success};
    }
    
    return {false, result.error};
}

}  // namespace otaclient
}  // namespace bsw
}  // namespace bosch

#endif// OTACLIENT_CMDLINE_HPP
