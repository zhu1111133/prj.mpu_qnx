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
//* @file        json_parser_string.h
//* @brief       json parser string header
//*
//* @swcomponent json_parser
//*******************************************************************************/

#ifndef JSON_PARSER_STRING_H_23849784978432
#define JSON_PARSER_STRING_H_23849784978432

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
 * @brief parser item for string
 *
 */

class JsonParserStringItem final : public JsonParserBaseItemWithString
{
public:
    /**
     * @brief constructor
     * @param[in] parser : reference to parser this item is connected to
     */
    JsonParserStringItem(JsonParserInterface& parser)
        : JsonParserBaseItemWithString(parser) {}
    /**
     * @brief parser call
     * @param[in] input : object to read the data from
     * @return "JSON_NO_ERROR" or cause of failure. see "json_types.h"
     */
    JsonError parse(JsonInputInterface& input) noexcept final;
    /**
     * @brief method for checking if the item is a string
     * @return true
     */
    bool is_string() const noexcept final { return true; }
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
     * @return return value of the storer
     */
    bool add_array_storer(JsonStorerInterface& storer) noexcept final;

private:
    /**
     * @brief parse and store escaped character that were initiated by "\" in input
     * @param[in] input : object to read the data from
     * @return "JSON_NO_ERROR" or cause of failure. see "json_types.h"
     */
    JsonError parse_escaped(JsonInputInterface& input) noexcept;
    /**
     * @brief parse and store 4 hexadecimal digits from input
     * @param[in] input : object to read the data from
     * @return "JSON_NO_ERROR" or cause of failure. see "json_types.h"
     */
    JsonError parse_4hex(JsonInputInterface& input) noexcept;
};

}  // namespace json
}  // namespace swupdate
}  // namespace bsw
}  // namespace bosch

#endif
