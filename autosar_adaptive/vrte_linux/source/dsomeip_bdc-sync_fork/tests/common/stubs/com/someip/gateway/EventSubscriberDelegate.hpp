/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.

#ifndef COM_SOMEIP_EVENTSUBSCRIBERDELEGATE_HPP
#define COM_SOMEIP_EVENTSUBSCRIBERDELEGATE_HPP

namespace com
{
namespace someip
{
inline namespace stub
{
class EventSubscriberDelegate
{
public:
    template<typename... TArgs>
    EventSubscriberDelegate(TArgs&&...)
    {
    }

    void deinit()
    {
    }
};

} // namespace stub
} // namespace someip
} // namespace com

#endif // COM_SOMEIP_EVENTSUBSCRIBERDELEGATE_HPP
