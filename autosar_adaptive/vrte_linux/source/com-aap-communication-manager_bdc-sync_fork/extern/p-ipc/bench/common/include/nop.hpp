#ifndef BENCH_COMMON_NOP_HPP
#define BENCH_COMMON_NOP_HPP

#include <cstddef>

#define NOP() asm volatile("nop");
#define NOP_10() NOP() NOP() NOP() NOP() NOP() NOP() NOP() NOP() NOP() NOP()
#define NOP_50() NOP_10() NOP_10() NOP_10() NOP_10() NOP_10()

// compile time recursion
template<int N>
inline void nop()
{
    nop<N - 1>();
    asm volatile("nop");
}
template<>
inline void nop<0>()
{
}

// Version with for loop
inline void nop(size_t n)
{
    for (size_t i = 0; i < n; i++)
    {
        asm volatile("nop");
    }
}

#endif // BENCH_COMMON_NOP_HPP