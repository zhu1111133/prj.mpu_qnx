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

#include "json_parser_number.h"
#include "cstdlib"
#include "cstring"

namespace bosch
{
namespace vrte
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
    // E, e, E+, e+, E-, e-
    char c { 0 };
    if (!input.get(c))
    {
        return JsonError::JSON_PARSE_ERROR;
    }

    if (c != 'E' && c != 'e')
    {
        input.unget();
        return JsonError::JSON_PARSE_ERROR;
    }

    if (!push_back(c))
    {
        return JsonError::JSON_OUT_OF_MEMORY;
    }

    if (!input.get(c))
    {
        return JsonError::JSON_NO_ERROR;
    }

    if (c != '-' && c != '+')
    {
        input.unget();
        return JsonError::JSON_NO_ERROR;
    }

    if (!push_back(c))
    {
        return JsonError::JSON_OUT_OF_MEMORY;
    }
    return JsonError::JSON_NO_ERROR;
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
    JsonError return_value { JsonError::JSON_PARSE_ERROR };
    JsonError temp;
    do
    {
        temp = parse_digit(input);
        if (temp == JsonError::JSON_OUT_OF_MEMORY)
        {
            return JsonError::JSON_OUT_OF_MEMORY;
        }
        if (JsonError::JSON_NO_ERROR == temp)
        {
            return_value = JsonError::JSON_NO_ERROR;
        }
    } while (JsonError::JSON_NO_ERROR == temp);
    return return_value;
}

/**
 * @brief parser call
 * @param[in] input : object to read the data from
 * @return always "JSON_PARSE_ERROR". See "json_types.h"
 */

JsonError JsonParserNumberItem::parse(JsonInputInterface& input) noexcept
{
    JsonError error;
    error = parse_sign(input);
    if (error == JsonError::JSON_OUT_OF_MEMORY)
    {
        return error;
    }
    error = parse_zero(input);
    if (error == JsonError::JSON_OUT_OF_MEMORY)
    {
        return JsonError::JSON_OUT_OF_MEMORY;
    }
    if (JsonError::JSON_NO_ERROR == error)
    {
        error = parse_dot(input);
        if (error == JsonError::JSON_OUT_OF_MEMORY)
        {
            return JsonError::JSON_OUT_OF_MEMORY;
        }
        if (JsonError::JSON_NO_ERROR == error)
        {
            error = parse_digits(input);
            if (error != JsonError::JSON_NO_ERROR)
            {
                return error;
            }
        }
    }
    else
    {
        error = parse_digit1to9(input);
        if (error == JsonError::JSON_OUT_OF_MEMORY)
        {
            return JsonError::JSON_OUT_OF_MEMORY;
        }
        if (JsonError::JSON_NO_ERROR == error)
        {
            error = parse_digits(input);
            // JSON_PARSE_ERROR will be accepted
            if (error == JsonError::JSON_OUT_OF_MEMORY)
            {
                return error;
            }
            error = parse_dot(input);
            if (error == JsonError::JSON_OUT_OF_MEMORY)
            {
                return error;
            }
            if (JsonError::JSON_NO_ERROR == error)
            {
                error = parse_digits(input);
                if (error == JsonError::JSON_OUT_OF_MEMORY)
                {
                    return error;
                }
            }
        }
        else
        {
            return JsonError::JSON_PARSE_ERROR;
        }
    }
    error = parse_exponent_prefix(input);
    if (error == JsonError::JSON_OUT_OF_MEMORY)
    {
        return JsonError::JSON_OUT_OF_MEMORY;
    }
    if (JsonError::JSON_NO_ERROR == error)
    {
        error = parse_digits(input);
        return error;
    }
    return JsonError::JSON_NO_ERROR;
}

/**
 * @brief interpret the string stored in this object as double.
 *        precondition : the input was parsed successfully with "parse"
 * @return value or undefined, if precondition is wrong
 */
// coverity[autosar_cpp14_m0_3_2_violation] To design for error checking in advance when calling a function.
double JsonParserNumberItem::get_double_value() noexcept { return strtod(c_str(), nullptr); }

/**
 * @brief interpret the string stored in this object as double.
 *        precondition : "check_int" returned "true" before and the input was parsed successfully with "parse"
 * @return value or undefined, if precondition is wrong
 */
// coverity[autosar_cpp14_m0_3_2_violation] To design for error checking in advance when calling a function.
// coverity[autosar_cpp14_a4_7_1_violation] Because the implementation is designed not to overflow
int32_t JsonParserNumberItem::get_int_value() noexcept { return static_cast<int32_t>(strtoll(c_str(), nullptr, 10)); }

/**
 * @brief check if the value can be interpreted as "int32_t" or not
 *        if the string contains a dot or expornent, this is not true
 *        if the value of the string is out of range, this is not true
 * @return string stored in this object can be interpreted as "int32_t", a call to "get_int_value" will give a valid
 * result
 */

bool JsonParserNumberItem::check_int() noexcept
{
    size_t size { strlen(m_string) };
    for (size_t i { 0U }; i < size; ++i)
    {
        switch (m_string[i])
        {
            case 'E':
            case 'e':
            case '.':
                return false;
            default:
                break;
        }
    }
    if (m_string[0] == '-')
    {
        // check for negative numbers
        if (size > 11U)
        {
            return false;
        }
        else if (size == 11U)
        {
            // make exact check
            if (strcmp(&m_string[1], "2147483648") > 0)
            {
                return false;
            }
        }
    }
    else
    {
        if (size > 10U)
        {
            return false;
        }
        else if (size == 10U)
        {
            // make exact check
            if (strcmp(m_string, "2147483647") > 0)
            {
                return false;
            }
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
    if (!check_int())
    {
        double value { get_double_value() };
        return storer.AddDoubleToObject(name, value);
    }
    else
    {
        int value { get_int_value() };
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
    if (!check_int())
    {
        double value { get_double_value() };
        return storer.AddDoubleToArray(value);
    }
    else
    {
        int32_t value { get_int_value() };
        return storer.AddInt32ToArray(value);
    }
}

}
}
}
