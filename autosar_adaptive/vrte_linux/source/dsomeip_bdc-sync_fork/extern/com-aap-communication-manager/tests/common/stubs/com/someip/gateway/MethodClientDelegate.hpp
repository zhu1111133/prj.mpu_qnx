/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.

#ifndef COM_SOMEIP_METHOD_CLIENT_DELEGATE_HPP
#define COM_SOMEIP_METHOD_CLIENT_DELEGATE_HPP

namespace com
{
namespace someip
{
inline namespace stub
{
class MethodClientDelegate
{
public:
    template<typename... TArgs>
    MethodClientDelegate(TArgs&&...)
    {
    }

    void deinit()
    {
    }
};

} // namespace stub
} // namespace someip
} // namespace com

#endif
