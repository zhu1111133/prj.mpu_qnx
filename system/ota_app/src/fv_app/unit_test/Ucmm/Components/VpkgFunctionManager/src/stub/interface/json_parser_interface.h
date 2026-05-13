#ifndef UCMM_VPKGFUNCTIONMANAGER_JSON_PARSER_INTERFACE_STUB_H
#define UCMM_VPKGFUNCTIONMANAGER_JSON_PARSER_INTERFACE_STUB_H

#include <memory>
#include "typesdefine.hpp"
#include "interface/json_storer_interface.h"
#include "interface/json_input_istream.h"
#include "configstorer.hpp"

namespace bosch
{
namespace bsw
{
namespace swupdate
{
namespace json
{
inline JsonError& jsonParseResultStorage()
{
    static JsonError value = JSON_NO_ERROR;
    return value;
}

static JsonError& g_jsonParseResult = jsonParseResultStorage();

class JsonParserInterface
{
public:
    virtual ~JsonParserInterface() = default;
    virtual JsonError parse(JsonInputIStream&, std::uint32_t) = 0;
    virtual bool get_error_position(std::uint32_t& pos, std::uint32_t& line, std::uint32_t& linepos)
    {
        pos = 0U;
        line = 0U;
        linepos = 0U;
        return true;
    }

    static std::unique_ptr<JsonParserInterface> create_parser(std::size_t, char*, JsonStorerInterface&);
    static const char* get_error_text(JsonError)
    {
        return "stub-json-error";
    }
};

class StubJsonParser final : public JsonParserInterface
{
public:
    JsonError parse(JsonInputIStream&, std::uint32_t) override
    {
        if (g_jsonParseResult == JSON_NO_ERROR) {
            auto config = bosch::bsw::ucmm::mnf_parser::ConfigStorer::get_instance();
            if (config->get_vehicle_rollout_step().empty()) {
                config->PushBackVehicleRolloutStepObj();
            }
        }
        return g_jsonParseResult;
    }
};

inline bool& g_createParserResult()
{
    static bool value = true;
    return value;
}

inline std::unique_ptr<JsonParserInterface> JsonParserInterface::create_parser(std::size_t, char*, JsonStorerInterface&)
{
    if (!g_createParserResult()) {
        return nullptr;
    }
    return std::make_unique<StubJsonParser>();
}

}  // namespace json
}  // namespace swupdate
}  // namespace bsw
}  // namespace bosch

#endif
