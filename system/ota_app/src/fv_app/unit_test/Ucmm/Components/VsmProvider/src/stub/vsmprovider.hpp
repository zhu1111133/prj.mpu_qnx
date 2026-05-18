#ifndef VSMPROVIDER_HPP
#define VSMPROVIDER_HPP

#include "typesdefine.hpp"
#include "eventservice.hpp"
#include "event.hpp"
#include "ara/ara_ucm_vsm_includes.h"

namespace bosch
{
namespace bsw
{
namespace ucmm
{
namespace com = ::ara::com;

using swupdate::app::EventService;
using swupdate::com::Event;
using swupdate::com::EventId;
using swupdate::com::Message;
using swupdate::com::SeqId;
using swupdate::com::MsgId;
using swupdate::com::MsgType;

using ::ara::ucm::pkgmgr::OutputSafetyState;
using ::ara::ucm::pkgmgr::OutputVehicleCheck;

using SkeletonVSM = ::ara::ucm::pkgmgr::VehicleStateManager;
using SafetyStateOutput = ::ara::ucm::pkgmgr::OutputSafetyState;
using VehicleCheckOutput = ::ara::ucm::pkgmgr::OutputVehicleCheck;
using DoPromiseTypeVsm = ::ara::core::Variant<::ara::core::Promise<SafetyStateOutput>,
                                              ::ara::core::Promise<VehicleCheckOutput>>;

class VsmProvider : public EventService, public ::ara::ucm::pkgmgr::skeleton::VehicleStateManagerSkeleton
{
public:
    using Ptr = std::unique_ptr<VsmProvider>;

    VsmProvider(ComponentParameterRef& paraRef, Event::Ptr eventPtr, const ::ara::com::InstanceIdentifier& instance, ::ara::com::MethodCallProcessingMode mode);
    ~VsmProvider() override;

    Future<OutputSafetyState> SafetyState(const SafetyStatesVectorType input0) override;
    Future<OutputVehicleCheck> VehicleCheck(const bool input0) override;

    void start() override;
    void stop() override;

private:
    void safeMapEmplace(SeqId seqId, DoPromiseTypeVsm&& pr);

    void setSafetyConditionsInner(const SafetyConditionsVectorType& safetyConditions);
    void resSafetyState(const Message& msg) const;
    void resVehicleCheck(const Message& msg) const;
    void setSafetyConditions(Message& msg);
    static ::ara::core::String toString(const SafetyConditionsVectorType& conditions);

private:
    ComponentParameterRef& m_paraRef;
    SafetyConditionsVectorType m_currSftyConds{};
    ::ara::core::Map<SeqId, DoPromiseTypeVsm> m_promiseMap{};
    std::mutex m_promiseMapMutex{};
};

}  // namespace ucmm
}  // namespace bsw
}  // namespace bosch

#endif
