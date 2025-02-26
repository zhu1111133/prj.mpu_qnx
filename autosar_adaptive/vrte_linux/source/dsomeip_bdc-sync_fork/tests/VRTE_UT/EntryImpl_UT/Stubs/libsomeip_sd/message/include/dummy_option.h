#ifndef SOMEIP_DUMMY_OPTION_H
#define SOMEIP_DUMMY_OPTION_H

#include "option_impl.h"

namespace ara
{
namespace com
{
namespace someip
{
class dummy_option : public option_impl
{
public:
    dummy_option();
    ~dummy_option();

    void convert_to_bytes(ara::core::Vector<uint8_t>& p_vector);
};
} // namespace someip
} // namespace com
} // namespace ara
#endif