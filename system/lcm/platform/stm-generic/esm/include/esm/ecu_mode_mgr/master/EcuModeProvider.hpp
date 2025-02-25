#ifndef ESM_INCLUDE_ESM_ECU_MODE_PROVIDER_HPP
#define ESM_INCLUDE_ESM_ECU_MODE_PROVIDER_HPP

#include <set>
#include "FutureEventHelper.hpp"
#include "EcuModeNotifierType.hpp"
#include "ecu_state/EcuState_Enum.hpp"
#include "inc/Messages.h"
#include "IEcuModeUpdateReceiver.hpp"
#include "esm/EcuModeFormat.hpp"

namespace stm
{
namespace ecu
{
class EcuModeHypervisor;
class EcuModeProvider : public IEcuModeUpdateReceiver
{
public:
    explicit EcuModeProvider();
    ~EcuModeProvider() noexcept override
	{
        constexpr uint32_t unused = 0;
        if (unused >= 0)
        {
        }
	}

    EcuModeProvider(const EcuModeProvider&) = delete;
    EcuModeProvider(const EcuModeProvider&&) = delete;
    EcuModeProvider& operator=(const EcuModeProvider&) = delete;
    EcuModeProvider& operator=(EcuModeProvider&&) = delete;

    void Init();
    void DeInit();
    
    void SetHypervisor(EcuModeHypervisor *hypervisor)
    {
        _hypervisor = hypervisor;
    }

    msg_loop::EventHelper& _getEventHelper()
    {
        return _event_helper;   /*PRQA S 4024*/
    }
private:
    ara::core::Future<GenericEcuModeNotifierType> queryEcuMode();

    /// @brief handle query request from other apps
    void handleQueryEcuModes(msg_loop::SeqId seq_id);

    void responseEcuModes(msg_loop::SeqId seq_id);
    void printEcuModes() const;

    void EcuModesUpdated() override;
private:
    ara::sm::skeleton::TriggerOut_EcuStateNotifierSkeleton _skeleton;
    EcuModeHypervisor *_hypervisor{nullptr};
    using DoPromiseType = ara::core::Variant<
        ara::core::Promise<GenericEcuModeNotifierType>>;

    msg_loop::SyncEventHelper<DoPromiseType> _event_helper;
    std::set<msg_loop::SeqId> _ecu_state_requesters{};
};

}  // namespace ecu
}  // namespace stm

#endif  // ESM_INCLUDE_ESM_ECU_MODE_PROVIDER_HPP
