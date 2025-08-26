/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.

#ifndef COM_SOMEIP_METHODCLIENTFIREFORGETVOIDDELEGATE_HPP
#define COM_SOMEIP_METHODCLIENTFIREFORGETVOIDDELEGATE_HPP

#include "Runtime.hpp"
#include "Types.hpp"
#include "pipc/rpc/ClientFireAndForget.hpp"
#include "pipc/sd/Runtime.hpp"
#include "someip/logger/someip_log.hpp"

namespace com
{
namespace someip
{
inline namespace stub
{
class MethodClientFireForgetVoidDelegate
{
public:
    template<typename... TArgs>
    MethodClientFireForgetVoidDelegate(TArgs&&...)
    {
    }

    void deinit()
    {
    }
};

} // namespace stub
} // namespace someip
} // namespace com

#endif // COM_SOMEIP_METHODCLIENTFIREFORGETVOIDDELEGATE_HPP
