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
//* @file        json_parser_base.h
//* @brief       json parser base classes header
//*
//* @swcomponent json_parser
//*******************************************************************************/

#ifndef JSON_PARSER_BASE_H_23849784978432
#define JSON_PARSER_BASE_H_23849784978432

#include "json_parser_factory.h"
#include "interface/json_input_interface.h"
#include "interface/json_types.h"
#include "interface/json_storer_interface.h"
// PRQA S 4619 EOF # c_str() lifetime managed by caller; dangling pointer risk documented
// PRQA S 2427 EOF # unsigned char used in template push_back for JSON byte processing
// PRQA S 2203, 2323, 4212 EOF # 2203 explicit cast; 2323 overriding virtual function; 4212 non-inline function in header

namespace bosch
{
namespace bsw
{
namespace swupdate
{
namespace json
{
class JsonParser;

/**
 * @brief parser base item interface class
 *
 */

class JsonParserBaseItem
{
public:
    /**
     * @brief constructor
     * @param[in] parser : reference to parser this item is connected to
     */
    JsonParserBaseItem(JsonParserInterface& parser)
        : m_parser(parser) {}
    /**
     * @brief make destructor virtual and final
     */
    virtual ~JsonParserBaseItem() = default;
    /**
     * @brief use copy constructor is forbidden
     */
    JsonParserBaseItem(const JsonParserBaseItem&) = delete;
    /**
     * @brief use of assignment is forbidden
     */
    JsonParserBaseItem& operator=(const JsonParserBaseItem&) = delete;
    /**
     * @brief get memory for this item free again
     * @return true -> success, else there seems to be an implementation error in the parser
     */
    virtual bool destroy() noexcept;
    /**
     * @brief parser call interface for items
     * @param[in] input : object to read the data from
     * @return "JSON_NO_ERROR" or cause of failure. see "json_types.h"
     */
    virtual JsonError parse(JsonInputInterface& input) noexcept = 0;
    /**
     * @brief add item to object with the storer
     * @param[in] storer : storer that handles the storage
     * @param[in] name : name of the item
     * @return true -> storer reports success
     */
    virtual bool add_object_storer(JsonStorerInterface& storer, const char* name) noexcept = 0;
    /**
     * @brief add item to array with the storer
     * @param[in] storer : storer that handles the storage
     * @param[in] name : name of the item
     * @return true -> storer reports success
     */
    virtual bool add_array_storer(JsonStorerInterface& storer) noexcept = 0;
    /**
     * @brief interface for getting the stored string or a default string defined for each class
     * @return pointer ot string of the class. "nullptr" should never be returned
     */
    virtual const char* c_str() const noexcept = 0;
    /**
     * @brief default for checking if the item is a white space
     * @return false
     */
    virtual bool is_whitespace() const noexcept { return false; }
    /**
     * @brief default for checking if the item is a string
     * @return false
     */
    virtual bool is_string() const noexcept { return false; }
    /**
     * @brief default for checking if the item is an array
     * @return false
     */
    virtual bool is_array() const noexcept { return false; }
    /**
     * @brief default for checking if the item is an object
     * @return false
     */
    virtual bool is_object() const noexcept { return false; }
    /**
     * @brief default for checking if the item is simple type
     * @return true
     */
    virtual bool is_simple_type() const noexcept { return true; }
    /**
     * @brief default for setting a name. for most classes this hould do nothing
     */
    virtual void set_name(const char*) noexcept {}
    /**
     * @brief template for reading a charater from input and check for a value
     * @param[in] T : value to check for
     * @return JSON_NO_ERROR for success. "JSON_PARSE_ERROR" for wrong character.
     */
    template <char T>
    JsonError parse_char_no_store(JsonInputInterface& input) const noexcept
    {
        JsonError return_value = JSON_PARSE_ERROR;
        char c = '\0';
        if (input.get(c)) {
            if (c == T) {
                return_value = JSON_NO_ERROR;
            }
            else {
                input.unget();
            }
        }
        return return_value;
    }

     /* Prevent c_str() on temporaries which would return pointer to internal storage that may
         dangle. The rvalue-qualified overload was removed to avoid overload/virtual conflicts
         on some toolchains. Do not call c_str() on temporaries. */

protected:
    JsonParserInterface& m_parser; /**< parser the item is connected to */
};

/**
 * @brief parser invalid class that will be used to handle wrong charachets in input
 *
 */

class JsonParserInvalidItem final : public JsonParserBaseItem
{
public:
    /**
     * @brief constructor
     * @param[in] parser : reference to parser this item is connected to
     */
    JsonParserInvalidItem(JsonParserInterface& parser)
        : JsonParserBaseItem(parser) {}
    /**
     * @brief parser call
     * @param[in] input : object to read the data from
     * @return always "JSON_PARSE_ERROR". See "json_types.h"
     */
    JsonError parse(JsonInputInterface&) noexcept final { return JSON_PARSE_ERROR; }
    /**
     * @brief add item to object with the storer
     * @param[in] storer : storer that handles the storage
     * @param[in] name : name of the item
     * @return false -> fails always
     */
    bool add_object_storer(JsonStorerInterface&, const char*) noexcept final { return false; }
    /**
     * @brief add item to array with the storer
     * @param[in] storer : storer that handles the storage
     * @return false -> fails always
     */
    bool add_array_storer(JsonStorerInterface&) noexcept final { return false; }
    /**
     * @brief method for getting the stored string or a default string defined for each class
     * @return returns always "INVALID"
     */
    const char* c_str() const noexcept final { return "INVALID"; }
    /**
     * @brief method for checking if the item is simple type
     * @return false
     */
    bool is_simple_type() const noexcept final { return false; }
};

/**
 * @brief parser class that will be used to handle types that can handle a variable length of string
 *        that is stored at the end of the object
 *
 */

class JsonParserBaseItemWithString : public JsonParserBaseItem
{
public:
    /**
     * @brief constructor
     * @param[in] parser : reference to parser this item is connected to
     */
    JsonParserBaseItemWithString(JsonParserInterface& parser)
        : JsonParserBaseItem(parser), m_string_current_pos(0)
    {
        m_string[0] = '\0';
    }
    /**
     * @brief method for getting the stored string.
     * @return returns the stored string
     */
    const char* c_str() const noexcept override { return m_string; }
    /**
     * @brief template for reading a charater from input and check for a value.
     *        If the check is successful, it will be store at the end of the string
     * @param[in] T : value to check for
     * @return JSON_NO_ERROR for success. "JSON_PARSE_ERROR" for wrong character. "JSON_OUT_OF_MEMORY" if there is no
     * memory left
     */
    template <char T>
    JsonError parse_char(JsonInputInterface& input) noexcept
    {
        JsonError return_value = JSON_PARSE_ERROR;
        char c = '\0';
        if (input.get(c)) {
            if (c == T) {
                if (push_back(static_cast<unsigned char>(c))) {
                    return_value = JSON_NO_ERROR;
                }
                else {
                    return_value = JSON_OUT_OF_MEMORY;
                }
            }
            else {
                input.unget();
            }
        }
        return return_value;
    }
    /**
     * @brief template for reading a charater from input and check for a value in a range.
     *        If the check is successful, it will be store at the end of the string
     * @param[in] T1 : lower value to check (inclusive)
     * @param[in] T2 : upper value to check (inclusive)
     * @return JSON_NO_ERROR for success. "JSON_PARSE_ERROR" for wrong character. "JSON_OUT_OF_MEMORY" if there is no
     * memory left
     */
    template <char T1, char T2>
    JsonError parse_char(JsonInputInterface& input) noexcept
    {
        JsonError return_value = JSON_PARSE_ERROR;
        char c = '\0';
        if (input.get(c)) {
            if (c >= T1 && c <= T2) {
                if (push_back(static_cast<unsigned char>(c))) {
                    return_value = JSON_NO_ERROR;
                }
                else {
                    return_value = JSON_OUT_OF_MEMORY;
                }
            }
            else {
                input.unget();
            }
        }
        return return_value;
    }

protected:
    /**
     * @brief method for pushing a character at the end of "m_string"
     * @return true-> character is stored, false -> out of memmory
     */
    bool push_back(const unsigned char c) noexcept;

    size_t m_string_current_pos{0}; /**< position in string */
    /* must be the last entry in memory !!! */
    char m_string[1]; /**< start of the string in memory */
};

}  // namespace json
}  // namespace swupdate
}  // namespace bsw
}  // namespace bosch
#endif
