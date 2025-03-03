#include "sys/time.h"

int mock_timekday = 0;
int settimeofday(const struct timeval *tv, const struct timezone *tz)
{
    if (mock_timekday == 0)
    {
        return 0;
    }
    return -1;
}