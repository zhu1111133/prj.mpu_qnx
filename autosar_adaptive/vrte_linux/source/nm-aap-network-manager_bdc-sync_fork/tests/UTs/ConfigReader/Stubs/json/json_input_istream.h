#ifndef JSON_INPUT_ISTREAM_H_23849784978432
#define JSON_INPUT_ISTREAM_H_23849784978432

#include <istream>

#include "json/json_input_interface.h"

namespace bosch
{
namespace vrte
{
namespace json
{

class JsonInputIStream final : public JsonInputInterface
{
public:
    JsonInputIStream(std::istreamNM& istream)
    {
        dummy = istream.getOpenState();
    }
};

} // namespace json
} // namespace vrte
} // namespace bosch

#endif