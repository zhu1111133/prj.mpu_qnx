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
#include "json_parser_object.h"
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

JsonError JsonParserObjectItem::finish_object() const noexcept
{
    if (!m_parser.get_json_storer().CloseObjectAndLeaveSubnode())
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

// RULECHECKER_comment(1, 1, check_max_cyclomatic_complexity, "Nested conditionals formatted clearly, make understanding intention easier for reviewers.", true);
JsonError JsonParserObjectItem::parse(JsonInputInterface& input) noexcept
{
    if (!m_parser.increment_caller_deepness())
    {
        return JsonError::JSON_CALL_ERROR;
    }
    JsonError inputParseError { parse_char_no_store<'{'>(input) };
    if (JsonError::JSON_NO_ERROR == inputParseError)
    {
        char c;
        do
        {
            JsonError firstSpaceParseError { m_parser.get_first_char_after_whiterspace(input, c) };
            if (JsonError::JSON_NO_ERROR != firstSpaceParseError)
            {
                return firstSpaceParseError;
            }
            if (c != '}')
            {
                input.unget();
                JsonParserBaseItem* string_item { m_parser.create(c) };
                if (nullptr == string_item)
                {
                    return JsonError::JSON_OUT_OF_MEMORY;
                }
                if (!string_item->is_string())
                {
                    return JsonError::JSON_PARSE_ERROR;
                }
                JsonError stringItemParseError { string_item->parse(input) };
                if (stringItemParseError != JsonError::JSON_NO_ERROR)
                {
                    return stringItemParseError;
                }
                JsonError secondSpaceParseError { m_parser.get_first_char_after_whiterspace(input, c) };
                if (JsonError::JSON_NO_ERROR != secondSpaceParseError)
                {
                    return secondSpaceParseError;
                }
                if (c != ':')
                {
                    return JsonError::JSON_PARSE_ERROR;
                }
                JsonParserBaseItem* value_item { m_parser.create(JSON_VALUE_CHAR) };
                if (nullptr == value_item)
                {
                    return JsonError::JSON_OUT_OF_MEMORY;
                }
                value_item->set_name(string_item->c_str());
                JsonError valueItemParseError { value_item->parse(input) };
                if (valueItemParseError != JsonError::JSON_NO_ERROR)
                {
                    return valueItemParseError;
                }
                if (!value_item->destroy())
                {
                    return JsonError::JSON_MEMORY_ERROR;
                }
                if (!string_item->destroy())
                {
                    return JsonError::JSON_MEMORY_ERROR;
                }
                if (!input.get(c))
                {
                    return JsonError::JSON_PARSE_ERROR;
                }
                if ((c != ',') && (c != '}'))
                {
                    return JsonError::JSON_PARSE_ERROR;
                }
            }
        } while (c != '}');
        return finish_object();
    }
    else
    {
        return inputParseError;
    }
}

}
}
}
