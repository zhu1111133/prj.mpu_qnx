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
//* @file        json_parser_number.h
//* @brief       json parser number header
//*
//* @swcomponent json_parser
//*******************************************************************************/

#ifndef JSON_PARSER_NUMBER_H_23849784978432
#define JSON_PARSER_NUMBER_H_23849784978432

#include "json_parser.h"
// PRQA S 2203, 2323, 2541 EOF # 2203 explicit cast; 2323 overriding virtual function; 2541 parameter shadowing

namespace bosch
{
namespace bsw
{
namespace swupdate
{
namespace json
{
/**
 * @brief parser class for handling number items
 *
 */

class JsonParserNumberItem final : public JsonParserBaseItemWithString
{
public:
    /**
     * @brief constructor
     * @param[in] parser : reference to parser this item is connected to
     */
    JsonParserNumberItem(JsonParserInterface& parser)
        : JsonParserBaseItemWithString(parser) {}
    /**
     * @brief parser call
     * @param[in] input : object to read the data from
     * @return always "JSON_PARSE_ERROR". See "json_types.h"
     */
    JsonError parse(JsonInputInterface& input) noexcept final;
    /**
     * @brief add item to object with the storer
     * @param[in] storer : storer that handles the storage
     * @param[in] name : name of the item
     * @return return value of the storer
     */
    bool add_object_storer(JsonStorerInterface& storer, const char* name) noexcept final;
    /**
     * @brief add item to array with the storer
     * @param[in] storer : storer that handles the storage
     * @param[in] name : name of the item
     * @return return value of the storer
     */
    bool add_array_storer(JsonStorerInterface& storer) noexcept final;

private:
    /**
     * @brief method for reading a charater from input and check for "-".
     *        If the check is successful, it will be store at the end of the string
     * @return JSON_NO_ERROR for success. "JSON_PARSE_ERROR" for wrong character. "JSON_OUT_OF_MEMORY" if there is no
     * memory left
     */
    JsonError parse_sign(JsonInputInterface& input) noexcept
    {
        return JsonParserBaseItemWithString::parse_char<'-'>(input);
    }
    /**
     * @brief method for reading a charater from input and check for "0".
     *        If the check is successful, it will be store at the end of the string
     * @return JSON_NO_ERROR for success. "JSON_PARSE_ERROR" for wrong character. "JSON_OUT_OF_MEMORY" if there is no
     * memory left
     */
    JsonError parse_zero(JsonInputInterface& input) noexcept
    {
        return JsonParserBaseItemWithString::parse_char<'0'>(input);
    }
    /**
     * @brief method for reading a charater from input and check if it is in the range from "1" to "9" (inclusive) .
     *        If the check is successful, it will be store at the end of the string
     * @return JSON_NO_ERROR for success. "JSON_PARSE_ERROR" for wrong character. "JSON_OUT_OF_MEMORY" if there is no
     * memory left
     */
    JsonError parse_digit1to9(JsonInputInterface& input) noexcept
    {
        return JsonParserBaseItemWithString::parse_char<'1', '9'>(input);
    }
    /**
     * @brief method for reading a charater from input and check if it is in the range from "0" to "9" (inclusive) .
     *        If the check is successful, it will be store at the end of the string
     * @return JSON_NO_ERROR for success. "JSON_PARSE_ERROR" for wrong character. "JSON_OUT_OF_MEMORY" if there is no
     * memory left
     */
    JsonError parse_digit(JsonInputInterface& input) noexcept
    {
        return JsonParserBaseItemWithString::parse_char<'0', '9'>(input);
    }
    /**
     * @brief method for reading a charater from input and check for ".".
     *        If the check is successful, it will be store at the end of the string
     * @return JSON_NO_ERROR for success. "JSON_PARSE_ERROR" for wrong character. "JSON_OUT_OF_MEMORY" if there is no
     * memory left
     */
    JsonError parse_dot(JsonInputInterface& input) noexcept
    {
        return JsonParserBaseItemWithString::parse_char<'.'>(input);
    }
    /**
     * @brief method for reading a charater from input and check for exponent prefix
     *        If the check is successful, all characters will be stored at the end of the string
     * @return JSON_NO_ERROR for success. "JSON_PARSE_ERROR" for wrong input. "JSON_OUT_OF_MEMORY" if there is no memory
     * left
     */
    JsonError parse_exponent_prefix(JsonInputInterface& input) noexcept;
    /**
     * @brief method for reading charaters from input and parse in all digts .
     *        If the check is successful, it will be store at the end of the string
     * @return JSON_NO_ERROR for success. "JSON_PARSE_ERROR" for wrong input. "JSON_OUT_OF_MEMORY" if there is no memory
     * left
     */
    JsonError parse_digits(JsonInputInterface& input) noexcept;
    /**
     * @brief interpret the string stored in this object as double.
     *        precondition : the input was parsed successfully with "parse"
     * @return value or undefined, if precondition is wrong
     */
    Double get_double_value() const noexcept;
    /**
     * @brief interpret the string stored in this object as double.
     *        precondition : "check_int" returned "true" before and the input was parsed successfully with "parse"
     * @return value or undefined, if precondition is wrong
     */
    int32_t get_int_value() const noexcept;
    /**
     * @brief check if the value can be interpreted as "int32_t" or not
     *        if the string contains a dot or expornent, this is not true
     *        if the value of the string is out of range, this is not true
     * @return string stored in this object can be interpreted as "int32_t", a call to "get_int_value" will give a valid
     * result
     */
    bool check_int() const noexcept;
};

}  // namespace json
}  // namespace swupdate
}  // namespace bsw
}  // namespace bosch

#endif
