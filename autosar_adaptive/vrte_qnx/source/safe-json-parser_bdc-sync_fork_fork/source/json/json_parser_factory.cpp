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

#include "json_parser_whitespace.h"
#include "json_parser_number.h"
#include "json_parser_string.h"
#include "json_parser_keywords.h"
#include "json_parser_value.h"
#include "json_parser_array.h"
#include "json_parser_object.h"

namespace bosch
{
namespace vrte
{
namespace json
{

/**
 * @brief create item based on the first character found in input
 * @param[in] first_char : character found in input
 * @param[in] parser : parser that is needed for item constructors
 */

// RULECHECKER_comment(1, 1, check_max_cyclomatic_complexity, "This is justifiable, all cases are required to be checked.", true);
JsonParserBaseItem* JsonParserItemFactory::create(const char first_char, JsonParserInterface& parser) noexcept
{
    switch (first_char)
    {
        case ' ':
        case '\r':
        case '\n':
        case '\t':
            return allocateItem<JsonParserWhitespaceItem>(parser);
        case '-':
        case '0':
        case '1':
        case '2':
        case '3':
        case '4':
        case '5':
        case '6':
        case '7':
        case '8':
        case '9':
            return allocateItem<JsonParserNumberItem>(parser);
        case '"':
            return allocateItem<JsonParserStringItem>(parser);
        case 't':
            return allocateItem<JsonParserTrueItem>(parser);
        case 'f':
            return allocateItem<JsonParserFalseItem>(parser);
        case 'n':
            return allocateItem<JsonParserNullItem>(parser);
        case '[':
            return allocateItem<JsonParserArrayItem>(parser);
        case '{':
            return allocateItem<JsonParserObjectItem>(parser);
        case JSON_VALUE_CHAR: // special case : create value item
            return allocateItem<JsonParserValueItem>(parser);
        default:
            return allocateItem<JsonParserInvalidItem>(parser);
    }
}

}
}
}
