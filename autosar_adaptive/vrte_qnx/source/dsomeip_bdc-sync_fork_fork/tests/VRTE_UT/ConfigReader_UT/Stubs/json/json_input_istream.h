#ifndef JSON_INPUT_ISTREAM_H_23849784978432
#define JSON_INPUT_ISTREAM_H_23849784978432

#include "json/json_input_interface.h"
#include <istream>

namespace bosch
{
namespace vrte
{
namespace json
{

class JsonInputIStream final : public JsonInputInterface
{
public:
    JsonInputIStream(std::istream& f_istream)
    {
        if (f_istream.getOpenState() == 3)
        {
            dummy = 1;
        }
    }
};

} // namespace json
} // namespace vrte
} // namespace bosch

#endif