#ifndef JSON_INPUT_INTERFACE_H_23849784978432
#define JSON_INPUT_INTERFACE_H_23849784978432

#include <cstdint>

namespace bosch
{
namespace vrte
{
namespace json
{

class JsonInputInterface
{
public:
    JsonInputInterface() : dummy(0)
    {
    }
    virtual ~JsonInputInterface() = default;
    int32_t dummy;
};

} // namespace json
} // namespace vrte
} // namespace bosch

#endif