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
//* @file        json_parser_factory.cpp
//* @brief       json parser factory implementation
//*
//* @swcomponent json_parser
//*******************************************************************************/

#include "inc/json_parser_whitespace.h"
#include "inc/json_parser_number.h"
#include "inc/json_parser_string.h"
#include "inc/json_parser_keywords.h"
#include "inc/json_parser_value.h"
#include "inc/json_parser_array.h"
#include "inc/json_parser_object.h"

namespace bosch
{
namespace bsw
{
namespace swupdate
{
namespace json
{
/**
 * @brief create item based on the first character found in input
 * @param[in] first_char : character found in input
 * @param[in] parser : parser that is needed for item constructors
 */

JsonParserBaseItem* JsonParserItemFactory::create(const char first_char, JsonParserInterface& parser) noexcept
{
    switch (first_char) {
    case ' ': {
        return allocateItem<JsonParserWhitespaceItem>(parser);
    }
    case '\r': {
        return allocateItem<JsonParserWhitespaceItem>(parser);
    }
    case '\n': {
        return allocateItem<JsonParserWhitespaceItem>(parser);
    }
    case '\t': {
        return allocateItem<JsonParserWhitespaceItem>(parser);
    }
    case '-': {
        return allocateItem<JsonParserNumberItem>(parser);
    }
    case '0': {
        return allocateItem<JsonParserNumberItem>(parser);
    }
    case '1': {
        return allocateItem<JsonParserNumberItem>(parser);
    }
    case '2': {
        return allocateItem<JsonParserNumberItem>(parser);
    }
    case '3': {
        return allocateItem<JsonParserNumberItem>(parser);
    }
    case '4': {
        return allocateItem<JsonParserNumberItem>(parser);
    }
    case '5': {
        return allocateItem<JsonParserNumberItem>(parser);
    }
    case '6': {
        return allocateItem<JsonParserNumberItem>(parser);
    }
    case '7': {
        return allocateItem<JsonParserNumberItem>(parser);
    }
    case '8': {
        return allocateItem<JsonParserNumberItem>(parser);
    }
    case '9': {
        return allocateItem<JsonParserNumberItem>(parser);
    }
    case '"': {
        return allocateItem<JsonParserStringItem>(parser);
    }
    case 't': {
        return allocateItem<JsonParserTrueItem>(parser);
    }
    case 'f': {
        return allocateItem<JsonParserFalseItem>(parser);
    }
    case 'n': {
        return allocateItem<JsonParserNullItem>(parser);
    }
    case '[': {
        return allocateItem<JsonParserArrayItem>(parser);
    }
    case '{': {
        return allocateItem<JsonParserObjectItem>(parser);
    }
    case JSON_VALUE_CHAR: {  // special case : create value item
        return allocateItem<JsonParserValueItem>(parser);
    }
    default: {
        return allocateItem<JsonParserInvalidItem>(parser);
    }
    }
}

}  // namespace json
}  // namespace swupdate
}  // namespace bsw
}  // namespace bosch
