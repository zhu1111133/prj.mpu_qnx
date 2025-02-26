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

#ifndef MOCK_JSON_PARSER_H__
#define MOCK_JSON_PARSER_H__

#include "mock_json_storer.h"
#include <json/json_parser_interface.h>

namespace bosch {
namespace vrte {
namespace json {

MockJsonStorer *MockJsonParser_storer = nullptr;

class MockJsonParser: public JsonParserInterface {
public:
    MOCK_METHOD2(Parse, JsonError(JsonInputInterface&, uint32_t));
    virtual JsonError parse(JsonInputInterface &input, uint32_t max_caller_deepness) noexcept override
    {
        return Parse(input, max_caller_deepness);
    }
    MOCK_CONST_METHOD3(GetErrorPosition, bool(uint32_t,uint32_t,uint32_t));
    virtual bool get_error_position(uint32_t &pos, uint32_t &line, uint32_t &line_position) const noexcept override
    {
        return GetErrorPosition(pos, line, line_position);
    }
    MOCK_METHOD1(Create, JsonParserBaseItem *(const char));
    virtual JsonParserBaseItem *create(const char first_char) noexcept override {
        return Create(first_char);
    }
    MOCK_METHOD0(AddExtraChar, bool());
    virtual bool add_extra_char() noexcept override { return AddExtraChar(); }
    MOCK_METHOD1(SetOldMemory, bool(void *));
    virtual bool set_old_memory(void *old_memory) noexcept override
    {
        return SetOldMemory(old_memory);
    }
    virtual JsonStorerInterface &get_json_storer() noexcept override
    {
        return *MockJsonParser_storer;
    }
    MOCK_METHOD0(IncrementCallerDeepness, bool());
    virtual bool increment_caller_deepness() noexcept override
    {
        return IncrementCallerDeepness();
    }
    MOCK_METHOD0(DecrementCallerDeepness, bool());
    virtual bool decrement_caller_deepness() noexcept override
    {
        return DecrementCallerDeepness();
    }
    MOCK_METHOD2(GetFirstCharAfterWhiterspace, JsonError(JsonInputInterface &, char &));
    virtual JsonError get_first_char_after_whiterspace(JsonInputInterface &input, char &c) noexcept override
    {
        return GetFirstCharAfterWhiterspace(input, c);
    }
};

}
}
}


#endif

