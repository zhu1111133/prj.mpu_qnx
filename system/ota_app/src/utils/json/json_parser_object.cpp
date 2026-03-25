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

#include <cstring>
#include "inc/json_parser_object.h"
#include "inc/json_parser_value.h"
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
    if (!m_parser.get_json_storer().CloseObjectAndLeaveSubnode()) {
        return JSON_STORER_ERROR;
    }
    else {
        if (m_parser.decrement_caller_deepness()) {
            return JSON_NO_ERROR;
        }
        else {
            return JSON_CALL_ERROR;
        }
    }
}

/**
 * @brief parser call interface for items
 * @param[in] input : object to read the data from
 * @return "JSON_NO_ERROR" or cause of failure. see "json_types.h"
 */

JsonError JsonParserObjectItem::parse(JsonInputInterface& input) noexcept
{
    if (!m_parser.increment_caller_deepness()) {
        return JSON_CALL_ERROR;
    }
    JsonError error = JSON_PARSE_ERROR;
    error = parse_char_no_store<'{'>(input);
    if (JSON_NO_ERROR == error) {
        char c = '\0';
        do {
            const JsonError err = m_parser.get_first_char_after_whiterspace(input, c);
            if (JSON_NO_ERROR != err) {
                return err;
            }
            if (c != '}') {
                input.unget();
                JsonParserBaseItem* const string_item = m_parser.create(c);
                if (nullptr == string_item) {
                    return JSON_OUT_OF_MEMORY;
                }
                if (!string_item->is_string()) {
                    return JSON_PARSE_ERROR;
                }
                const JsonError e1 = string_item->parse(input);
                if (e1 != JSON_NO_ERROR) {
                    return e1;
                }
                const JsonError err2 = m_parser.get_first_char_after_whiterspace(input, c);
                if (JSON_NO_ERROR != err2) {
                    return err2;
                }
                if (c != ':') {
                    return JSON_PARSE_ERROR;
                }
                JsonParserBaseItem* const value_item = m_parser.create(JSON_VALUE_CHAR);
                if (nullptr == value_item) {
                    return JSON_OUT_OF_MEMORY;
                }
                value_item->set_name(string_item->c_str());
                const JsonError e2 = value_item->parse(input);
                if (e2 != JSON_NO_ERROR) {
                    return e2;
                }
                if (!value_item->destroy()) {
                    return JSON_MEMORY_ERROR;
                }
                if (!string_item->destroy()) {
                    return JSON_MEMORY_ERROR;
                }
                if (!input.get(c)) {
                    return JSON_PARSE_ERROR;
                }
                if ((c != ',') && (c != '}')) {
                    return JSON_PARSE_ERROR;
                }
            }
        } while (c != '}');
        return finish_object();
    }
    else {
        return error;
    }
}

}  // namespace json
}  // namespace swupdate
}  // namespace bsw
}  // namespace bosch
