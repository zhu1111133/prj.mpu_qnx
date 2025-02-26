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
#include "json_parser_string.h"

namespace bosch
{
namespace vrte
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
    char string[5];

    for (int i { 0 }; i < 4; ++i)
    {
        char c;
        if (!input.get(c))
        {
            return JsonError::JSON_PARSE_ERROR;
        }
        if (c >= '0' && c <= '9')
        {
            string[i] = c;
        }
        else if (c >= 'a' && c <= 'f')
        {
            string[i] = c;
        }
        else if (c >= 'A' && c <= 'F')
        {
            string[i] = c;
        }
        else
        {
            return JsonError::JSON_PARSE_ERROR;
        }
    }
    string[4] = 0;
    char* endptr = nullptr;
    // coverity[cert_err33_c_violation] Because the implementation is designed not to need the error status of value.
    unsigned long int value { strtoul(string, &endptr, 16) };
    if (value == 0UL)
    {
        return JsonError::JSON_PARSE_ERROR;
    }

    if (value < 0x80U)
    {
        if (!push_back(static_cast<char>(value)))
        {
            return JsonError::JSON_OUT_OF_MEMORY;
        }
    }
    else if (value < 0x800U)
    {
        // coverity[autosar_cpp14_a4_7_1_violation] Because the implementation is designed not to overflow
        if (!push_back(static_cast<char>((value >> 6) | 0xc0U)) || !push_back(static_cast<char>((value & 0x3fU) | 0x80U)))
        {
            return JsonError::JSON_OUT_OF_MEMORY;
        }
    }
    else
    {
        // coverity[autosar_cpp14_a4_7_1_violation] Because the implementation is designed not to overflow
        if (!push_back(static_cast<char>((value >> 12) | 0xe0U))
        // coverity[autosar_cpp14_a4_7_1_violation] Because the implementation is designed not to overflow
            || !push_back(static_cast<char>(((value >> 6) & 0x3fU) | 0x80U))
        // coverity[autosar_cpp14_a4_7_1_violation] Because the implementation is designed not to overflow
            || !push_back(static_cast<char>((value & 0x3fU) | 0x80U)))
        {
            return JsonError::JSON_OUT_OF_MEMORY;
        }
    } // more than 16 bits are not possible with JSON, so no "else" here
    return JsonError::JSON_NO_ERROR;
}

/**
 * @brief parse and store escaped character that were initiated by "\" in input
 * @param[in] input : object to read the data from
 * @return "JSON_NO_ERROR" or cause of failure. see "json_types.h"
 */

// RULECHECKER_comment(1, 1, check_max_cyclomatic_complexity, "This is justifiable, all cases are required to be checked.", true);
JsonError JsonParserStringItem::parse_escaped(JsonInputInterface& input) noexcept
{
    char c;
    if (input.get(c))
    {
        switch (c)
        {
            case '"':
                if (!push_back('\"'))
                {
                    return JsonError::JSON_OUT_OF_MEMORY;
                }
                return JsonError::JSON_NO_ERROR;
            case '\\':
                if (!push_back('\\'))
                {
                    return JsonError::JSON_OUT_OF_MEMORY;
                }
                return JsonError::JSON_NO_ERROR;
            case '/':
                if (!push_back('/'))
                {
                    return JsonError::JSON_OUT_OF_MEMORY;
                }
                return JsonError::JSON_NO_ERROR;
            case 'b':
                if (!push_back('\b'))
                {
                    return JsonError::JSON_OUT_OF_MEMORY;
                }
                return JsonError::JSON_NO_ERROR;
            case 'f':
                if (!push_back('\f'))
                {
                    return JsonError::JSON_OUT_OF_MEMORY;
                }
                return JsonError::JSON_NO_ERROR;
            case 'n':
                if (!push_back('\n'))
                {
                    return JsonError::JSON_OUT_OF_MEMORY;
                }
                return JsonError::JSON_NO_ERROR;
            case 'r':
                if (!push_back('\r'))
                {
                    return JsonError::JSON_OUT_OF_MEMORY;
                }
                return JsonError::JSON_NO_ERROR;
            case 't':
                if (!push_back('\t'))
                {
                    return JsonError::JSON_OUT_OF_MEMORY;
                }
                return JsonError::JSON_NO_ERROR;
            case 'u':
                return parse_4hex(input);
        }
    }
    return JsonError::JSON_PARSE_ERROR;
}

/**
 * @brief parser call for string items
 * @param[in] input : object to read the data from
 * @return "JSON_NO_ERROR" or cause of failure. see "json_types.h"
 */

JsonError JsonParserStringItem::parse(JsonInputInterface& input) noexcept
{
    if (JsonError::JSON_NO_ERROR != parse_char_no_store<'"'>(input))
    {
        return JsonError::JSON_PARSE_ERROR;
    }
    char c;
    do
    {
        if (!input.get(c))
        {
            return JsonError::JSON_PARSE_ERROR;
        }
        if (c != '"')
        {
            if (c == '\\')
            {
                JsonError error { parse_escaped(input) };
                if (error != JsonError::JSON_NO_ERROR)
                {
                    return error;
                }
            }
            else
            {
                if (!push_back(c))
                {
                    return JsonError::JSON_OUT_OF_MEMORY;
                }
            }
        }
    } while (c != '"');
    return JsonError::JSON_NO_ERROR;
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

} // namespace json
} // namespace vrte
} // namespace bosch
