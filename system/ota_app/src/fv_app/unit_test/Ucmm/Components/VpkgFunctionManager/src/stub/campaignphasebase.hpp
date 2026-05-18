#ifndef UCMM_VPKGFUNCTIONMANAGER_CAMPAIGNPHASEBASE_STUB_HPP
#define UCMM_VPKGFUNCTIONMANAGER_CAMPAIGNPHASEBASE_STUB_HPP

#include "aratypes.hpp"
#include "event.hpp"
#include "componentParameterRef.hpp"
#include "message_ucm.hpp"
#include "message_vpm.hpp"
#include "stepmgr.hpp"
#include "submgr.hpp"
#include "otapersistence.hpp"

#ifndef EventVsmProvider
#define EventVsmProvider EventUcmmProvider
#endif
#ifndef EventUcmRequesterMgr
#define EventUcmRequesterMgr EventUcmRequester1
#endif

namespace bosch
{
namespace bsw
{
namespace ucmm
{

enum class PhaseId : std::uint16_t
{
    kIdle = 0U,
    kVp,
    kSwp,
    kActivating,
    kFinishing,
    kCancelling,
    kError,
};

using swupdate::com::Event;
using swupdate::com::Message;
using swupdate::com::MessageInfo;
using swupdate::com::MsgId;
using swupdate::com::MsgType;
using PhaseMap = Map<MsgId, std::function<PhaseId(Message&)>>;

template <class STSID>
using PhaseIdMap = Map<STSID, PhaseId>;

class CampaignPhaseBase
{
public:
    using Ptr = std::unique_ptr<CampaignPhaseBase>;
    CampaignPhaseBase(ComponentParameterRef& paraRef, PhaseId phaseId, Event& event, StepMgr& stepMgr, SubMgr& subMgr);
    virtual ~CampaignPhaseBase() = default;

    virtual PhaseId proc(Message&) = 0;

    PhaseId getPhaseId() const;

    void approvalRequiredReq(bool approvalRequired) const;
    void safetyConditionsReq(ARATypes::SafetyConditionsVectorType&& safetyConditions) const;

    virtual PhaseId vdaGetSwProcessProgress(Message& msg);
    virtual PhaseId vpmGetUpgradeResult(Message& msg);
    virtual PhaseId pmGetUpgradeResult(Message& msg);
    virtual PhaseId vpmGetCampaignHistory(Message& msg);
    virtual PhaseId pmGetCampaignHistory(Message& msg);

protected:
    PhaseId Error(const Message& msg) const;

    ComponentParameterRef& m_paraRef;
    StepMgr& m_stepMgr;
    SubMgr& m_subMgr;
    Event& m_event;

private:
    const PhaseId m_phaseId;
};

std::ostringstream& operator<<(std::ostringstream& out, const PhaseId& phaseId);

}  // namespace ucmm
}  // namespace bsw
}  // namespace bosch

#endif
