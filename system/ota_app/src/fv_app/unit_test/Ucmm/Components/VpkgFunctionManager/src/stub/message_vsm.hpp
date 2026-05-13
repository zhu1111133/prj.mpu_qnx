#ifndef UCMM_VPKGFUNCTIONMANAGER_MESSAGE_VSM_STUB_HPP
#define UCMM_VPKGFUNCTIONMANAGER_MESSAGE_VSM_STUB_HPP

#include "aratypes.hpp"

namespace bosch
{
namespace bsw
{
namespace ucmm
{

class VsmSafetyStateReq : public swupdate::com::Message
{
public:
    explicit VsmSafetyStateReq(ARATypes::SafetyStatesVectorType states = {})
        : Message(swupdate::com::MsgId::kVsmSafetyState)
        , m_states(std::move(states))
    {
    }

    ARATypes::SafetyStatesVectorType getSafetyStates() const { return m_states; }

private:
    ARATypes::SafetyStatesVectorType m_states{};
};

class VsmSafetyStateRes : public swupdate::com::Message
{
public:
    VsmSafetyStateRes()
        : Message(swupdate::com::MsgType::kPrcRes, swupdate::com::MsgId::kVsmSafetyState)
    {
    }
};


class VsmVehicleCheckReq : public swupdate::com::Message
{
public:
    explicit VsmVehicleCheckReq(bool r = true)
        : Message(swupdate::com::MsgId::kVsmVehicleCheck)
        , m_resolution(r)
    {
    }

    bool getVehicleCheckResolution() const { return m_resolution; }

private:
    bool m_resolution{true};
};

class VsmVehicleCheckRes : public swupdate::com::Message
{
public:
    VsmVehicleCheckRes()
        : Message(swupdate::com::MsgType::kPrcRes, swupdate::com::MsgId::kVsmVehicleCheck)
    {
    }
};

class VsmSafetyConditionsReq : public swupdate::com::Message
{
public:
    explicit VsmSafetyConditionsReq(ARATypes::SafetyConditionsVectorType conditions)
        : Message(swupdate::com::MsgId::kVsmSafetyConditions)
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
