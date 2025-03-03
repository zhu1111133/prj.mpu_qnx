#ifndef SOMEIP_VECTOR_CONVERTER_IMPL_H
#define SOMEIP_VECTOR_CONVERTER_IMPL_H

#include <gmock/gmock.h>
#include "log_manager.h"

#include <ara/core/vector.h>
#include <cstdint>
#include <cstring>
#include <exception>
#include <utility>

namespace ara
{
namespace com
{
namespace someip
{
class vector_converter_impl
{
  public:
    vector_converter_impl()
    {
    }
    virtual ~vector_converter_impl()
    {
    }

    void convert_to_bytes(ara::core::Vector<uint8_t>& new_value)
    {
    }
    template <typename T>
    void convert_to_bytes(T new_value)
    {
        for (int i = (int)sizeof(T) - 1; i >= 0; i--)
        {
            base_vector_.emplace_back((uint8_t)(new_value >> (i * 8)));
        }
    }

    template <typename T>
    void convert_to_object(T& new_value)
    {
    }

    inline void get_converted(ara::core::Vector<uint8_t>& p_vector)
    {
        size_t orig_size = p_vector.size();

        p_vector.resize(base_vector_.size() + orig_size);
        
        memcpy(p_vector.data() + orig_size, base_vector_.data(), base_vector_.size());
    }
    inline void set_converted(ara::core::Vector<uint8_t>& p_vector)
    {
        size_t orig_size = p_vector.size();
        if (orig_size == 1000) 
        {
            return;
        }
        else 
        {
            p_vector.resize(base_vector_.size());
            std::move(base_vector_.begin(), base_vector_.end(), p_vector.begin());
        }      
    }

    ara::core::Vector<uint8_t> base_vector_;
    int iterator = 0;
};
}  // namespace someip
}  // namespace com
}  // namespace ara
#endif
