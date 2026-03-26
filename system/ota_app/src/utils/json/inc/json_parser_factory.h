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
//* @file        json_parser_factory.h
//* @brief       json parser factory header
//*
//* @swcomponent json_parser
//*******************************************************************************/

#ifndef JSON_PARSER_FACTORY_H_23849784978432
#define JSON_PARSER_FACTORY_H_23849784978432

#include <vector>
#include "interface/json_storer_interface.h"
#include "interface/json_parser_interface.h"
#include "json_memory.h"
// PRQA S 2323, 3128, 3333 EOF # 2323 overriding virtual function; 3128 function pointer conversion; 3333 narrowing conversion

namespace bosch
{
namespace bsw
{
namespace swupdate
{
namespace json
{
class JsonParserBaseItem;
class JsonParser;

/**
 * @brief factory to create base items
 *
 */

class JsonParserItemFactory final
{
public:
    /**
     * @brief constructor
     * @param[in] size : size of memory that will be used
     * @param[in] memory : pointer to memory that will be used
     */
    JsonParserItemFactory(size_t size, void* memory)
        : m_json_memory(size, memory) {}
    /**
     * @brief use copy constructor is forbidden
     */
    JsonParserItemFactory(const JsonParserItemFactory&) = delete;
    /**
     * @brief use of assignment is forbidden
     */
    JsonParserItemFactory& operator=(const JsonParserItemFactory&) = delete;
    /**
     * @brief create item based on the first character found in input
     * @param[in] first_char : character found in input
     * @param[in] parser : parser that is needed for item constructors
     */
    JsonParserBaseItem* create(const char first_char, JsonParserInterface& parser) noexcept;
    /**
     * @brief add extra char on heap for the current item. This works only for the last item that was created on memory.
     *        This function is used to handle variable length strings.
     * @return "false" -> parser runs out of memory
     */
    inline bool add_extra_char() noexcept { return (m_json_memory.increment()); }
    /**
     * @brief reset the pointer of the current memory back to an older value.
     * @param [in] old_memory : old memory pointer
     * @return "false" -> old memory is not in the currently used area
     */
    inline bool set_old_memory(void* old_memory) noexcept { return m_json_memory.set_old_memory(old_memory); }

private:
    /**
     * @brief template to create a item from "m_json_memory"
     * @param [in] T : class to create
     * @param [in] parser : parser that is needed for constructor of the item
     * @return "nullptr" -> out of memory, else the pointer to created object
     */
    template <class T>
    JsonParserBaseItem* allocateItem(JsonParserInterface& parser)
    {
        void* const ptr = m_json_memory.allocate<T>();
        if (ptr) {
            return new (ptr) T(parser);
        }
        else {
            return nullptr;
        }
    }
    JsonMemory m_json_memory; /**< memory object that will be used to handle memory */
};

}  // namespace json
}  // namespace swupdate
}  // namespace bsw
}  // namespace bosch

#endif
