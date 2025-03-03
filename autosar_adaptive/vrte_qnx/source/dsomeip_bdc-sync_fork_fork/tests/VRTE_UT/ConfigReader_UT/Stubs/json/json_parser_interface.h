#ifndef JSON_PARSER_INTERFACE_H_23849784978432
#define JSON_PARSER_INTERFACE_H_23849784978432

#include "json/json_input_interface.h"
#include "json/json_storer_interface.h"
#include "json/json_types.h"
#include <cstdint>
#include <stddef.h>

namespace bosch
{
namespace vrte
{
namespace json
{

class JsonParserImp;
extern JsonParserImp s_jsonparserImp;

class JsonParserInterface
{
public:
    static JsonParserInterface* create_parser(const size_t, void*, JsonStorerInterface& storer) noexcept
    {
        return reinterpret_cast<JsonParserInterface*>(&s_jsonparserImp);
    }
    virtual ~JsonParserInterface()                                                                  = default;
    virtual JsonError parse(JsonInputInterface& input, const uint32_t max_caller_deepness) noexcept = 0;

    static const char* get_error_text(const JsonError error_code);
};

class JsonParserImp : public JsonParserInterface
{
public:
    virtual ~JsonParserImp(){};
    virtual JsonError parse(JsonInputInterface& input, const uint32_t) noexcept
    {
        if (input.dummy == 1)
        {
            return JsonError::JSON_CALL_ERROR;
        }
        else
        {
            return JsonError::JSON_NO_ERROR;
        }
    }

    static const char* get_error_text(const JsonError)
    {
        return "dummy error.";
    }
};
} // namespace json
} // namespace vrte
} // namespace bosch

#endif