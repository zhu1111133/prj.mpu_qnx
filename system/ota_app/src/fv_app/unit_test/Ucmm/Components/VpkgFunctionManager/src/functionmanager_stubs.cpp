#include "stub/functionmanager.hpp"
#include "stub/message_vda.hpp"
#include "stub/message_vpm.hpp"

namespace bosch {
namespace bsw {
namespace ucmm {

using swupdate::com::EventId;
using swupdate::com::kNewSeqId;

ARATypes::CampaignStateType FunctionManager::m_curState = ARATypes::CampaignStateType::kIdle;
ARATypes::TransferStateType FunctionManager::m_cur_transfer_state = ARATypes::TransferStateType::kIdle;

void FunctionManager::setCampaignState(ARATypes::CampaignStateType state, const swupdate::com::Event& event) {
    if (m_curState != state) {
        m_curState = state;
        event.sendEvent(kNewSeqId, EventId::EventVdaProvider, std::make_unique<VdaCampaignStateReq>(state));
    }
}

void FunctionManager::setTransferState(ARATypes::TransferStateType state, const swupdate::com::Event& event) {
    if (m_cur_transfer_state != state) {
        m_cur_transfer_state = state;
        event.sendEvent(kNewSeqId, EventId::EventUcmmProvider, std::make_unique<VpmTransferStateReq>(state));
    }
}

}  // namespace ucmm
}  // namespace bsw
}  // namespace bosch
