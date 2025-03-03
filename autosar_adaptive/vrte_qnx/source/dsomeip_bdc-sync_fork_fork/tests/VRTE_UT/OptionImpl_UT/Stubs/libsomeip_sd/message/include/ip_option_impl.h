#ifndef SOMEIP_IP_OPTION_IMPL_H
#define SOMEIP_IP_OPTION_IMPL_H


namespace ara
{
namespace com
{
namespace someip
{

class ip_option_impl
{
public:
    ip_option_impl();
    ~ip_option_impl();
    void convert_to_bytes(ara::core::Vector<uint8_t>& p_vector);
};

} // namespace someip
} // namespace com
} // namespace ara
#endif
