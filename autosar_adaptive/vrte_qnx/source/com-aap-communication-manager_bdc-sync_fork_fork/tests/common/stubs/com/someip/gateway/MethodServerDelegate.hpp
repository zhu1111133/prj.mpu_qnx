/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.

#ifndef COM_SOMEIP_METHODSERVERDELEGATE_HPP
#define COM_SOMEIP_METHODSERVERDELEGATE_HPP

namespace com
{
namespace someip
{
inline namespace stub
{
class MethodServerDelegate
{
public:
    template<typename... TArgs>
    MethodServerDelegate(TArgs&&...)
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

#endif // COM_SOMEIP_METHODSERVERDELEGATE_HPP
