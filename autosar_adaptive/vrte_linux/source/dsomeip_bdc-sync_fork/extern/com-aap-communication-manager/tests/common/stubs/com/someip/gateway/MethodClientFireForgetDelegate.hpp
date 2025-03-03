/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.

#ifndef COM_SOMEIP_METHOD_CLIENT_FIREFORGET_DELEGATE_HPP
#define COM_SOMEIP_METHOD_CLIENT_FIREFORGET_DELEGATE_HPP

namespace com
{
namespace someip
{
inline namespace stub
{
class MethodClientFireForgetDelegate
{
public:
    template<typename... TArgs>
    MethodClientFireForgetDelegate(TArgs&&...)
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
