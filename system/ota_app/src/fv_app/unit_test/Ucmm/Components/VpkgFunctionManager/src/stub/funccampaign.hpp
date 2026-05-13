#ifndef UCMM_VPKGFUNCTIONMANAGER_FUNCCAMPAIGN_STUB_HPP
#define UCMM_VPKGFUNCTIONMANAGER_FUNCCAMPAIGN_STUB_HPP

#include "functionbase.hpp"
#include "campaignphasebase.hpp"
#include "event.hpp"
#include "pkgmgr.hpp"
#include "stepmgr.hpp"
#include "submgr.hpp"
#include "messageid.hpp"
#include "componentParameterRef.hpp"

namespace bosch
{
namespace bsw
{
namespace ucmm
{
using bosch::bsw::swupdate::com::MsgId;
using bosch::bsw::swupdate::com::MsgType;

class FuncCampaign : public FunctionBase
{
public:
    using Ptr = std::shared_ptr<FuncCampaign>;

    FuncCampaign(ComponentParameterRef& paraRef, Event& event, PkgMgr::Ptr& pkgMgr)
        : FunctionBase{paraRef, FuncId::kCampaign, event}
        , m_pkgMgr{pkgMgr}
        , m_stepMgr{paraRef}
        , m_subMgr{paraRef}
    {
        Log_Debug(m_paraRef.log) << "create FuncCampaign";
        Init();
    }

    ~FuncCampaign() override = default;
    FuncCampaign(const FuncCampaign&) = delete;
    FuncCampaign(FuncCampaign&&) noexcept = delete;
    FuncCampaign& operator=(const FuncCampaign&) = delete;
    FuncCampaign& operator=(FuncCampaign&&) = delete;

    FuncId proc(Message& msg) override;

private:
    void Init();
    FuncId changePhase(PhaseId phaseId);
    CampaignPhaseBase::Ptr buildPhase(PhaseId phaseId);

    PhaseId m_phaseId{PhaseId::kIdle};
    PkgMgr::Ptr m_pkgMgr;
    StepMgr m_stepMgr;
    SubMgr m_subMgr;
    CampaignPhaseBase::Ptr m_phase{nullptr};
    Map<MsgId, std::function<FuncId(Message&)>> m_funcMap{};
};

}  // namespace ucmm
}  // namespace bsw
}  // namespace bosch

#endif
