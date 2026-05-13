#ifndef UCMM_VDA_PROVIDER_MESSAGE_VDA_STUB_HPP
#define UCMM_VDA_PROVIDER_MESSAGE_VDA_STUB_HPP

#include "typesdefine.hpp"

namespace bosch
{
namespace bsw
{
namespace ucmm
{
class VdaCancelCampaignReq : public swupdate::com::Message
{
public:
    explicit VdaCancelCampaignReq(bool disableCampaign = false)
        : Message(swupdate::com::MsgId::kVdaCancelCampaign)
        , m_disable(disableCampaign)
    {
    }

private:
    bool m_disable{false};
};

class VdaAllowCampaignReq : public swupdate::com::Message
{
public:
    VdaAllowCampaignReq()
        : Message(swupdate::com::MsgId::kVdaAllowCampaign)
    {
    }
};

class VdaDriverApprovalReq : public swupdate::com::Message
{
public:
    VdaDriverApprovalReq(bool approval, ARATypes::SafetyStatesVectorType states)
        : Message(swupdate::com::MsgId::kVdaDriverApproval)
        , m_approval(approval)
        , m_states(std::move(states))
    {
    }

private:
    bool m_approval{false};
    ARATypes::SafetyStatesVectorType m_states{};
};

class VdaGetCampaignHistoryReq : public swupdate::com::Message
{
public:
    VdaGetCampaignHistoryReq(std::uint64_t ge = 0U, std::uint64_t lt = 0U)
        : Message(swupdate::com::MsgId::kVdaGetCampaignHistory)
        , m_ge(ge)
        , m_lt(lt)
    {
    }

private:
    std::uint64_t m_ge{0U};
    std::uint64_t m_lt{0U};
};

class VdaGetSwClusterDescriptionReq : public swupdate::com::Message
{
public:
    VdaGetSwClusterDescriptionReq()
        : Message(swupdate::com::MsgId::kVdaGetSwClusterDescription)
    {
    }
};

class VdaGetSwPackageDescriptionReq : public swupdate::com::Message
{
public:
    VdaGetSwPackageDescriptionReq()
        : Message(swupdate::com::MsgId::kVdaGetSwPackageDescription)
    {
    }
};

class VdaGetSwTransferProgressReq : public swupdate::com::Message
{
public:
    VdaGetSwTransferProgressReq()
        : Message(swupdate::com::MsgId::kVdaGetSwTransferProgress)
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

class VdaApprovalRequiredReq : public swupdate::com::Message
{
public:
    explicit VdaApprovalRequiredReq(bool required = false)
        : Message(swupdate::com::MsgId::kVdaApprovalRequired)
        , m_required(required)
    {
    }

    bool GetApprovalRequiredFlag() const { return m_required; }

private:
    bool m_required{false};
};

class VdaCampaignStateReq : public swupdate::com::Message
{
public:
    explicit VdaCampaignStateReq(ARATypes::CampaignStateType state = ARATypes::CampaignStateType::kIdle)
        : Message(swupdate::com::MsgId::kVdaCampaignState)
        , m_state(state)
    {
    }

    ARATypes::CampaignStateType GetCampaignState() const { return m_state; }

private:
    ARATypes::CampaignStateType m_state{ARATypes::CampaignStateType::kIdle};
};

class VdaSafetyConditionsReq : public swupdate::com::Message
{
public:
    explicit VdaSafetyConditionsReq(ARATypes::SafetyConditionsVectorType conditions = {})
        : Message(swupdate::com::MsgId::kVdaSafetyConditions)
        , m_conditions(std::move(conditions))
    {
    }

    ARATypes::SafetyConditionsVectorType getSafetyConditions() const { return m_conditions; }

private:
    ARATypes::SafetyConditionsVectorType m_conditions{};
};

class VdaGetCampaignHistoryRes : public swupdate::com::Message
{
public:
    explicit VdaGetCampaignHistoryRes(CampaignHistoryType history = {})
        : Message(MsgType::kPrcRes, swupdate::com::MsgId::kVdaGetCampaignHistory)
        , m_history(std::move(history))
    {
    }

    CampaignHistoryType getHistory() const { return m_history; }

private:
    CampaignHistoryType m_history{};
};

class VdaGetSwClusterDescriptionRes : public swupdate::com::Message
{
public:
    explicit VdaGetSwClusterDescriptionRes(ARATypes::SwDescVectorType sw = {})
        : Message(MsgType::kPrcRes, swupdate::com::MsgId::kVdaGetSwClusterDescription)
        , m_sw(std::move(sw))
    {
    }

    ARATypes::SwDescVectorType getSwInfo() const { return m_sw; }

private:
    ARATypes::SwDescVectorType m_sw{};
};

class VdaGetSwPackageDescriptionRes : public swupdate::com::Message
{
public:
    explicit VdaGetSwPackageDescriptionRes(ARATypes::SwDescVectorType sw = {})
        : Message(MsgType::kPrcRes, swupdate::com::MsgId::kVdaGetSwPackageDescription)
        , m_sw(std::move(sw))
    {
    }

    ARATypes::SwDescVectorType getSwInfo() const { return m_sw; }

private:
    ARATypes::SwDescVectorType m_sw{};
};

class VdaGetSwTransferProgressRes : public swupdate::com::Message
{
public:
    explicit VdaGetSwTransferProgressRes(std::uint8_t p = 0U)
        : Message(MsgType::kPrcRes, swupdate::com::MsgId::kVdaGetSwTransferProgress)
        , m_progress(p)
    {
    }

    std::uint8_t getProgress() const { return m_progress; }

private:
    std::uint8_t m_progress{0U};
};

class VdaGetSwProcessProgressRes : public swupdate::com::Message
{
public:
    explicit VdaGetSwProcessProgressRes(std::uint8_t p = 0U)
        : Message(MsgType::kPrcRes, swupdate::com::MsgId::kVdaGetSwProcessProgress)
        , m_progress(p)
    {
    }

    std::uint8_t getProgress() const { return m_progress; }

private:
    std::uint8_t m_progress{0U};
};

}  // namespace ucmm
}  // namespace bsw
}  // namespace bosch

#endif
