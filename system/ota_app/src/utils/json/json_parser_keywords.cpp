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
//* @file        json_parser_keywords.cpp
//* @brief       jjson parser "true", "false" and "null" implementation
//*
//* @swcomponent json_parser
//*******************************************************************************/

#include "inc/json_parser_keywords.h"

namespace bosch
{
namespace bsw
{
namespace swupdate
{
namespace json
{
/**
 * @brief parser call for "true"
 * @param[in] input : object to read the data from
 * @return always "JSON_PARSE_ERROR". See "json_types.h"
 */

JsonError JsonParserTrueItem::parse(JsonInputInterface& input) noexcept
{
    // coco begin validated: value parser confirms and ungets 't' before dispatch; first char always matches
    if (JSON_NO_ERROR != parse_char_no_store<'t'>(input)) {
        return JSON_PARSE_ERROR;
    }
    // coco end
    if (JSON_NO_ERROR != parse_char_no_store<'r'>(input)) {
        return JSON_PARSE_ERROR;
    }
    if (JSON_NO_ERROR != parse_char_no_store<'u'>(input)) {
        return JSON_PARSE_ERROR;
    }
    if (JSON_NO_ERROR != parse_char_no_store<'e'>(input)) {
        return JSON_PARSE_ERROR;
    }
    return JSON_NO_ERROR;
}

/**
 * @brief add item to object with the storer
 * @param[in] storer : storer that handles the storage
 * @param[in] name : name of the item
 * @return return value of the storer
 */

bool JsonParserTrueItem::add_object_storer(JsonStorerInterface& storer, const char* name) noexcept
{
    return storer.AddBoolToObject(name, true);
}

/**
 * @brief add item to array with the storer
 * @param[in] storer : storer that handles the storage
 * @param[in] name : name of the item
 * @return return value of the storer
 */

bool JsonParserTrueItem::add_array_storer(JsonStorerInterface& storer) noexcept { return storer.AddBoolToArray(true); }

///////////////////////////////////////////////////////////////////////////////////////////////

/**
 * @brief parser call for "false"
 * @param[in] input : object to read the data from
 * @return always "JSON_PARSE_ERROR". See "json_types.h"
 */

JsonError JsonParserFalseItem::parse(JsonInputInterface& input) noexcept
{
    // coco begin validated: value parser confirms and ungets 'f' before dispatch; first char always matches
    if (JSON_NO_ERROR != parse_char_no_store<'f'>(input)) {
        return JSON_PARSE_ERROR;
    }
    // coco end
    if (JSON_NO_ERROR != parse_char_no_store<'a'>(input)) {
        return JSON_PARSE_ERROR;
    }
    if (JSON_NO_ERROR != parse_char_no_store<'l'>(input)) {
        return JSON_PARSE_ERROR;
    }
    if (JSON_NO_ERROR != parse_char_no_store<'s'>(input)) {
        return JSON_PARSE_ERROR;
    }
    if (JSON_NO_ERROR != parse_char_no_store<'e'>(input)) {
        return JSON_PARSE_ERROR;
    }
    return JSON_NO_ERROR;
}

/**
 * @brief add item to object with the storer
 * @param[in] storer : storer that handles the storage
 * @param[in] name : name of the item
 * @return return value of the storer
 */

bool JsonParserFalseItem::add_object_storer(JsonStorerInterface& storer, const char* name) noexcept
{
    return storer.AddBoolToObject(name, false);
}

/**
 * @brief add item to array with the storer
 * @param[in] storer : storer that handles the storage
 * @param[in] name : name of the item
 * @return return value of the storer
 */

bool JsonParserFalseItem::add_array_storer(JsonStorerInterface& storer) noexcept
{
    return storer.AddBoolToArray(false);
}

///////////////////////////////////////////////////////////////////////////////////////////////

/**
 * @brief parser call for "null"
 * @param[in] input : object to read the data from
 * @return always "JSON_PARSE_ERROR". See "json_types.h"
 */

JsonError JsonParserNullItem::parse(JsonInputInterface& input) noexcept
{
    // coco begin validated: value parser confirms and ungets 'n' before dispatch; first char always matches
    if (JSON_NO_ERROR != parse_char_no_store<'n'>(input)) {
        return JSON_PARSE_ERROR;
    }
    // coco end
    if (JSON_NO_ERROR != parse_char_no_store<'u'>(input)) {
        return JSON_PARSE_ERROR;
    }
    if (JSON_NO_ERROR != parse_char_no_store<'l'>(input)) {
        return JSON_PARSE_ERROR;
    }
    if (JSON_NO_ERROR != parse_char_no_store<'l'>(input)) {
        return JSON_PARSE_ERROR;
    }
    return JSON_NO_ERROR;
}

/**
 * @brief add item to object with the storer
 * @param[in] storer : storer that handles the storage
 * @param[in] name : name of the item
 * @return return value of the storer
 */

bool JsonParserNullItem::add_object_storer(JsonStorerInterface& storer, const char* name) noexcept
{
    return storer.AddNullToObject(name);
}

/**
 * @brief add item to array with the storer
 * @param[in] storer : storer that handles the storage
 * @param[in] name : name of the item
 * @return return value of the storer
 */

bool JsonParserNullItem::add_array_storer(JsonStorerInterface& storer) noexcept { return storer.AddNullToArray(); }

}  // namespace json
}  // namespace swupdate
}  // namespace bsw
}  // namespace bosch
