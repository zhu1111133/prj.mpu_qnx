/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.

#ifndef COM_SOMEIP_METHODSERVER_FIREFORGET_DELEGATE_HPP
#define COM_SOMEIP_METHODSERVER_FIREFORGET_DELEGATE_HPP

namespace com
{
namespace someip
{
inline namespace stub
{
class MethodServerFireForgetDelegate
{
public:
    template<typename... TArgs>
    MethodServerFireForgetDelegate(TArgs&&...)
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

#endif // COM_SOMEIP_METHODSERVER_FIREFORGET_DELEGATE_HPP
