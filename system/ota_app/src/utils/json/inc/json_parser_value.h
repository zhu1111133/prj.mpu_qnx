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
//* @file        json_parser_value.h
//* @brief       json parser value header
//*
//* @swcomponent json_parser
//*******************************************************************************/

#ifndef JSON_PARSER_VALUE_H_23849784978432
#define JSON_PARSER_VALUE_H_23849784978432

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
 * @brief parser item for value parsing
 *
 */

class JsonParserValueItem final : public JsonParserBaseItem
{
public:
    /**
     * @brief constructor
     * @param[in] parser : reference to parser this item is connected to
     */
    JsonParserValueItem(JsonParserInterface& parser)
        : JsonParserBaseItem(parser), m_name(nullptr) {}
    /**
     * @brief parser call
     * @param[in] input : object to read the data from
     * @return "JSON_NO_ERROR" or cause of failure. see "json_types.h"
     */
    JsonError parse(JsonInputInterface& input) noexcept final;
    /**
     * @brief method for getting the stored string or a default string defined for each class
     * @return returns always "VALUE"
     */
    const char* c_str() const noexcept final { return "VALUE"; }
    /**
     * @brief set the name
     */
    void set_name(const char* name) noexcept final { m_name = name; }
    /**
     * @brief add item to object with the storer
     * @param[in] storer : storer that handles the storage
     * @param[in] name : name of the item
     * @return return value of the storer
     */
    bool add_object_storer(JsonStorerInterface&, const char*) noexcept final { return false; }
    /**
     * @brief add item to array with the storer
     * @param[in] storer : storer that handles the storage
     * @return return value of the storer
     */
    bool add_array_storer(JsonStorerInterface&) noexcept final { return false; }
    /**
     * @brief method for checking if the item is simple
     * @return always false
     */
    bool is_simple_type() const noexcept final { return false; }

private:
    /**
     * @brief store given item if it is a complex item
     * @param[in] item : pointer to item
     * @return if the item is a complex item -> result of the store. Else always "true"
     */
    bool store_complex_value(const JsonParserBaseItem& item) noexcept;
    /**
     * @brief store given item if it is a simple item
     * @param[in] item : pointer to item
     * @return if the item is a simple item -> result of the store. Else always "true"
     */
    bool store_simple_value(JsonParserBaseItem& item) noexcept;
    const char* m_name; /**< pointer to the name of the value */
};

}  // namespace json
}  // namespace swupdate
}  // namespace bsw
}  // namespace bosch

#endif
