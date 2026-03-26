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
//* @file        json_parser_array.h
//* @brief       json parser array header
//*
//* @swcomponent json_parser
//*******************************************************************************/

#ifndef JSON_PARSER_ARRAY_H_23849784978432
#define JSON_PARSER_ARRAY_H_23849784978432

#include "json_parser.h"
// PRQA S 2203, 2323 EOF # 2203 explicit cast; 2323 overriding virtual function

namespace bosch
{
namespace bsw
{
namespace swupdate
{
namespace json
{
/**
 * @brief parser item for array
 *
 */

class JsonParserArrayItem final : public JsonParserBaseItem
{
public:
    /**
     * @brief constructor
     * @param[in] parser : reference to parser this item is connected to
     */
    JsonParserArrayItem(JsonParserInterface& parser)
        : JsonParserBaseItem(parser) {}
    /**
     * @brief parser call for array items
     * @param[in] input : object to read the data from
     * @return "JSON_NO_ERROR" or cause of failure. see "json_types.h"
     */
    JsonError parse(JsonInputInterface& input) noexcept final;
    /**
     * @brief method for getting the stored string or a default string defined for each class
     * @return returns always "ARRAY"
     */
    const char* c_str() const noexcept final { return "ARRAY"; }
    /**
     * @brief method for checking if the item is simple type
     * @return false because an array is more complex
     */
    bool is_simple_type() const noexcept final { return false; }
    /**
     * @brief method for checking if the item is an array
     * @return true
     */
    bool is_array() const noexcept final { return true; }
    /**
     * @brief add item to object with the storer
     * @param[in] storer : storer that handles the storage
     * @param[in] name : name of the item
     * @return false -> fails always
     */
    bool add_object_storer(JsonStorerInterface&, const char*) noexcept final { return false; }
    /**
     * @brief add item to array with the storer
     * @param[in] storer : storer that handles the storage
     * @return false -> fails always
     */
    bool add_array_storer(JsonStorerInterface&) noexcept final { return false; }

private:
    /**
     * @brief helper function to handle the things at the end of a successful parsed item
     * @return JSON_NO_ERROR or error code: See json_types.h for more details
     */
    JsonError finish_array() const noexcept;
};

}  // namespace json
}  // namespace swupdate
}  // namespace bsw
}  // namespace bosch

#endif
