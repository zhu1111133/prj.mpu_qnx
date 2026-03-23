#ifndef UCMM_VSM_PROVIDER_MESSAGE_VSM_STUB_HPP
#define UCMM_VSM_PROVIDER_MESSAGE_VSM_STUB_HPP

#include "typesdefine.hpp"

namespace bosch
{
namespace bsw
{
namespace ucmm
{

class VsmSafetyStateReq : public swupdate::com::Message
{
public:
    explicit VsmSafetyStateReq(const ARATypes::SafetyStatesVectorType& s = {})
        : Message(swupdate::com::MsgId::kVsmSafetyState)
        , m_states(s)
    {
    }

    ARATypes::SafetyStatesVectorType getSafetyStates() const { return m_states; }

private:
    ARATypes::SafetyStatesVectorType m_states{};
};

class VsmVehicleCheckReq : public swupdate::com::Message
{
public:
    explicit VsmVehicleCheckReq(bool res = true)
        : Message(swupdate::com::MsgId::kVsmVehicleCheck)
        , m_res(res)
    {
    }

private:
    bool m_res{true};
};

class VsmSafetyConditionsReq : public swupdate::com::Message
{
public:
    explicit VsmSafetyConditionsReq(ARATypes::SafetyConditionsVectorType c = {})
        : Message(swupdate::com::MsgId::kVsmSafetyConditions)
        , m_conditions(std::move(c))
    {
    }

    ARATypes::SafetyConditionsVectorType getSafetyConditions() const { return m_conditions; }

private:
    ARATypes::SafetyConditionsVectorType m_conditions{};
};

}  // namespace ucmm
}  // namespace bsw
}  // namespace bosch

#endif
