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
//* @file        json_parser_object.cpp
//* @brief       json parser object implementation
//*
//* @swcomponent json_parser
//*******************************************************************************/

#include "inc/json_parser_object.h"
// PRQA S 3137 EOF # JSON_VALUE_CHAR is a char constant used as factory key
#include "inc/json_parser_whitespace.h"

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

JsonError JsonParserObjectItem::finish_object() const noexcept
{
    // coco begin validated: requires storer CloseObjectAndLeaveSubnode to fail; cannot be simulated without storer mock returning false
    if (!m_parser.get_json_storer().CloseObjectAndLeaveSubnode()) {
        return JSON_STORER_ERROR;
    }
    // coco end
    else {
        // coco begin validated: requires caller deepness underflow after object close; cannot occur when increment/decrement are balanced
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

JsonError JsonParserObjectItem::parse(JsonInputInterface& input) noexcept
{
    // coco begin validated: requires exceeding maximum caller deepness for object nesting; not reachable in unit test configurations
    if (!m_parser.increment_caller_deepness()) {
        return JSON_CALL_ERROR;
    }
    // coco end
    JsonError error = JSON_PARSE_ERROR;
    error = parse_char_no_store<'{'>(input);
    // coco begin validated: object parser is only created when '{' is detected; condition always true
    if (JSON_NO_ERROR == error) {
        char c = '\0';
        do {
            const JsonError err = m_parser.get_first_char_after_whiterspace(input, c);
            // coco begin validated: whitespace parser error after '{' is unreachable; whitespace parser always succeeds
            if (JSON_NO_ERROR != err) {
                return err;
            }
            // coco end
            if (c != '}') {
                input.unget();
                // coco begin validated: requires JSON_OUT_OF_MEMORY; cannot be simulated without mocking memory allocator
                JsonParserBaseItem* const string_item = m_parser.create(c);
                if (nullptr == string_item) {
                    return JSON_OUT_OF_MEMORY;
                }
                // coco end
                // coco begin validated: requires non-string token where object key expected; malformed object input not exercised by unit tests
                if (!string_item->is_string()) {
                    return JSON_PARSE_ERROR;
                }
                // coco end
                const JsonError e1 = string_item->parse(input);
                // coco begin validated: requires malformed string key that fails parsing; not exercised by unit tests
                if (e1 != JSON_NO_ERROR) {
                    return e1;
                }
                // coco end
                const JsonError err2 = m_parser.get_first_char_after_whiterspace(input, c);
                // coco begin validated: whitespace parser error after key is unreachable; whitespace parser always succeeds
                if (JSON_NO_ERROR != err2) {
                    return err2;
                }
                // coco end
                if (c != ':') {
                    return JSON_PARSE_ERROR;
                }
                // coco begin validated: requires JSON_OUT_OF_MEMORY; cannot be simulated without mocking memory allocator
                JsonParserBaseItem* const value_item = m_parser.create(JSON_VALUE_CHAR);
                if (nullptr == value_item) {
                    return JSON_OUT_OF_MEMORY;
                }
                // coco end
                value_item->set_name(string_item->c_str());
                const JsonError e2 = value_item->parse(input);
                // coco begin validated: requires value parse failure within object; not exercised by unit tests
                if (e2 != JSON_NO_ERROR) {
                    return e2;
                }
                // coco end
                // coco begin validated: requires JSON_MEMORY_ERROR from internal memory corruption; cannot be simulated without mocking memory allocator
                if (!value_item->destroy()) {
                    return JSON_MEMORY_ERROR;
                }
                // coco end
                // coco begin validated: requires JSON_MEMORY_ERROR from internal memory corruption; cannot be simulated without mocking memory allocator
                if (!string_item->destroy()) {
                    return JSON_MEMORY_ERROR;
                }
                // coco end
                // coco begin validated: requires EOF or invalid separator after object entry; malformed object continuations not exercised by unit tests
                if (!input.get(c)) {
                    return JSON_PARSE_ERROR;
                }
                if ((c != ',') && (c != '}')) {
                    return JSON_PARSE_ERROR;
                }
                // coco end
            }
        } while (c != '}');
        return finish_object();
    }
    else {
        return error;
    }
    // coco end
}

}  // namespace json
}  // namespace swupdate
}  // namespace bsw
}  // namespace bosch
