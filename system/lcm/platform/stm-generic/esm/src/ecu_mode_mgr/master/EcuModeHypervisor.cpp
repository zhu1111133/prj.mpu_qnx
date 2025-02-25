#define STM_LOG_CONTEXT ALL
#include "logging.hpp"
#include "stringutils.hpp"

#include "EcuModeHypervisor.hpp"

#include "inc/msg_router/MessageRouter.h"
#include "global_config.hpp"

#include "inc/messages/UpdatingProvidedSocModeReqMsg.h"

namespace stm
{
namespace ecu
{

EcuModeHypervisor::EcuModeHypervisor(msg_loop::EventHelper &event_helper, IEcuModeUpdateReceiver &receiver)
: _event_helper{event_helper}
, _receiver{receiver}
{
    LOG_DEBUG;

    _soc_modes.fill(SysModeType::Reserved);
}

void EcuModeHypervisor::UpdateProvidedSysMode(uint8_t index, ecu::SysModeType sys_mode) /*PRQA S  4211*/
{
    _event_helper.PostTask(std::bind(&EcuModeHypervisor::updateSysMode, this, index, sys_mode));  /*PRQA S  4126*/
}

void EcuModeHypervisor::updateSysMode(uint8_t index, ecu::SysModeType sys_mode)
{
    LOG_DEBUG << "index: " << static_cast<int32_t>(index)
        << ", sys_mode: " << SysModeType_Enum_To_String(sys_mode);

    if (index > _soc_modes.size()) {
        LOG_ERROR << "index out of range: " << index << ", pls check";
        return;
    }

    _soc_modes[index] = sys_mode;

    if (_isAllEcuModesReceived()) {
        _receiver.EcuModesUpdated();
    }
}

bool EcuModeHypervisor::_isAllEcuModesReceived()
{
    for (auto& soc : _soc_modes) {
        if (soc == SysModeType::Reserved) {
            return false;
        }
    }

    return true;
}

void EcuModeHypervisor::Init() const
{
    LOG_DEBUG;

    _event_helper.Start();
}

void EcuModeHypervisor::Deinit() const
{
    LOG_DEBUG;

    _event_helper.Stop();
}

}  // namespace ecu
}  // namespace stm

