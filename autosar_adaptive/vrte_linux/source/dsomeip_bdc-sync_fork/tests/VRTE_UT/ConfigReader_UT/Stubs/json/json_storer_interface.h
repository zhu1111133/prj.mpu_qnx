#ifndef JSON_STORER_INTERFACE_H_23849784978432
#define JSON_STORER_INTERFACE_H_23849784978432

#include <cstdint>

namespace bosch
{
namespace vrte
{
namespace json
{

class JsonStorerInterface
{
public:
    virtual ~JsonStorerInterface()
    {
    }
    int32_t dummy;
};

} // namespace json
} // namespace vrte
} // namespace bosch

#endif