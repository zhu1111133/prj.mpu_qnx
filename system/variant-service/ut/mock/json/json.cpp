// Copyright 2007-2010 Baptiste Lepilleur
// Distributed under MIT license, or public domain if desired and
// recognized in your jurisdiction.
// See file LICENSE for detail or copy at http://jsoncpp.sourceforge.net/LICENSE

#include "json/json.h"
#include <iostream>
#include <cstring>

int mock_reader_parse = 0;
int mock_is_null = 0;
int mock_as_String_delete = 0;
int mock_as_String_get = 0;
int mock_as_String_add = 0;
int mock_is_Object = 1;
int mock_is_Array = 1;
int mock_is_String = 1;
int mock_count = 0;
int mock_count_1 = 0;
int flag_response = 0;
int flag_cmd = 0;

namespace Json
{

Value& Value::operator[](const char* key)
{
    if(mock_count == 1 && strcmp(key,"response") == 0 ) flag_response =true;
    else flag_response = false;

    if(mock_count == 2 && strcmp(key,"cmd") == 0 ) flag_cmd = true;
    else flag_cmd = false;

    if (mock_count_1 > 0)
    {
        ++mock_count_1;
    }

    return *this;
}

Value& Value::append(const Value& value)
{
    return *this;
}

Value& Value::append(const char* str)
{
    m_str = str;
    return *this;
}

Value& Value::operator=(Value other)
{
    this->m_str = other.m_str;
    return *this;
}

Value& Value::operator=(const char* str)
{
    m_str = str;
    return *this;
}

const Value& Value::operator[](int index) const
{
    return *this;
}
Value& Value::operator[](const std::string& key)
{
    return *this;
}
bool Value::isNull() const
{
    if(mock_is_null || flag_response || flag_cmd) return true;
    return false;
}

std::string Value::asString() const
{
    if(mock_as_String_delete) return "delete";
    if(mock_as_String_get) return "get";
    if(mock_as_String_add) return "add";
    return "other";
}

bool Value::isObject() const
{
    if(mock_is_Object) return true;
    return false;
}
bool Value::isArray() const
{
    if(mock_is_Array) return true;
    return false;
}
bool Value::isString() const
{
    if(mock_is_String) return true;

    return false;
}

std::vector<std::string> Value::getMemberNames() const
{
    std::vector<std::string> vectorMem;
    vectorMem.push_back("key1");
    vectorMem.push_back("key2");

    return vectorMem;
}


Value& Value::begin()
{
    return *this;
}

Value& Value::end()
{
    return *this;
}

bool Value::operator!=(const Value& other) const
{
    if (mock_count_1 == 6)
    {
        mock_count_1++;
        return true;
    }

    return this->m_str != other.m_str;
}

Value& Value::operator++() {
    return *this;
}

Value& Value::operator*() {
    return *this;
}

bool Reader::parse(const std::string& document, Value& root, bool collectComments)
{
    if (mock_reader_parse == 1)
    {
        return false;
    }
    if (mock_reader_parse == 2)
    {
        throw LogicError();
        return false;
    }

    return true;
}

std::string writeString(StreamWriter::Factory const& factory, Value const& root)
{
    return "hello";
}

std::string writeString(StreamWriterBuilder const& builder, Value const& root)
{
    return "hello";
}
}    // namespace Json