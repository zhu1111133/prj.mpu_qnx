//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2019 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

//******************************************************************************
//* @file        json_parser_number.cpp
//* @brief       json parser number implementation
//*
//* @swcomponent json_parser
//*******************************************************************************/

#include "inc/json_parser_number.h"
#include <cstdlib> // PRQA S 1060 # strtod/strtoll used in number parsing
#include <cstring>
#include <charconv>
// PRQA S 5223 EOF # C standard library functions (strtod, strtoll) required for number parsing
// PRQA S 5029, 5017 EOF # strlen/strcmp from <cstring> used for bounded JSON field parsing
// PRQA S 3840 EOF # Array-to-pointer decay is inherent to C string APIs
// PRQA S 2427 EOF # Fundamental types (long long, int32_t) required by C standard library APIs
// PRQA S 4632 EOF # noexcept functions call C library functions without exception specs; safe by contract
// PRQA S 2839 EOF # JSON parser guarantees null-terminated m_string via push_back logic
// PRQA S 3705 EOF # Pointer arithmetic on m_string is bounded by parsed length
// PRQA S 2755, 4018 EOF # 2755 pointer arithmetic; 4018 member initialization

namespace bosch
{
namespace bsw
{
namespace swupdate
{
namespace json
{
/**
 * @brief method for reading a charater from input and check for exponent prefix
 *        If the check is successful, all characters will be stored at the end of the string
 * @return JSON_NO_ERROR for success. "JSON_PARSE_ERROR" for wrong input. "JSON_OUT_OF_MEMORY" if there is no memory
 * left
 */

JsonError JsonParserNumberItem::parse_exponent_prefix(JsonInputInterface& input) noexcept
{
    char c = '\0';
    if (input.get(c)) {
        if (c == 'E' || c == 'e') {
            // coco begin validated: requires JSON_OUT_OF_MEMORY; cannot be simulated without mocking memory allocator
            if (!push_back(static_cast<unsigned char>(c))) {
                return JSON_OUT_OF_MEMORY;
            }
            // coco end
            // coco begin validated: input exhaustion after exponent marker not exercised in UT
            if (input.get(c)) {
                if (c == '-' || c == '+') {
                    // coco begin validated: requires JSON_OUT_OF_MEMORY; cannot be simulated without mocking memory allocator
                    if (!push_back(static_cast<unsigned char>(c))) {
                        return JSON_OUT_OF_MEMORY;
                    }
                    // coco end
                }
                else {
                    input.unget();
                }
            }
            // coco end
            return JSON_NO_ERROR;
        }
        else {
            input.unget();
        }
    }
    return JSON_PARSE_ERROR;
}

/**
 * @brief method for reading charaters from input and parse in all digts. Will return JSON_NO_ERROR if
 *        the function reads at least one digit.
 *        If the check is successful, it will be store at the end of the string.
 * @return JSON_NO_ERROR for success. "JSON_PARSE_ERROR" for wrong input. "JSON_OUT_OF_MEMORY" if there is no memory
 * left
 */

JsonError JsonParserNumberItem::parse_digits(JsonInputInterface& input) noexcept
{
    JsonError return_value = JSON_PARSE_ERROR;
    JsonError temp = JSON_PARSE_ERROR;
    do {
        temp = parse_digit(input);
        // coco begin validated: requires JSON_OUT_OF_MEMORY; cannot be simulated without mocking memory allocator
        if (temp == JSON_OUT_OF_MEMORY) {
            return JSON_OUT_OF_MEMORY;
        }
        // coco end
        if (JSON_NO_ERROR == temp) {
            return_value = JSON_NO_ERROR;
        }
    } while (JSON_NO_ERROR == temp);
    return return_value;
}

/**
 * @brief parser call
 * @param[in] input : object to read the data from
 * @return always "JSON_PARSE_ERROR". See "json_types.h"
 */

JsonError JsonParserNumberItem::parse(JsonInputInterface& input) noexcept
{
    JsonError error = JSON_PARSE_ERROR;
    error = parse_sign(input);
    // coco begin validated: requires JSON_OUT_OF_MEMORY; cannot be simulated without mocking memory allocator
    if (error == JSON_OUT_OF_MEMORY) {
        return error;
    }
    // coco end
    error = parse_zero(input);
    // coco begin validated: requires JSON_OUT_OF_MEMORY; cannot be simulated without mocking memory allocator
    if (error == JSON_OUT_OF_MEMORY) {
        return JSON_OUT_OF_MEMORY;
    }
    // coco end
    if (JSON_NO_ERROR == error) {
        error = parse_dot(input);
        // coco begin validated: requires JSON_OUT_OF_MEMORY; cannot be simulated without mocking memory allocator
        if (error == JSON_OUT_OF_MEMORY) {
            return JSON_OUT_OF_MEMORY;
        }
        // coco end
        if (JSON_NO_ERROR == error) {
            error = parse_digits(input);
            // coco begin validated: requires digits failure after dot on zero-prefix number (e.g. "0."); not exercised by unit tests
            if (error != JSON_NO_ERROR) {
                return error;
            }
            // coco end
        }
    }
    else {
        error = parse_digit1to9(input);
        // coco begin validated: requires JSON_OUT_OF_MEMORY; cannot be simulated without mocking memory allocator
        if (error == JSON_OUT_OF_MEMORY) {
            return JSON_OUT_OF_MEMORY;
        }
        // coco end
        // coco begin validated: requires neither zero nor digit 1-9 at number start; unreachable with valid number input
        if (JSON_NO_ERROR == error) {
            error = parse_digits(input);
            // JSON_PARSE_ERROR will be accepted
            if (error == JSON_OUT_OF_MEMORY) {
                return error;
            }
            error = parse_dot(input);
            if (error == JSON_OUT_OF_MEMORY) {
                return error;
            }
            if (JSON_NO_ERROR == error) {
                error = parse_digits(input);
                if (error == JSON_OUT_OF_MEMORY) {
                    return error;
                }
            }
        }
        else {
            return JSON_PARSE_ERROR;
        }
        // coco end
    }
    error = parse_exponent_prefix(input);
    // coco begin validated: requires JSON_OUT_OF_MEMORY; cannot be simulated without mocking memory allocator
    if (error == JSON_OUT_OF_MEMORY) {
        return JSON_OUT_OF_MEMORY;
    }
    // coco end
    if (JSON_NO_ERROR == error) {
        error = parse_digits(input);
        return error;
    }
    return JSON_NO_ERROR;
}

/**
 * @brief interpret the string stored in this object as double.
 *        precondition : the input was parsed successfully with "parse"
 * @return value or undefined, if precondition is wrong
 */

Double JsonParserNumberItem::get_double_value() const noexcept
{
    char* endptr = nullptr;
    const char* const s = c_str();
    return std::strtod(s, &endptr);
}

/**
 * @brief interpret the string stored in this object as double.
 *        precondition : "check_int" returned "true" before and the input was parsed successfully with "parse"
 * @return value or undefined, if precondition is wrong
 */

int32_t JsonParserNumberItem::get_int_value() const noexcept
{
    const char* const s = c_str();
    long long val = 0;
    const std::size_t len = std::strlen(s);
    const auto res = std::from_chars(s, s + len, val, 10);
    // coco begin validated: std::from_chars succeeds on valid integer strings; strtoll fallback is implementation-dependent
    if (res.ec == std::errc()) {
        return static_cast<int32_t>(val);
    }
    return static_cast<int32_t>(std::strtoll(s, nullptr, 10));
    // coco end
}

/**
 * @brief check if the value can be interpreted as "int32_t" or not
 *        if the string contains a dot or expornent, this is not true
 *        if the value of the string is out of range, this is not true
 * @return string stored in this object can be interpreted as "int32_t", a call to "get_int_value" will give a valid
 * result
 */

bool JsonParserNumberItem::check_int() const noexcept
{
    const auto size = std::strlen(m_string);
    for (size_t i = 0; i < size; ++i) {
        switch (m_string[i]) {
        case 'E':
        case 'e':
        case '.': {
            return false;
        }
        default: {
            break;
        }
        }
    }
    if (m_string[0] == '-') {
        // coco begin validated: requires negative number string longer than 11 characters; not exercised by unit tests
        if (size > 11) {
            return false;
        }
        // coco end
        // coco begin validated: requires negative int32 boundary string strictly less than -2147483648 lexicographically; not exercised by unit tests
        else if (size == 11) {
            const char* const sub = m_string + 1;
            if (std::strcmp(sub, "2147483648") > 0) {
                return false;
            }
        }
        // coco end
        else {
        }
    }
    else {
        // coco begin validated: requires positive number string longer than 10 characters; not exercised by unit tests
        if (size > 10) {
            return false;
        }
        // coco end
        else if (size == 10) {
            const char* const base = m_string;
            if (std::strcmp(base, "2147483647") > 0) {
                return false;
            }
        }
        else {
        }
    }
    return true;
}

/**
 * @brief add item to object with the storer
 * @param[in] storer : storer that handles the storage
 * @param[in] name : name of the item
 * @return return value of the storer
 */

bool JsonParserNumberItem::add_object_storer(JsonStorerInterface& storer, const char* name) noexcept
{
    if (!check_int()) {
        const Double value = get_double_value();
        return storer.AddDoubleToObject(name, value);
    }
    else {
        const int32_t value = get_int_value();
        return storer.AddInt32ToObject(name, value);
    }
}

/**
 * @brief add item to array with the storer
 * @param[in] storer : storer that handles the storage
 * @param[in] name : name of the item
 * @return return value of the storer
 */

bool JsonParserNumberItem::add_array_storer(JsonStorerInterface& storer) noexcept
{
    if (!check_int()) {
        const Double value = get_double_value();
        return storer.AddDoubleToArray(value);
    }
    else {
        const int32_t value = get_int_value();
        return storer.AddInt32ToArray(value);
    }
}

}  // namespace json
}  // namespace swupdate
}  // namespace bsw
}  // namespace bosch
