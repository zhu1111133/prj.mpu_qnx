/// @copyright 2024 Robert Bosch GmbH. All rights reserved.

#ifndef TESTS_COMMON_ENDIAN_HPP
#define TESTS_COMMON_ENDIAN_HPP

#include <cstddef>


namespace tests
{

template <class T, std::enable_if_t<std::is_integral<T>::value, bool> = true>
void* store_le(void *dst_buf, T value) noexcept
{
    auto *buffer = reinterpret_cast<unsigned char*>(dst_buf);
    for (std::size_t i = 0; i < sizeof(T); ++i)
    {
        buffer[i] = static_cast<unsigned char>((value >> (i * 8)) & 0xFF);
    }
    return buffer + sizeof(T);
}

}  // namespace tests

#endif  // TESTS_COMMON_ENDIAN_HPP
