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
//* @file        json_parser.cpp
//* @brief       json parser implementation
//*
//* @swcomponent json_parser
//*******************************************************************************/

#include "inc/json_parser.h"
// PRQA S 3044, 3128, 3333 EOF # Placement new and pointer-to-integer cast required for memory pool allocator
// PRQA S 2323, 3045, 3120, 4283, 4287, 4678 EOF # 2323 overriding virtual function; 3045 narrowing conversion; 3120 implicit integer conversion; 4283 function argument type mismatch; 4287 type conversion; 4678 non-throwing function

namespace bosch
{
namespace bsw
{
namespace swupdate
{
namespace json
{
/**
 * @brief constructor
 * @param[in] mem_size : size of the memory that should be handled
 * @param[in] memory : pointer of the memory
 * @param[in] storer : instance of the storer class that is used to store the parsed data
 */

JsonParser::JsonParser(const size_t mem_size, void* memory, JsonStorerInterface& storer)
    : JsonParserInterface{}
    , m_max_caller_deepness{1}  // set default to 1; will be overwritten by calling "parse"
    , m_current_call_deepness(0)
    , m_factory(mem_size, memory)
    , m_json_storer(storer)
    , m_error_detected(false)
    , m_pos(0U)      // only default, will be overwritten by interface before it will be used
    , m_line(0U)     // only default, will be overwritten by interface before it will be used
    , m_linepos(0U)  // only default, will be overwritten by interface before it will be used
{
}

/**
 * @brief parser function that parses data from "input" and sends the result of each element to the
 *               "storer" that was defined while creating the parser.
 * @param [in] input object: input, Derivation of "JsonInputInterface".
 * @param [in] max_caller_deepness : maximum caller deepness that should be used while parsing.
 *                                   The parser will stop if the limit is reached.
 * @return JSON_NO_ERROR or some error occurred. See "json_types.h" for more infos-
 */

JsonError JsonParser::parse(JsonInputInterface& input, const uint32_t max_caller_deepness) noexcept
{
    char c = '\0';
    m_max_caller_deepness = max_caller_deepness;
    m_current_call_deepness = 0;
    m_error_detected = false;
    JsonError error = JSON_PARSE_ERROR;
    if (input.get(c)) {
        input.unget();
        JsonParserBaseItem* const ptr = create(c);
        // coco begin validated: requires JSON_OUT_OF_MEMORY; cannot be simulated without mocking memory allocator
        if (nullptr == ptr) {
            error = JSON_OUT_OF_MEMORY;
        } else {
        // coco end
            // parse any created item (object, array, value, ...)
            error = ptr->parse(input);
        }
    }
    if (error != JSON_NO_ERROR) {
        set_error(input);
    }
    input.reset_to_defaults();
    return error;
}

/**
 * @brief get error position of parsed text
 * @param [in] pos : reference to absolute position in text.
 * @param [in] line : reference to line that has error to parse.
 * @param [in] line_position : position in the line.
 * @return true if some error occurred, false if not. References are only updated if return value is true
 */

bool JsonParser::get_error_position(uint32_t& pos, uint32_t& line, uint32_t& line_position) const noexcept
{
    if (!m_error_detected) {
        return false;
    }
    pos = m_pos;
    line = m_line;
    line_position = m_linepos;
    return true;
}

/**
 * @brief helper function that is used in different places to read over whitespaces
 * @param [in] input object: input, Derivation of "JsonInputInterface".
 * @param [in] c : Reference to character that is read. Is only valid if the return
 *                 value of this function is "JSON_NO_ERROR"
 * @return JSON_NO_ERROR or some error occurred. See "json_types.h" for more infos-
 */

JsonError JsonParser::get_first_char_after_whiterspace(JsonInputInterface& input, char& c) noexcept
{
    JsonParserBaseItem* const whitespace_item = create((' '));
    // coco begin validated: requires JSON_OUT_OF_MEMORY; cannot be simulated without mocking memory allocator
    if (nullptr == whitespace_item) {
        return JSON_OUT_OF_MEMORY;
    }
    // coco end
    const JsonError err = whitespace_item->parse(input);
    // coco begin validated: whitespace parser always returns JSON_NO_ERROR; error branch is unreachable
    if (err != JSON_NO_ERROR) {
        return err;
    }
    // coco end
    // coco begin validated: requires JSON_MEMORY_ERROR from internal memory corruption; cannot be simulated without mocking memory allocator
    if (!whitespace_item->destroy()) {
        return JSON_MEMORY_ERROR;
    }
    // coco end
    // coco begin validated: requires input exhaustion immediately after whitespace; only reachable with truncated JSON input
    if (!input.get(c)) {
        return JSON_PARSE_ERROR;
    }
    // coco end
    return JSON_NO_ERROR;
}

void JsonParser::set_error(JsonInputInterface& input)
{
    m_error_detected = true;
    m_pos = input.get_position();
    m_line = input.get_line();
    m_linepos = input.get_line_position();
}

/**
 * @brief get verbose error text for an error code.
 * @param [in] error_code : error code to check.
 * @return pointer to const char pointer that holds the c like string.
 */

const char* JsonParserInterface::get_error_text(const JsonError error_code)
{
    switch (error_code) {
    case JSON_NO_ERROR: {
        return "no error";
    }
    case JSON_OUT_OF_MEMORY: {
        return "internal memory exhausted";
    }
    case JSON_PARSE_ERROR: {
        return "parse error";
    }
    case JSON_CALL_ERROR: {
        return "maximum caller deepness reached";
    }
    case JSON_STORER_ERROR: {
        return "storer object reports an error";
    }
    case JSON_MEMORY_ERROR: {
        return "internal memory error";
    }
    default: {
        return "unknown error";
    }
    }
}

/**
 * @brief Factory method for creating the parser. This one will be created from the memory that is given as arguments.
 * @param [in] mem_size : size of the memory the parser uses.
 * @param [in] memory : pointer to that memory
 * @param [in] storer : Storer class that will be used by the returned parser object to store parts of the JSON script.
 * @return nullptr -> not enough memory, else a pointer to the instance of a parser. The rest of the memory will
 *                    be used by the parser later while parsing.
 */

JsonParserInterface*
JsonParserInterface::create_parser(size_t mem_size, void* memory, JsonStorerInterface& storer) noexcept
{
    const uintptr_t aligned_mem_ptr = JsonMemory::get_aligned_mem(memory);
    const size_t align_size = aligned_mem_ptr - reinterpret_cast<uintptr_t>(memory);
    if (align_size != 0) {
        mem_size -= align_size;
        memory = reinterpret_cast<void*>(aligned_mem_ptr);
    }
    if (mem_size < sizeof(JsonParser)) {
        return nullptr;
    }
    if (memory) {
        /* coverity[no_corresponding_delete] Placement new on pre-allocated buffer; memory is managed externally, no operator delete needed. */
        JsonParserInterface* const return_value = new (memory) JsonParser(mem_size - sizeof(JsonParser),
                                                                    reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(memory) + sizeof(JsonParser)),
                                                                    storer);
        return return_value;
    }
    else {
        return reinterpret_cast<JsonParserInterface*>(memory);
    }
}
}  // namespace json
}  // namespace swupdate
}  // namespace bsw
}  // namespace bosch
