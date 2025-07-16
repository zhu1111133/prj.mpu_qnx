/*=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2019 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
*/

#ifndef MOCK_JSON_PARSER_BASE_H__
#define MOCK_JSON_PARSER_BASE_H__

#include "mock_json_parser.h"
#include "mock_json_storer.h"
#include <json/json_parser_base.h>

namespace bosch {
namespace vrte {
namespace json {

class MockJsonParserBaseItem : public JsonParserBaseItem {
public:
    MockJsonParserBaseItem() : JsonParserBaseItem(*m_parser) {}
    MOCK_METHOD1(ParseImpl, JsonError(JsonInputInterface &));
    virtual JsonError parse(JsonInputInterface &input) noexcept
    {
        return ParseImpl(input);
    }
    MOCK_METHOD2(AddObjectStorer, bool(JsonStorerInterface &, const char *));
    virtual bool add_object_storer(JsonStorerInterface &storer, const char *name) noexcept override
    { 
        return AddObjectStorer(storer, name);
    }
    MOCK_METHOD1(AddArrayStorer, bool(JsonStorerInterface &));
    virtual bool add_array_storer(JsonStorerInterface &storer) noexcept override
    {
        return AddArrayStorer(storer);
    }
    MOCK_CONST_METHOD0(C_Str, const char *());
    virtual const char *c_str() const noexcept override
    {
        return C_Str();
    }
    MOCK_CONST_METHOD0(IsWhiteSpace, bool());
    virtual bool is_whitespace() const noexcept override { return IsWhiteSpace(); }
    MOCK_CONST_METHOD0(IsString, bool());
    virtual bool is_string() const noexcept override { return IsString(); }
    MOCK_CONST_METHOD0(IsSimpleType, bool());
    virtual bool is_simple_type() const noexcept override { return IsSimpleType(); }
    MOCK_CONST_METHOD0(IsArray, bool());
    virtual bool is_array() const noexcept override { return IsArray(); }
    MOCK_CONST_METHOD0(IsObject, bool());
    virtual bool is_object() const noexcept override { return IsObject(); }
    MOCK_METHOD1(SetName, void(const char *));
    virtual void set_name(const char *name) noexcept override { return SetName(name); }
    static MockJsonParser *m_parser;
};

MockJsonParser *MockJsonParserBaseItem::m_parser = nullptr;

}
}
}


#endif

