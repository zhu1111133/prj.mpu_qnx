#ifndef UCMM_VPKGFUNCTIONMANAGER_FUNCTIONMANAGER_STUB_HPP
#define UCMM_VPKGFUNCTIONMANAGER_FUNCTIONMANAGER_STUB_HPP

#include "typesdefine.hpp"
#include "eventservice.hpp"
#include "functionbase.hpp"
#include "datamgr.hpp"
#include "pkgmgr.hpp"
#include "aratypes.hpp"

namespace bosch
{
namespace bsw
{
namespace ucmm
{
using swupdate::app::EventService;
using swupdate::com::Event;
using swupdate::com::Message;
using swupdate::com::MsgId;
using swupdate::com::MsgType;
using swupdate::log::Logger;
using swupdate::per::Persistence;

class FunctionManager : public EventService
{
public:
    using Ptr = std::unique_ptr<FunctionManager>;

    explicit FunctionManager(ComponentParameterRef& paraRef, Event::Ptr eventPtr);
    FunctionManager(const FunctionManager&) = delete;
    FunctionManager(FunctionManager&&) noexcept = delete;
    FunctionManager& operator=(const FunctionManager&) = delete;
    FunctionManager& operator=(FunctionManager&&) = delete;
    ~FunctionManager() override;

    void start() override;
    void stop() override;

    static void setCampaignState(ARATypes::CampaignStateType state, const Event& event);
    static void setTransferState(ARATypes::TransferStateType state, const Event& event);

    static ARATypes::CampaignStateType GetCampaignState()
    {
        return m_curState;
    }

    static ARATypes::TransferStateType GetTransferState()
    {
        return m_cur_transfer_state;
    }

    /* UT-only: Recv() exposed as public in this stub header
       to allow direct testing of the blocking event-loop logic. */
    void Recv() override;

    /* UT-only: buildFunc exposed as public to allow direct testing of
       switch labels (kSync/kinit/kError/default) that are unreachable
       through normal Recv→changeFunc call paths. */
    FunctionBase::Ptr buildFunc(FuncId funcId);

private:
    bool changeFunc(FuncId funcId);

    FuncId m_funcId;
    FunctionBase::Ptr m_currentFunction;
    ComponentParameterRef& m_paraRef;
    PkgMgr::Ptr m_pkgMgr;

    static ARATypes::CampaignStateType m_curState;
    static ARATypes::TransferStateType m_cur_transfer_state;
};

}  // namespace ucmm
}  // namespace bsw
}  // namespace bosch

#endif
