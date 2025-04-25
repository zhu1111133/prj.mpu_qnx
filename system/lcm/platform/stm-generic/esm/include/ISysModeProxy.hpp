#ifndef MCU_PROXY_INLCUDE_ISYSMODE_CHANGED_FROM_HOST_NOTIFIER_HPP
#define MCU_PROXY_INLCUDE_ISYSMODE_CHANGED_FROM_HOST_NOTIFIER_HPP
#include "ecu_state/EcuState_Enum.hpp"

namespace stm
{
namespace ecu
{
class ISysModeProxy
{
public:
    virtual void setProxySysMode(uint8_t f_proxy_id, ecu::SysModeType f_sys_mode) = 0;
    virtual void getProxySysMode(uint8_t f_proxy_id) = 0;

    virtual ~ISysModeProxy() noexcept = default;
};

}  // namespace mcu
}  // namespace stm


#endif // MCU_PROXY_INLCUDE_ISYSMODE_CHANGED_FROM_HOST_NOTIFIER_HPP
