#ifndef UCMM_PROVIDER_MESSAGE_VSM_STUB_HPP
#define UCMM_PROVIDER_MESSAGE_VSM_STUB_HPP

#include "typesdefine.hpp"
#include "ara/ara_ucm_ucmm_includes.h"

namespace bosch
{
namespace bsw
{
namespace ucmm
{

class VsmSafetyStateReq : public swupdate::com::Message
{
public:
    explicit VsmSafetyStateReq(const ara::ucm::vpkgmgr::SafetyStatesVectorType& s = {})
        : Message(swupdate::com::MsgType::kPrcReq, swupdate::com::MsgId::kVsmSafetyState)
        , m_states(s)
    {
    }

    ara::ucm::vpkgmgr::SafetyStatesVectorType getSafetyStates() const { return m_states; }

private:
    ara::ucm::vpkgmgr::SafetyStatesVectorType m_states{};
};

}  // namespace ucmm
}  // namespace bsw
}  // namespace bosch

#endif
