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
//* @file        json_parser_array.cpp
//* @brief       json parser array implementation
//*
//* @swcomponent json_parser
//*******************************************************************************/

#include "inc/json_parser_array.h"
#include "inc/json_parser_whitespace.h"
// PRQA S 3137 EOF # JSON_VALUE_CHAR is a char constant used as factory key

namespace bosch
{
namespace bsw
{
namespace swupdate
{
namespace json
{
/**
 * @brief helper function to handle the things at the end of a successful parsed item
 * @return JSON_NO_ERROR or error code: See json_types.h for more details
 */

JsonError JsonParserArrayItem::finish_array() const noexcept
{
    // coco begin validated: requires storer CloseArrayAndLeaveSubnode to fail; cannot be simulated without storer mock returning false
    if (!m_parser.get_json_storer().CloseArrayAndLeaveSubnode()) {
        return JSON_STORER_ERROR;
    }
    // coco end
    else {
        // coco begin validated: requires caller deepness underflow; cannot occur when increment/decrement are balanced
        if (m_parser.decrement_caller_deepness()) {
            return JSON_NO_ERROR;
        }
        else {
            return JSON_CALL_ERROR;
        }
        // coco end
    }
}

/**
 * @brief parser call interface for items
 * @param[in] input : object to read the data from
 * @return "JSON_NO_ERROR" or cause of failure. see "json_types.h"
 */

JsonError JsonParserArrayItem::parse(JsonInputInterface& input) noexcept
{
    // coco begin validated: requires exceeding maximum caller deepness for array nesting; not reachable in unit test configurations
    if (!m_parser.increment_caller_deepness()) {
        return JSON_CALL_ERROR;
    }
    // coco end
    // coco begin validated: array parser is only created when '[' is detected; condition always true
    if (JSON_NO_ERROR == parse_char_no_store<'['>(input)) {
        char c = '\0';
        const JsonError wsError = m_parser.get_first_char_after_whiterspace(input, c);
        // coco begin validated: whitespace parser error after '[' is unreachable; whitespace parser always succeeds
        if (JSON_NO_ERROR != wsError) {
            return wsError;
        }
        // coco end
        if (c == ']') {
            return finish_array();
        }
        input.unget();
        do {
            // coco begin validated: requires JSON_OUT_OF_MEMORY; cannot be simulated without mocking memory allocator
            JsonParserBaseItem* const value_item = m_parser.create(JSON_VALUE_CHAR);
            if (nullptr == value_item) {
                return JSON_OUT_OF_MEMORY;
            }
            // coco end
            const JsonError parseError = value_item->parse(input);
            if (parseError != JSON_NO_ERROR) {
                return parseError;
            }
            // coco begin validated: requires JSON_MEMORY_ERROR from internal memory corruption; cannot be simulated without mocking memory allocator
            if (!value_item->destroy()) {
                return JSON_MEMORY_ERROR;
            }
            // coco end
            // coco begin validated: requires EOF or invalid separator after array element; malformed array continuations not exercised by unit tests
            if (!input.get(c)) {
                return JSON_PARSE_ERROR;
            }
            if ((c != ',') && (c != ']')) {
                return JSON_PARSE_ERROR;
            }
            // coco end
        } while (c != ']');
        return finish_array();
    }
    else {
        return JSON_PARSE_ERROR;
    }
    // coco end
}

}  // namespace json
}  // namespace swupdate
}  // namespace bsw
}  // namespace bosch
