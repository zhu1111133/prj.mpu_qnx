#include <cstdint>
#include "../include/variant.h"

bool variant::func_mcdc(std::int32_t f_a, std::int32_t f_b, std::int32_t f_c, std::int32_t f_d)
{
    const std::int32_t demo_threshold = 10;
    if ( ((f_a == demo_threshold) || (f_b > demo_threshold)) && ((f_c < demo_threshold) || (f_d == demo_threshold)) )
    {
        return true;
    }
    else
    {
        return false;
    }
}
