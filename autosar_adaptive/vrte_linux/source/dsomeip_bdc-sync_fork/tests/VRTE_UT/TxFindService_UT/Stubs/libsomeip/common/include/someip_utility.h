#ifndef SOMEIP_IP_UTILITY_H
#define SOMEIP_IP_UTILITY_H

namespace ara
{
namespace com
{
namespace someip
{
class someip_utility
{
public:
    static uint32_t get_random_num(uint32_t min, uint32_t max)
    {
        uint32_t distribute_seed(5);
        return distribute_seed;
    }
};

} // namespace someip
} // namespace com
} // namespace ara

#endif // SOMEIP_IP_UTILITY_H
