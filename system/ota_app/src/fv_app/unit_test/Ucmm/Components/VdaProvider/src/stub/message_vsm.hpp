#ifndef UCMM_VDA_PROVIDER_MESSAGE_VSM_STUB_HPP
#define UCMM_VDA_PROVIDER_MESSAGE_VSM_STUB_HPP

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
    explicit VsmVehicleCheckReq(bool vehicleRes = true)
        : Message(swupdate::com::MsgId::kVsmSafetyState)
        , m_vehicleRes(vehicleRes)
    {
    }

private:
    bool m_vehicleRes{true};
};

}  // namespace ucmm
}  // namespace bsw
}  // namespace bosch

#endif
