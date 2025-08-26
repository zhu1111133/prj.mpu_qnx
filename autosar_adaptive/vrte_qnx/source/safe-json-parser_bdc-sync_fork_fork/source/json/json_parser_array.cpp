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

#include "json_parser_array.h"
#include "json_parser_value.h"
#include "json_parser_whitespace.h"

namespace bosch
{
namespace vrte
{
namespace json
{

/**
 * @brief helper function to handle the things at the end of a successful parsed item
 * @return JSON_NO_ERROR or error code: See json_types.h for more details
 */

JsonError JsonParserArrayItem::finish_array() const noexcept
{
    if (!m_parser.get_json_storer().CloseArrayAndLeaveSubnode())
    {
        return JsonError::JSON_STORER_ERROR;
    }
    else
    {
        if (m_parser.decrement_caller_deepness())
        {
            return JsonError::JSON_NO_ERROR;
        }
        else
        {
            return JsonError::JSON_CALL_ERROR;
        }
    }
}

/**
 * @brief parser call interface for items
 * @param[in] input : object to read the data from
 * @return "JSON_NO_ERROR" or cause of failure. see "json_types.h"
 */

JsonError JsonParserArrayItem::parse(JsonInputInterface& input) noexcept
{
    if (!m_parser.increment_caller_deepness())
    {
        return JsonError::JSON_CALL_ERROR;
    }
    if (JsonError::JSON_NO_ERROR == parse_char_no_store<'['>(input))
    {
        char c;
        JsonError error { m_parser.get_first_char_after_whiterspace(input, c) };
        if (JsonError::JSON_NO_ERROR != error)
        {
            return error;
        }
        if (c == ']')
        {
            return finish_array();
        }
        input.unget();
        do
        {
            JsonParserBaseItem* value_item { m_parser.create(JSON_VALUE_CHAR) };
            if (nullptr == value_item)
            {
                return JsonError::JSON_OUT_OF_MEMORY;
            }
            JsonError valuItemParseError { value_item->parse(input) };
            if (valuItemParseError != JsonError::JSON_NO_ERROR)
            {
                return valuItemParseError;
            }
            if (!value_item->destroy())
            {
                return JsonError::JSON_MEMORY_ERROR;
            }
            if (!input.get(c))
            {
                return JsonError::JSON_PARSE_ERROR;
            }
            if ((c != ',') && (c != ']'))
            {
                return JsonError::JSON_PARSE_ERROR;
            }
        } while (c != ']');
        return finish_array();
    }
    else
    {
        return JsonError::JSON_PARSE_ERROR;
    }
}

}
}
}
