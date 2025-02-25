#define STM_LOG_CONTEXT ALL
#include "logging.hpp"

#include "SysModeHost.hpp"
#include "inc/msg_router/MessageRouter.h"
#include "inc/Messages.h"
#include "processconfig.hpp" /*PRQA S 1060*/


namespace stm
{
namespace mcu
{
SysModeHost::SysModeHost(McuProxy &mcu_proxy, persistency::CIPersistencyHandler &persist_sysmode)
: _mcu_proxy{mcu_proxy}
, _persist_sysmode{persist_sysmode}
{

}

void SysModeHost::Init()
{
    std::string str_sys_mode;
    bool result = readSysModeFromPersist(str_sys_mode);
    if (result == false) {
        LOG_WARN << "Read sysmode faliled, use Normal instead";
        str_sys_mode = "On";
    }

    stm::ecu::SysModeType sys_mode{stm::ecu::SysModeType::Reserved};
    bool ret = stm::ecu::SysModeType_String_To_Enum(str_sys_mode, sys_mode);
    if (ret == false) {
        sys_mode = stm::ecu::SysModeType::On;
    }
    _sys_mode = _saved_sys_mode = sys_mode;
}

bool SysModeHost::storeSysMode(ecu::SysModeType sys_mode)
{
    auto valid = ecu::SysModeType_Is_Valid(Enum2Int(sys_mode));
    if (not valid) {
        LOG_ERROR << "sys_mode is illegal, pls check";
        return false;
    }

    std::string str_sys_mode = SysModeType_Enum_To_String(sys_mode);
    LOG_DEBUG << "set str_sys_mode: " << str_sys_mode;

    bool ret{false};

    if (true == _persist_sysmode.WriteToFile(PER_KEY_SYSMODE, str_sys_mode)) {
        LOG_INFO << "write persis sys_mode value: " << str_sys_mode;

        if(_persist_sysmode.Flush()) {
            LOG_INFO << "flush sys_mode persist: success";
            ret = true;
        } else {
            LOG_ERROR << "flush sys_mode persist: failed";
        }
    } else {
        LOG_ERROR << "write sys_mode persist: failed";
    }

    _saved_sys_mode = sys_mode;
    return ret;
}

void SysModeHost::SetSysMode(ecu::SysModeType sys_mode)
{
    std::ignore = storeSysMode(sys_mode);

    // if hot switch
    if (_sys_mode == ecu::SysModeType::CF && sys_mode == ecu::SysModeType::On) {
        _sys_mode = sys_mode;
        _mcu_proxy.IPC_receiveHotSwitchedSysMode(sys_mode);
    }
}

bool SysModeHost::readSysModeFromPersist(std::string &sys_mode)
{
    bool ret{false};

    if (true == _persist_sysmode.ReadFromFile(stm::PER_KEY_SYSMODE, sys_mode)) {
        LOG_INFO << "read from persist value:" << sys_mode;
        ret = true;
    } else {
        LOG_ERROR << "read from persist failed!";
    }

    return ret;
}

}  // namespace mcu
}  // namespace stm
