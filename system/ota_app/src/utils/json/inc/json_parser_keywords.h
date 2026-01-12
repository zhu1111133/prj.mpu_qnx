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
//* @file        json_parser_keywords.h
//* @brief       json parser "true", "false" and "null" header
//*
//* @swcomponent json_parser
//*******************************************************************************/

#ifndef JSON_PARSER_KEYWORDS_H_23849784978432
#define JSON_PARSER_KEYWORDS_H_23849784978432

#include "json_parser.h"

namespace bosch
{
namespace bsw
{
namespace swupdate
{
namespace json
{
/**
 * @brief parser class to handle the keyword "true"
 *
 */

class JsonParserTrueItem final : public JsonParserBaseItem
{
public:
    /**
     * @brief constructor
     * @param[in] parser : reference to parser this item is connected to
     */
    JsonParserTrueItem(JsonParserInterface& parser)
        : JsonParserBaseItem(parser) {}
    /**
     * @brief parser call
     * @param[in] input : object to read the data from
     * @return always "JSON_PARSE_ERROR". See "json_types.h"
     */
    virtual JsonError parse(JsonInputInterface& input) noexcept override;
    /**
     * @brief method for getting the stored string or a default string defined for each class
     * @return returns always "true"
     */
    virtual const char* c_str() const noexcept override { return "true"; }
    /**
     * @brief add item to object with the storer
     * @param[in] storer : storer that handles the storage
     * @param[in] name : name of the item
     * @return return value of the storer
     */
    virtual bool add_object_storer(JsonStorerInterface& storer, const char* name) noexcept override;
    /**
     * @brief add item to array with the storer
     * @param[in] storer : storer that handles the storage
     * @param[in] name : name of the item
     * @return return value of the storer
     */
    virtual bool add_array_storer(JsonStorerInterface& storer) noexcept override;
};

/**
 * @brief parser class to handle the keyword "false"
 *
 */

class JsonParserFalseItem final : public JsonParserBaseItem
{
public:
    /**
     * @brief constructor
     * @param[in] parser : reference to parser this item is connected to
     */
    JsonParserFalseItem(JsonParserInterface& parser)
        : JsonParserBaseItem(parser) {}
    /**
     * @brief parser call
     * @param[in] input : object to read the data from
     * @return always "JSON_PARSE_ERROR". See "json_types.h"
     */
    virtual JsonError parse(JsonInputInterface& input) noexcept override;
    /**
     * @brief method for getting the stored string or a default string defined for each class
     * @return returns always "false"
     */
    virtual const char* c_str() const noexcept override { return "false"; }
    /**
     * @brief add item to object with the storer
     * @param[in] storer : storer that handles the storage
     * @param[in] name : name of the item
     * @return return value of the storer
     */
    virtual bool add_object_storer(JsonStorerInterface& storer, const char* name) noexcept override;
    /**
     * @brief add item to array with the storer
     * @param[in] storer : storer that handles the storage
     * @param[in] name : name of the item
     * @return return value of the storer
     */
    virtual bool add_array_storer(JsonStorerInterface& storer) noexcept override;
};

/**
 * @brief parser class to handle the keyword "null"
 *
 */

class JsonParserNullItem final : public JsonParserBaseItem
{
public:
    /**
     * @brief constructor
     * @param[in] parser : reference to parser this item is connected to
     */
    JsonParserNullItem(JsonParserInterface& parser)
        : JsonParserBaseItem(parser) {}
    /**
     * @brief parser call
     * @param[in] input : object to read the data from
     * @return always "JSON_PARSE_ERROR". See "json_types.h"
     */
    virtual JsonError parse(JsonInputInterface& input) noexcept override;
    /**
     * @brief method for getting the stored string or a default string defined for each class
     * @return returns always "null"
     */
    virtual const char* c_str() const noexcept override { return "null"; }
    /**
     * @brief add item to object with the storer
     * @param[in] storer : storer that handles the storage
     * @param[in] name : name of the item
     * @return return value of the storer
     */
    virtual bool add_object_storer(JsonStorerInterface& storer, const char* name) noexcept override;
    /**
     * @brief add item to array with the storer
     * @param[in] storer : storer that handles the storage
     * @param[in] name : name of the item
     * @return return value of the storer
     */
    virtual bool add_array_storer(JsonStorerInterface& storer) noexcept override;
};

}  // namespace json
}  // namespace swupdate
}  // namespace bsw
}  // namespace bosch

#endif
