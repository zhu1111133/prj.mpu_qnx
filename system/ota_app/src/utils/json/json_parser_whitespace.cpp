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
//* @file        json_parser_whitespace.cpp
//* @brief       json parser whitespace implementation
//*
//* @swcomponent json_parser
//*******************************************************************************/

#include "inc/json_parser_whitespace.h"
// PRQA S 4290 EOF # 4290 for-loop variable type mismatch

namespace bosch
{
namespace bsw
{
namespace swupdate
{
namespace json
{
/**
 * @brief parser call
 * @param[in] input : object to read the data from
 * @return "JSON_NO_ERROR" or cause of failure. see "json_types.h"
 */

JsonError JsonParserWhitespaceItem::parse(JsonInputInterface& input) noexcept
{
    char c = '\0';
    // coco begin validated: false branch (stream EOF) of while(input.get(c)) is unreachable; loop always exits via break on first non-whitespace character
    while (input.get(c)) {
    // coco end
        bool is_whitespace = false;
        switch (c) {
        case ' ': {
            is_whitespace = true;
            break;
        }
        case '\r': {
            is_whitespace = true;
            break;
        }
        case '\n': {
            is_whitespace = true;
            break;
        }
        case '\t': {
            is_whitespace = true;
            break;
        }
        default: {
            is_whitespace = false;
            break;
        }
        }
        if (!is_whitespace) {
            break;
        }
    }
    input.unget();
    return JSON_NO_ERROR;
}

}  // namespace json
}  // namespace swupdate
}  // namespace bsw
}  // namespace bosch
