#ifndef SOMEIP_OPTION_IMPL_H
#define SOMEIP_OPTION_IMPL_H

namespace ara
{
namespace com
{
namespace someip
{
class option_impl
{
public:
    option_impl()
    {
    }

    ~option_impl()
    {
    }

    void set_length(uint16_t length)
    {
        m_length = length;
    }

    void set_discardable_flag(bool enabled)
    {
        m_enabled = enabled;
    }

    void set_type(option_type type)
    {
        m_type = type;
    }

    option_type get_type() const
    {
        return m_type;
    }
    bool get_discardable_flag() const
    {
        return m_enabled;
    }

    uint16_t get_length() const
    {
        return m_enabled;
    }

private:
    option_type m_type;
    bool m_enabled;

protected:
    uint16_t m_length;
};

} // namespace someip
} // namespace com
} // namespace ara
#endif
