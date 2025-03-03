#ifndef MCU_PROXY_INCLUDE_SYS_MODE_HOST_HPP
#define MCU_PROXY_INCLUDE_SYS_MODE_HOST_HPP

#include "ecu_state/EcuState_Enum.hpp"
#include "McuProxy.hpp"
#include "persistency/ipersistencyhandler.hpp"

namespace stm
{
namespace mcu
{

class SysModeHost
{
public:
    explicit SysModeHost(McuProxy &mcu_proxy, persistency::CIPersistencyHandler &persist_sysmode);
    ~SysModeHost() noexcept
    {
        constexpr uint32_t unused = 0;
        static_cast<void>(unused);
    }

    void Init();

    void SetSysMode(ecu::SysModeType sys_mode);

    ecu::SysModeType GetSysMode() const
    {
        return _sys_mode;
    }

    ecu::SysModeType GetSavedSysMode() const
    {
        return _saved_sys_mode;
    }

    SysModeHost(const SysModeHost&) = delete;
    SysModeHost(SysModeHost&& that) = delete;
    SysModeHost& operator=(const SysModeHost& that) = delete;
    SysModeHost& operator=(SysModeHost&&) = delete;

private:
    bool readSysModeFromPersist(std::string &sys_mode);
    bool storeSysMode(ecu::SysModeType sys_mode);

private:
    McuProxy &_mcu_proxy;
    ecu::SysModeType _sys_mode{ecu::SysModeType::Reserved};
    ecu::SysModeType _saved_sys_mode{ecu::SysModeType::Reserved};
    persistency::CIPersistencyHandler &_persist_sysmode;

};

}  // namespace mcu
}  // namespace stm

#endif  // MCU_PROXY_INCLUDE_SYS_MODE_HOST_HPP
