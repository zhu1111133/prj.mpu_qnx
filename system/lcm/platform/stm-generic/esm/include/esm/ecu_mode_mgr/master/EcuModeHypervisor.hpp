#ifndef ESM_INCLUDE_ESM_ECU_MODE_HYPERVISOR_HPP
#define ESM_INCLUDE_ESM_ECU_MODE_HYPERVISOR_HPP

#include <array>
#include <set>
#include "EventHelper.hpp"
#include "ecu_state/EcuState_Enum.hpp"
#include "inc/Messages.h"
#include "IEcuModeUpdateReceiver.hpp"


namespace stm
{
namespace ecu
{
using SocSet = std::array<SysModeType, ECU_NUM>;

class EcuModeHypervisor
{
public:
    explicit EcuModeHypervisor(msg_loop::EventHelper &event_helper, IEcuModeUpdateReceiver &receiver);
    EcuModeHypervisor(const EcuModeHypervisor&) = delete;
    EcuModeHypervisor(const EcuModeHypervisor&&) = delete;
    EcuModeHypervisor& operator=(const EcuModeHypervisor&) = delete;
    EcuModeHypervisor& operator=(EcuModeHypervisor&&) = delete;

    void Init() const;
    void Deinit() const;
    virtual ~EcuModeHypervisor() noexcept = default;

    /// @brief update sys mode which is used to answer sys mode query
    /// @param index 
    /// @param sys_mode 
    /// @param mcu_mode 
    void UpdateProvidedSysMode(uint8_t index, ecu::SysModeType sys_mode);

    bool _isAllEcuModesReceived();

    const SocSet& _getSocModes() const
    {
        return _soc_modes;
    }
private:

    /// @brief receive the mode of the index ecu
    void updateSysMode(uint8_t index, ecu::SysModeType sys_mode);

private:
    msg_loop::EventHelper &_event_helper;
    IEcuModeUpdateReceiver &_receiver;
    std::array<SysModeType, ECU_NUM> _soc_modes{};
};

}  // namespace ecu
}  // namespace stm

#endif  // ESM_INCLUDE_ESM_ECU_MODE_HYPERVISOR_HPP
