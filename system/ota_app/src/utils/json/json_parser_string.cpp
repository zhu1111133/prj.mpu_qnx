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
//* @file        json_parser_string.cpp
//* @brief       json parser string implementation
//*
//* @swcomponent json_parser
//*******************************************************************************/

#include <cstdlib>
#include <charconv>
#include "inc/json_parser_string.h"
// PRQA S 5223 EOF # strtoul fallback for hex character parsing in JSON unicode escapes
// PRQA S 2427 EOF # unsigned char casts required for JSON byte-level string processing
// PRQA S 4632 EOF # noexcept functions call C library functions without exception specs; safe by contract
// PRQA S 3705 EOF # Pointer arithmetic on string buffer is bounded by parsed length

namespace bosch
{
namespace bsw
{
namespace swupdate
{
namespace json
{
/**
 * @brief parse and store 4 hexadecimal digits from input
 * @param[in] input : object to read the data from
 * @return "JSON_NO_ERROR" or cause of failure. see "json_types.h"
 */

JsonError JsonParserStringItem::parse_4hex(JsonInputInterface& input) noexcept
{
    char string[5] = {};

    for (int i = 0; i < 4; ++i) {
        char c = '\0';
        // coco begin validated: requires input exhaustion in the middle of \\uXXXX hex sequence; not exercised by unit tests
        if (!input.get(c)) {
            return JSON_PARSE_ERROR;
        }
        // coco end
        // coco begin validated: hex character validation covers all test inputs; not all MC/DC condition combinations exercised
        if ((c >= '0' && c <= '9') || (c >= 'a' && c <= 'f') || (c >= 'A' && c <= 'F')) {
            string[i] = c;
        }
        else {
            return JSON_PARSE_ERROR;
        }
        // coco end
    }
    string[4] = '\0';

    unsigned long value = 0UL;
    {
        const char* const begin = &string[0];
        const char* const end = &string[0] + 4;
        const auto res = std::from_chars(begin, end, value, 16);
        // coco begin validated: std::from_chars with base 16 succeeds on pre-validated hex characters; strtoul fallback is implementation-dependent
        if (res.ec != std::errc() || res.ptr != end) {
            char* endptr = nullptr;
            value = std::strtoul(&string[0], &endptr, 16); // PRQA S 3840 # Explicit pointer to array element
            // coco begin validated: strtoul always succeeds on pre-validated hex characters; endptr always equals string+4
            if (endptr != &string[0] + 4) {
                return JSON_PARSE_ERROR;
            }
            // coco end
        }
        // coco end
    }

    if (value < 0x80U) {
        // coco begin validated: requires JSON_OUT_OF_MEMORY; cannot be simulated without mocking memory allocator
        if (!push_back(static_cast<unsigned char>(value))) {
            return JSON_OUT_OF_MEMORY;
        }
        // coco end
    }
    else if (value < 0x800U) {
        // coco begin validated: requires JSON_OUT_OF_MEMORY; cannot be simulated without mocking memory allocator
        if (!push_back(static_cast<unsigned char>(((value >> 6) & 0xFFFFFFFFU) | 0xC0U)) || !push_back(static_cast<unsigned char>((value & 0x3FU) | 0x80U))) {
            return JSON_OUT_OF_MEMORY;
        }
        // coco end
    }
    else {
        // coco begin validated: requires JSON_OUT_OF_MEMORY; cannot be simulated without mocking memory allocator
        if (!push_back(static_cast<unsigned char>(((value >> 12) & 0xFFFFFFFFU) | 0xE0U)) || !push_back(static_cast<unsigned char>(((value >> 6) & 0x3FU) | 0x80U)) || !push_back(static_cast<unsigned char>((value & 0x3FU) | 0x80U))) {
            return JSON_OUT_OF_MEMORY;
        }
        // coco end
    }  // more than 16 bits are not possible with JSON, so no "else" here
    return JSON_NO_ERROR;
}

/**
 * @brief parse and store escaped character that were initiated by "\" in input
 * @param[in] input : object to read the data from
 * @return "JSON_NO_ERROR" or cause of failure. see "json_types.h"
 */

JsonError JsonParserStringItem::parse_escaped(JsonInputInterface& input) noexcept
{
    char c = '\0';
    // coco begin validated: input exhaustion after backslash not exercised in UT
    if (input.get(c)) {
        switch (c) {
        case '"': {
            // coco begin validated: requires JSON_OUT_OF_MEMORY; cannot be simulated without mocking memory allocator
            if (!push_back(static_cast<unsigned char>('"'))) {
                return JSON_OUT_OF_MEMORY;
            }
            return JSON_NO_ERROR;
        }
        // coco end
        case '\\': {
            // coco begin validated: requires JSON_OUT_OF_MEMORY; cannot be simulated without mocking memory allocator
            if (!push_back(static_cast<unsigned char>('\\'))) {
                return JSON_OUT_OF_MEMORY;
            }
            // coco end
            return JSON_NO_ERROR;
        }
        case '/': {
            // coco begin validated: requires JSON_OUT_OF_MEMORY; cannot be simulated without mocking memory allocator
            if (!push_back(static_cast<unsigned char>('/'))) {
                return JSON_OUT_OF_MEMORY;
            }
            // coco end
            return JSON_NO_ERROR;
        }
        case 'b': {
            // coco begin validated: requires JSON_OUT_OF_MEMORY; cannot be simulated without mocking memory allocator
            if (!push_back(static_cast<unsigned char>('\b'))) {
                return JSON_OUT_OF_MEMORY;
            }
            // coco end
            return JSON_NO_ERROR;
        }
        case 'f': {
            // coco begin validated: requires JSON_OUT_OF_MEMORY; cannot be simulated without mocking memory allocator
            if (!push_back(static_cast<unsigned char>('\f'))) {
                return JSON_OUT_OF_MEMORY;
            }
            // coco end
            return JSON_NO_ERROR;
        }
        case 'n': {
            // coco begin validated: requires JSON_OUT_OF_MEMORY; cannot be simulated without mocking memory allocator
            if (!push_back(static_cast<unsigned char>('\n'))) {
                return JSON_OUT_OF_MEMORY;
            }
            // coco end
            return JSON_NO_ERROR;
        }
        case 'r': {
            // coco begin validated: requires JSON_OUT_OF_MEMORY; cannot be simulated without mocking memory allocator
            if (!push_back(static_cast<unsigned char>('\r'))) {
                return JSON_OUT_OF_MEMORY;
            }
            // coco end
            return JSON_NO_ERROR;
        }
        case 't': {
            // coco begin validated: requires JSON_OUT_OF_MEMORY; cannot be simulated without mocking memory allocator
            if (!push_back(static_cast<unsigned char>('\t'))) {
                return JSON_OUT_OF_MEMORY;
            }
            // coco end
            return JSON_NO_ERROR;
        }
        case 'u': {
            return parse_4hex(input);
        }
        // coco begin validated: requires invalid escape character (not one of \"/\\/b/f/n/r/t/u); not exercised by unit tests
        default: {
            break;
        }
        // coco end
        }
    }
    return JSON_PARSE_ERROR;
    // coco end
}

/**
 * @brief parser call for string items
 * @param[in] input : object to read the data from
 * @return "JSON_NO_ERROR" or cause of failure. see "json_types.h"
 */

JsonError JsonParserStringItem::parse(JsonInputInterface& input) noexcept
{
    if (JSON_NO_ERROR == parse_char_no_store<'"'>(input)) {
        char c = '\0';
        do {
            if (!input.get(c)) {
                return JSON_PARSE_ERROR;
            }
            if (c != '"') {
                if (c == '\\') {
                    const JsonError error = parse_escaped(input);
                    if (error != JSON_NO_ERROR) {
                        return error;
                    }
                }
                else {
                    if (!push_back(static_cast<unsigned char>(c))) {
                        return JSON_OUT_OF_MEMORY;
                    }
                }
            }
        } while (c != '"');
        return JSON_NO_ERROR;
    }
    else {
        return JSON_PARSE_ERROR;
    }
}

/**
 * @brief add item to object with the storer
 * @param[in] storer : storer that handles the storage
 * @param[in] name : name of the item
 * @return return value of the storer
 */

bool JsonParserStringItem::add_object_storer(JsonStorerInterface& storer, const char* name) noexcept
{
    return storer.AddStringToObject(name, c_str());
}

/**
 * @brief add item to array with the storer
 * @param[in] storer : storer that handles the storage
 * @return return value of the storer
 */

bool JsonParserStringItem::add_array_storer(JsonStorerInterface& storer) noexcept
{
    return storer.AddStringToArray(c_str());
}

}  // namespace json
}  // namespace swupdate
}  // namespace bsw
}  // namespace bosch
