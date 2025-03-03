#ifndef _XML_COMMON_H_
#define _XML_COMMON_H_

#include <cstdint>
#include <string>
#include <map>
#include <vector>

#define UNUSED(x) ((void)x)

namespace prd
{
namespace xml
{

typedef std::map<std::string, std::string> ATTRS;
struct Entities
{
    typedef std::vector<std::string> EntitiesIndex;
    EntitiesIndex index;
    typedef std::map<std::string, std::string> EntitiesMap;
    EntitiesMap map;
};

} // namespace xml
} // namespace prd

#endif
