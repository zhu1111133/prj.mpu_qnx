#ifndef UCMM_VPKGFUNCTIONMANAGER_FUNCIDLE_STUB_HPP
#define UCMM_VPKGFUNCTIONMANAGER_FUNCIDLE_STUB_HPP

#include "functionbase.hpp"
#include "typesdefine.hpp"
#include "message.hpp"
#include "messageinfo.hpp"
#include "componentParameterRef.hpp"
#include "pkgmgr.hpp"

namespace bosch
{
namespace bsw
{
namespace ucmm
{
using bosch::bsw::swupdate::com::Event;
using bosch::bsw::swupdate::com::Message;
using bosch::bsw::swupdate::com::MsgId;
using bosch::bsw::swupdate::com::MsgType;
using swupdate::log::Logger;

class FuncIdle : public FunctionBase
{
public:
    using Ptr = std::shared_ptr<FuncIdle>;

    FuncIdle(ComponentParameterRef& paraRef, Event& event, PkgMgr::Ptr& pkgMgr)
        : FunctionBase{paraRef, FuncId::kIdle, event}
        , m_pkgMgr{pkgMgr}
    {
        Log_Debug(m_paraRef.log) << "create FuncIdle";
    }

    ~FuncIdle() override = default;

    FuncIdle(const FuncIdle&) = delete;
    FuncIdle(FuncIdle&&) noexcept = delete;
    FuncIdle& operator=(const FuncIdle&) = delete;
    FuncIdle& operator=(FuncIdle&&) = delete;

    FuncId proc(Message& msg) override;

private:
    FuncId vpmSwPackageInventory(const Message& msg);
    FuncId vpmGetSwClusterInfo(const Message& msg);
    FuncId vpmTransferVehiclePackage(const Message& msg);
    FuncId vpmDeleteTransfer(const Message& msg);
    FuncId vpmGetCampaignHistory(const Message& msg);
    FuncId vpmActivate(const Message& msg);
    FuncId vpmRevert(const Message& msg);
    FuncId vpmCancel(const Message& msg);

    Map<MsgId, std::function<FuncId(Message&)>> m_funcMap{
        {MsgId::kError, std::bind(&FuncIdle::Error, this, std::placeholders::_1)},
        {MsgId::kVpmSwPackageInventory, std::bind(&FuncIdle::vpmSwPackageInventory, this, std::placeholders::_1)},
        {MsgId::kVpmGetSwClusterInfo, std::bind(&FuncIdle::vpmGetSwClusterInfo, this, std::placeholders::_1)},
        {MsgId::kVpmTransferVehiclePackage, std::bind(&FuncIdle::vpmTransferVehiclePackage, this, std::placeholders::_1)},
        {MsgId::kVpmDeleteTransfer, std::bind(&FuncIdle::vpmDeleteTransfer, this, std::placeholders::_1)},
        {MsgId::kVpmGetCampaignHistory, std::bind(&FuncIdle::vpmGetCampaignHistory, this, std::placeholders::_1)},
        {MsgId::kVpmActivate, std::bind(&FuncIdle::vpmActivate, this, std::placeholders::_1)},
        {MsgId::kVpmRevert, std::bind(&FuncIdle::vpmRevert, this, std::placeholders::_1)},
        {MsgId::kVpmCancel, std::bind(&FuncIdle::vpmCancel, this, std::placeholders::_1)},
    };

    PkgMgr::Ptr m_pkgMgr;
};

}  // namespace ucmm
}  // namespace bsw
}  // namespace bosch

#endif
