#ifndef SOMEIP_SERVICE_ENTRY_IMPL_H
#define SOMEIP_SERVICE_ENTRY_IMPL_H

#include "entry_impl.h"
#include "primitive_types.h"

namespace ara
{
namespace com
{
namespace someip
{
class service_entry_impl : public entry_impl
{
public:
    service_entry_impl();
    service_entry_impl(uint8_t stream[], int size);
    ~service_entry_impl() override;

    void set_minor_version(minor_version_t minor_v);
    minor_version_t get_minor_version() const;

    void convert_to_bytes(ara::core::Vector<uint8_t>& p_vector) override;

    // byte vector accessors
    void vector_set_service_entry(vector_converter_impl& entry_byte_vector) const;
    void vector_get_service_entry(vector_converter_impl& entry_byte_vector);

private:
    uint8_t m_data;
    int m_size;
    minor_version_t m_minor_version;
};
} // namespace someip
} // namespace com
} // namespace ara
#endif
