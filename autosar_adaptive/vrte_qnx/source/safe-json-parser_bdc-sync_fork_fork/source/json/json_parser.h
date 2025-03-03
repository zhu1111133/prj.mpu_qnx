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
//* @file        json_parser.h
//* @brief       json parser header
//*
//* @swcomponent json_parser
//*******************************************************************************/

#ifndef JSON_PARSER_H_23849784978432
#define JSON_PARSER_H_23849784978432

#include <json/json_parser_interface.h>
#include "json_memory.h"
#include "json_parser_base.h"
#include "json_parser_factory.h"
#include <json/json_input_interface.h>
#include <json/json_types.h>
#include <json/json_parser_interface.h>

#include <limits>

// this value is for the "create" method to signal to create a "JsonParserValueItem"
#define JSON_VALUE_CHAR 0

namespace bosch
{
namespace vrte
{
namespace json
{

/**
 * @brief parser implementation class
 *
 */

class JsonParser final : public JsonParserInterface
{
public:
    /**
     * @brief constructor
     * @param[in] mem_size : size of the memory that should be handled
     * @param[in] memory : pointer of the memory
     * @param[in] storer : instance of the storer class that is used to store the parsed data
     */
    JsonParser(const size_t mem_size, void* memory, JsonStorerInterface& storer);
    /**
     * @brief use copy constructor is forbidden
     */
    JsonParser(const JsonParser&) = delete;
    /**
     * @brief use of assignment is forbidden
     */
    JsonParser& operator=(const JsonParser&) = delete;
    /**
     * @brief parser call implementation
     * @param[in] input : object to read the data from
     * @param[in] max_caller_deepness : maximum recursion that is allowed from the caller
     * @return "JSON_NO_ERROR" or cause of failure. see "json_types.h"
     */
    JsonError parse(JsonInputInterface& input, const uint32_t max_caller_deepness) noexcept override;

    /**
     * @brief get error position of parsed text
     * @param [in] pos : reference to absolute position in text.
     * @param [in] line : reference to line that has error to parse.
     * @param [in] line_position : position in the line.
     * @return true if some error occurred, false if not. References are only updated if return value is true
     */
    virtual bool get_error_position(uint32_t& pos, uint32_t& line, uint32_t& line_position) const noexcept override;

    /**
     * @brief Create method for the different items. The first character decides which type
     *        of item will be created
     * @param [in] first_char for object
     * @return pointer ot ther new created item or "nullptr". "nullptr" means that the
     *         parser runs out of memory
     */
    virtual JsonParserBaseItem* create(const char first_char) noexcept override
    {
        return m_factory.create(first_char, *this);
    }
    /**
     * @brief return the object of type "JsonStorerInterface" that was given to the creator function
     * @return the storer.
     */
    virtual JsonStorerInterface& get_json_storer() noexcept override { return m_json_storer; }
    /**
     * @brief add extra char on heap for the current item. This works only for the last item that was created on memory.
     *        This function is used to handle variable length strings.
     * @return "false" -> parser runs out of memory
     */
    virtual bool add_extra_char() noexcept override { return m_factory.add_extra_char(); }
    /**
     * @brief reset the pointer of the current memory back to an older value.
     * @param [in] old_memory : old memory pointer
     * @return "false" -> old memory is not in the currently used area
     */
    virtual bool set_old_memory(void* old_memory) noexcept override { return m_factory.set_old_memory(old_memory); }
    /**
     * @brief increment and check maximum caller deepness.
     * @return false -> maximum deepness reached
     */
    virtual bool increment_caller_deepness() noexcept override
    {
        if (m_current_call_deepness == std::numeric_limits<uint32_t>::max())
        {
            return false;
        }
        ++m_current_call_deepness;
        return (m_current_call_deepness <= m_max_caller_deepness);
    }
    /**
     * @brief decrement and check if caller deepness still >= 0.
     * @return false -> decrement failure
     */
    virtual bool decrement_caller_deepness() noexcept override
    {
        if (m_current_call_deepness > 0U)
        {
            --m_current_call_deepness;
            return true;
        }
        else
        {
            return false;
        }
    }
    /**
     * @brief helper function that is used in different places to read over whitespaces
     * @param [in] input object: input, Derivation of "JsonInputInterface".
     * @param [in] c : Reference to character that is read. Is only valid if the return
     *                 value of this function is "JSON_NO_ERROR"
     * @return JSON_NO_ERROR or some error occurred. See "json_types.h" for more infos-
     */
    virtual JsonError get_first_char_after_whiterspace(JsonInputInterface& input, char& c) noexcept override;

private:
    void set_error(JsonInputInterface& input);
    uint32_t m_max_caller_deepness;     /**< maximum allowed caller deepness */
    uint32_t m_current_call_deepness;   /**< current caller deepness */
    JsonParserItemFactory m_factory;    /**< factory used for creating items */
    JsonStorerInterface& m_json_storer; /**< storer that is used to store the parsed items */
    bool m_error_detected;              /**< parser has detected an error */
    uint32_t m_pos;                     /**< position of the error */
    uint32_t m_line;                    /**< line of the error */
    uint32_t m_linepos;                 /**< position in line of the error */
};

}
}
}

#endif
