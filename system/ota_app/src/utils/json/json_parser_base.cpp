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
//* @file        json_parser_base.cpp
//* @brief       json parser base classes implementation
//*
//* @swcomponent json_parser
//*******************************************************************************/

#include "inc/json_parser.h"
// PRQA S 2427 EOF # unsigned char cast required for JSON byte-level string buffer operations
// PRQA S 3137 EOF # Char storage assignment is safe within managed buffer

namespace bosch
{
namespace bsw
{
namespace swupdate
{
namespace json
{
/**
 * @brief get memory for this item free again
 * @return true -> success, else there seems to be an implementation error in the parser
 */

bool JsonParserBaseItem::destroy() noexcept { return m_parser.set_old_memory(reinterpret_cast<void*>(this)); }

/**
 * @brief method for pushing a character at the end of "m_string"
 * @return true-> character is stored, false -> out of memmory
 */

bool JsonParserBaseItemWithString::push_back(const unsigned char c) noexcept
{
    // coco begin validated: requires memory pool exhaustion; cannot be simulated without mocking the memory allocator
    if (m_parser.add_extra_char()) {
        m_string[m_string_current_pos] = static_cast<char>(c); // PRQA S 3137 # Char storage for JSON string buffer
        ++m_string_current_pos;
        m_string[m_string_current_pos] = '\0';
        return true;
    }
    return false;
    // coco end
}

}  // namespace json
}  // namespace swupdate
}  // namespace bsw
}  // namespace bosch
