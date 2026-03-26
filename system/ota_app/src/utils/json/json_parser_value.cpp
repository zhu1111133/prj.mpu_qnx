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
//* @file        json_parser_value.cpp
//* @brief       json parser value implementation
//*
//* @swcomponent json_parser
//*******************************************************************************/

#include "inc/json_parser_value.h"
// PRQA S 6005 EOF # 6005 function cognitive complexity

namespace bosch
{
namespace bsw
{
namespace swupdate
{
namespace json
{
/**
 * @brief store given item if it is a complex item
 * @param[in] item : pointer to item
 * @return if the item is a complex item -> result of the store. Else always "true"
 */

bool JsonParserValueItem::store_complex_value(const JsonParserBaseItem& item) noexcept
{
    if (item.is_object()) {
        if (m_name) {
            return m_parser.get_json_storer().CreateAndEnterSubnodeObjectToObject(m_name);
        } else {
            return m_parser.get_json_storer().CreateAndEnterSubnodeObjectToArray();
        }
    } else if (item.is_array()) {
        if (m_name) {
            return m_parser.get_json_storer().CreateAndEnterSubnodeArrayToObject(m_name);
        } else {
            return m_parser.get_json_storer().CreateAndEnterSubnodeArrayToArray();
        }
    }
    else {
    }
    return true;
}

/**
 * @brief store given item if it is a simple item
 * @param[in] item : pointer to item
 * @return if the item is a simple item -> result of the store. Else always "true"
 */

bool JsonParserValueItem::store_simple_value(JsonParserBaseItem& item) noexcept
{
    if (item.is_simple_type()) {
        if (m_name) {
            return item.add_object_storer(m_parser.get_json_storer(), m_name);
        } else {
            return item.add_array_storer(m_parser.get_json_storer());
        }
    }
    return true;
}

/**
 * @brief parser call
 * @param[in] input : object to read the data from
 * @return "JSON_NO_ERROR" or cause of failure. see "json_types.h"
 */

JsonError JsonParserValueItem::parse(JsonInputInterface& input) noexcept
{
    char c = '\0';
    // coverity[unused_value] : Intentional re-initialization pattern.
    JsonError result = JSON_PARSE_ERROR;
    if (input.get(c)) {
        input.unget();
        JsonParserBaseItem* item = m_parser.create(c);
        if (item == nullptr) {
            return JSON_OUT_OF_MEMORY;
        }
        if (item->is_whitespace()) {
            const JsonError wsErr = item->parse(input);
            if (wsErr != JSON_NO_ERROR) {
                return wsErr;
            }
            if (!item->destroy()) {
                return JSON_MEMORY_ERROR;
            }
            if (!input.get(c)) {
                return JSON_PARSE_ERROR;
            }
            input.unget();
            item = m_parser.create(c);
            if (item == nullptr) {
                return JSON_OUT_OF_MEMORY;
            }
        }
        if (item->is_whitespace()) {
            return JSON_PARSE_ERROR;
        }
        if (!store_complex_value(*item)) {
            return JSON_STORER_ERROR;
        }
        result = item->parse(input);  // store result for later return
        if (result == JSON_NO_ERROR) {
            if (!store_simple_value(*item)) {
                return JSON_STORER_ERROR;
            }
        }
        if (!item->destroy()) {
            return JSON_MEMORY_ERROR;
        }
        if (!input.get(c)) {
            return result;  // return result from above
        }
        input.unget();
        item = m_parser.create(c);
        if (item == nullptr) {
            return JSON_OUT_OF_MEMORY;
        }
        if (item->is_whitespace()) { // PRQA S 1800 # Indentation corrected
            const JsonError wsErr = item->parse(input);
            if (wsErr != JSON_NO_ERROR) {
                return wsErr;
            }
            if (!item->destroy()) {
                return JSON_MEMORY_ERROR;
            }
        }
        return result;  // return result from above
    }
    return JSON_PARSE_ERROR;
}

}  // namespace json
}  // namespace swupdate
}  // namespace bsw
}  // namespace bosch
