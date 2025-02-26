#ifndef SOMEIPSD_MESSAGE_SD_IMPL_H
#define SOMEIPSD_MESSAGE_SD_IMPL_H

#include "ara/core/vector.h"
#include "defines.h"
#include "entry_impl.h"
#include "log_manager.h"
#include "option_impl.h"
#include "someip_utility.h"

namespace ara
{
namespace com
{
namespace someip
{
using option_ptr_t = std::shared_ptr<option_impl>;
using entry_ptr_t  = std::shared_ptr<entry_impl>;
using option_arr_t = ara::core::Vector<option_ptr_t>;

class message_sd_impl : public std::enable_shared_from_this<message_sd_impl>
{
public:
    message_sd_impl();
    virtual ~message_sd_impl();

    void set_reboot_flag(bool enabled);
    void set_unicast_flag(bool enabled);
    void set_length_of_entries(uint32_t entries_length);
    void set_length_of_options(uint32_t options_length);
    bool get_reboot_flag();
    bool get_unicast_flag();
    uint32_t get_length_of_entries();
    uint32_t get_length_of_options();

private:
    bool m_reboot_enabled;
    bool m_unicast_enabled;
    uint32_t m_length_of_entries;
    uint32_t m_length_of_options;

    ara::core::Vector<entry_ptr_t> entries;
    ara::core::Vector<option_ptr_t> options;
};

} // namespace someip
} // namespace com
} // namespace ara

#endif // SOMEIPSD_MESSAGE_SD_IMPL_H
