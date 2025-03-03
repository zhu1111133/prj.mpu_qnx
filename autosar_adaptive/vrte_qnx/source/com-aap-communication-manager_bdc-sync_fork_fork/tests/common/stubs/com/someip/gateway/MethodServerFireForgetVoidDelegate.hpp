/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.

#ifndef COM_SOMEIP_METHODSERVERFIREFORGETVOIDDELEGATE_HPP
#define COM_SOMEIP_METHODSERVERFIREFORGETVOIDDELEGATE_HPP

#include "Runtime.hpp"
#include "pipc/rpc/ServerFireAndForget.hpp"
#include "someip/logger/someip_log.hpp"

namespace com
{
namespace someip
{
inline namespace stub
{
class MethodServerFireForgetVoidDelegate
{
public:
    template<typename... TArgs>
    MethodServerFireForgetVoidDelegate(TArgs&&...)
    {
    }

    void deinit()
    {
    }

    void startOffer()
    {
    }

    void stopOffer()
    {
    }
};

} // namespace stub
} // namespace someip
} // namespace com

#endif // COM_SOMEIP_METHODSERVERFIREFORGETVOIDDELEGATE_HPP
