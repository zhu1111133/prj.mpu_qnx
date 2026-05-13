#ifndef UCMM_VPKGFUNCTIONMANAGER_MESSAGE_VDA_STUB_HPP
#define UCMM_VPKGFUNCTIONMANAGER_MESSAGE_VDA_STUB_HPP

#include "aratypes.hpp"

namespace bosch
{
namespace bsw
{
namespace ucmm
{

class VdaDriverApprovalReq : public swupdate::com::Message
{
public:
    VdaDriverApprovalReq(bool approved = false, ARATypes::SafetyStatesVectorType states = {})
        : Message(swupdate::com::MsgId::kVdaDriverApproval)
        , m_approved(approved)
        , m_states(std::move(states))
    {
    }

    bool GetApprovalStatus() const { return m_approved; }
    ARATypes::SafetyStatesVectorType getSafetyStates() const { return m_states; }

private:
    bool m_approved{false};
    ARATypes::SafetyStatesVectorType m_states{};
};

class VdaDriverApprovalRes : public swupdate::com::Message
{
public:
    VdaDriverApprovalRes()
        : Message(swupdate::com::MsgType::kPrcRes, swupdate::com::MsgId::kVdaDriverApproval)
    {
    }
};

class VdaGetSwProcessProgressReq : public swupdate::com::Message
{
public:
    VdaGetSwProcessProgressReq()
        : Message(swupdate::com::MsgId::kVdaGetSwProcessProgress)
    {
    }
};

class VdaGetSwProcessProgressRes : public swupdate::com::Message
{
public:
    explicit VdaGetSwProcessProgressRes(UInt8)
        : Message(swupdate::com::MsgType::kPrcRes, swupdate::com::MsgId::kVdaGetSwProcessProgress)
    {
    }
};

class VdaCampaignStateReq : public swupdate::com::Message
{
public:
    explicit VdaCampaignStateReq(ARATypes::CampaignStateType state)
        : Message(swupdate::com::MsgId::kVdaCampaignState)
        , m_state(state)
    {
    }

private:
    ARATypes::CampaignStateType m_state{ARATypes::CampaignStateType::kIdle};
};

class VdaApprovalRequiredReq : public swupdate::com::Message
{
public:
    explicit VdaApprovalRequiredReq(bool required)
        : Message(swupdate::com::MsgId::kVdaApprovalRequired)
        , m_required(required)
    {
    }

private:
    bool m_required{false};
};

class VdaSafetyConditionsReq : public swupdate::com::Message
{
public:
    explicit VdaSafetyConditionsReq(ARATypes::SafetyConditionsVectorType conditions)
        : Message(swupdate::com::MsgId::kVdaSafetyConditions)
        , m_conditions(std::move(conditions))
    {
    }

private:
    ARATypes::SafetyConditionsVectorType m_conditions{};
};

}  // namespace ucmm
}  // namespace bsw
}  // namespace bosch

#endif
