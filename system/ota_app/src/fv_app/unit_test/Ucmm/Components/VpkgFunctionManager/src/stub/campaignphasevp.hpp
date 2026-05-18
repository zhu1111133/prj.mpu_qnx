#ifndef UCMM_VPKGFUNCTIONMANAGER_CAMPAIGNPHASEVP_STUB_HPP
#define UCMM_VPKGFUNCTIONMANAGER_CAMPAIGNPHASEVP_STUB_HPP

#include "campaignphasebase.hpp"
#include "pkgmgr.hpp"
#include "componentParameterRef.hpp"
#include "vehiclepackage.hpp"
#include "aratypes.hpp"

namespace bosch
{
namespace bsw
{
namespace ucmm
{
class CampaignPhaseVp : public CampaignPhaseBase
{
public:
    using Ptr = std::unique_ptr<CampaignPhaseVp>;
    enum class StsId : std::uint16_t
    {
        kIdle = 0U,
        kChecking = 1U,
        kWorking = 2U,
        kActivating = 3U,
        kDone = 4U,
    };

    CampaignPhaseVp(ComponentParameterRef& paraRef, Event& event, PkgMgr::Ptr& pkgMgr, StepMgr& stepMgr, SubMgr& subMgr);
    ~CampaignPhaseVp() override = default;

    CampaignPhaseVp(const CampaignPhaseVp&) = delete;
    CampaignPhaseVp(CampaignPhaseVp&&) noexcept = delete;
    CampaignPhaseVp& operator=(const CampaignPhaseVp&) = delete;
    CampaignPhaseVp& operator=(CampaignPhaseVp&&) = delete;

    PhaseId proc(Message& msg) override;

private:
    PhaseId changeSts(StsId stsId);

    PhaseId transferVehiclePackage(Message& msg);
    PhaseId transferData(Message& msg);
    PhaseId deleteTransfer(const Message& msg);
    PhaseId transferExit(Message& msg);
    PhaseId vpmActivate(Message& msg);
    PhaseId vpmCancel(Message& msg);
    PhaseId vpmRevert(Message& msg);
    PhaseId checkVPackage(Message& msg);
    PhaseId continueAfterRestart(Message& msg);

    Bool prepareWorkDir();
    void cleanupLastUpdateStatus() const;

private:
    VPkg::Ptr m_vpkg{nullptr};
    ARATypes::TransferIdType m_transferId{};
    std::uint64_t m_expectedBytes{0U};
    std::uint64_t m_receivedBytes{0U};
    std::uint64_t m_expectedBlock{0U};
    Int32 m_fd{-1};

    PhaseIdMap<StsId> m_phaseIdMap{
        {StsId::kIdle, PhaseId::kIdle},
        {StsId::kActivating, PhaseId::kActivating},
        {StsId::kDone, PhaseId::kSwp},
    };

    PhaseMap m_commonMap{
        {MsgId::kError, std::bind(&CampaignPhaseVp::Error, this, std::placeholders::_1)},
        {MsgId::kVdaGetSwProcessProgress, std::bind(&CampaignPhaseVp::vdaGetSwProcessProgress, this, std::placeholders::_1)},
        {MsgId::kVpmGetUpgradeResult, std::bind(&CampaignPhaseVp::vpmGetUpgradeResult, this, std::placeholders::_1)},
        {MsgId::kPmGetUpgradeResult, std::bind(&CampaignPhaseVp::pmGetUpgradeResult, this, std::placeholders::_1)},
        {MsgId::kVpmGetCampaignHistory, std::bind(&CampaignPhaseVp::vpmGetCampaignHistory, this, std::placeholders::_1)},
        {MsgId::kPmGetHistory, std::bind(&CampaignPhaseVp::pmGetCampaignHistory, this, std::placeholders::_1)},
    };

    PhaseMap m_idleMap{
        {MsgId::kVpmTransferVehiclePackage, std::bind(&CampaignPhaseVp::transferVehiclePackage, this, std::placeholders::_1)},
        {MsgId::kVpmActivate, std::bind(&CampaignPhaseVp::vpmActivate, this, std::placeholders::_1)},
        {MsgId::kVpmCancel, std::bind(&CampaignPhaseVp::vpmCancel, this, std::placeholders::_1)},
        {MsgId::kVpmRevert, std::bind(&CampaignPhaseVp::vpmRevert, this, std::placeholders::_1)},
    };

    PhaseMap m_workingMap{
        {MsgId::kVpmTransferData, std::bind(&CampaignPhaseVp::transferData, this, std::placeholders::_1)},
        {MsgId::kVpmDeleteTransfer, std::bind(&CampaignPhaseVp::deleteTransfer, this, std::placeholders::_1)},
        {MsgId::kVpmTransferExit, std::bind(&CampaignPhaseVp::transferExit, this, std::placeholders::_1)},
    };

    PhaseMap m_checkingMap{
        {MsgId::kCheckVPackage, std::bind(&CampaignPhaseVp::checkVPackage, this, std::placeholders::_1)},
    };

    Map<StsId, PhaseMap> m_stsMap{
        {StsId::kIdle, m_idleMap},
        {StsId::kWorking, m_workingMap},
        {StsId::kChecking, m_checkingMap},
    };

    StsId m_stsId{StsId::kIdle};
    PkgMgr::Ptr m_pkgMgr;
    String m_baseDir{};
    String m_ucmmDir{};
    String m_workDir{};
    String m_vpkgFilePath{};
};

std::ostringstream& operator<<(std::ostringstream& out, const CampaignPhaseVp::StsId& stsId);

}  // namespace ucmm
}  // namespace bsw
}  // namespace bosch

#endif
