/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.

#ifndef COM_SOMEIP_EVENTPUBLISHERDELEGATE_HPP
#define COM_SOMEIP_EVENTPUBLISHERDELEGATE_HPP

namespace com
{
namespace someip
{
inline namespace stub
{
class EventPublisherDelegate
{
public:
    template<typename... TArgs>
    EventPublisherDelegate(TArgs&&...)
    {
    }

    void deinit()
    {
    }

    uint16_t getDataID() const
    {
        return 0;
    }

    uint16_t getFreshnessID() const
    {
        return 0;
    }

    template<typename... TArgs>
    void overrideStatus(TArgs&&...)
    {
    }
};

} // namespace stub
} // namespace someip
} // namespace com

#endif // COM_SOMEIP_EVENTPUBLISHERDELEGATE_HPP
