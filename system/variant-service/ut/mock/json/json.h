// Copyright 2007-2010 Baptiste Lepilleur
// Distributed under MIT license, or public domain if desired and
// recognized in your jurisdiction.
// See file LICENSE for detail or copy at http://jsoncpp.sourceforge.net/LICENSE

#ifndef JSON_JSON_H_INCLUDED
#define JSON_JSON_H_INCLUDED

#include <string>
#include <vector>
#include <exception>
#include <iostream>

extern int mock_reader_parse;
extern int mock_is_null;
extern int mock_as_String_delete;
extern int mock_as_String_get;
extern int mock_as_String_add;
extern int mock_is_Object;
extern int mock_is_Array;
extern int mock_is_String;
extern int mock_count;
extern int mock_count_1;

namespace Json
{

class Value
{
    Value &operator[](const char *key);

    Value &append(const Value &value);

    Value &append(const char *str);

    Value &operator=(Value other);

    Value &operator=(const char *str);
    const Value &operator[](int index) const;
    Value &operator[](const std::string &key);
    bool isNull() const;

    std::string asString() const;

    bool isObject() const;
    bool isArray() const;
    bool isString() const;

    std::vector<std::string> getMemberNames() const;

    Value &begin();
    Value &end();

    bool operator!=(const Value &other) const;

    Value &operator++();

    Value &operator*();

    std::string m_str;
    std::vector<std::string> m_strvec;
};

class StreamWriterBuilder
{
};

class LogicError
{
};

class StreamWriter
{
public:
class Factory
{
};
};

class Reader
{
    bool parse(const std::string &document, Value &root, bool collectComments = true);
};

std::string writeString(StreamWriter::Factory const &factory, Value const &root);

std::string writeString(StreamWriterBuilder const &builder, Value const &root);

}    // namespace Json

#endif // JSON_JSON_H_INCLUDED
