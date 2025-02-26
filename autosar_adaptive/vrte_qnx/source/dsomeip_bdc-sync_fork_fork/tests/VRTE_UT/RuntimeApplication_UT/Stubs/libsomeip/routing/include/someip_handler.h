#ifndef SOMEIP_SOMEIP_HANDLER_H
#define SOMEIP_SOMEIP_HANDLER_H

#include "primitive_types.h"

#include <ara/core/string.h>
#include <memory>

namespace ara
{
namespace com
{
namespace someip
{

class someip_handler : public std::enable_shared_from_this<someip_handler>
{
public:
    someip_handler();
    ~someip_handler();
};

} // namespace someip
} // namespace com
} // namespace ara

#endif
