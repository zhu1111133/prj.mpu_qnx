#ifndef UCMM_VPKGFUNCTIONMANAGER_FUNCHISTORY_STUB_HPP
#define UCMM_VPKGFUNCTIONMANAGER_FUNCHISTORY_STUB_HPP

#include "functionbase.hpp"
#include "componentParameterRef.hpp"
#include "messageid.hpp"

namespace bosch
{
namespace bsw
{
namespace ucmm
{
using swupdate::com::EventId;
using swupdate::com::MsgId;
using swupdate::com::MsgType;

class FuncHistory : public FunctionBase
{
public:
    enum class StsId : std::uint16_t
    {
        kIdle = 0U,
        kGetHistory = 1U,
    };

    FuncHistory(ComponentParameterRef& paraRef, Event& event)
        : FunctionBase{paraRef, FuncId::kHistory, event}
    {
    }

    ~FuncHistory() override = default;
    FuncHistory() = delete;
    FuncHistory(const FuncHistory&) = delete;
    FuncHistory(FuncHistory&&) = delete;
    FuncHistory& operator=(const FuncHistory&) = delete;
    FuncHistory& operator=(FuncHistory&&) = delete;

    FuncId proc(Message& msg) override;

private:
    FuncId changeSts(StsId stsId);
    FuncId vpmGetCampaignHistory(Message& msg);
    FuncId pmGetHistory(Message& msg);

    StsId m_stsId{StsId::kIdle};
    std::uint64_t m_timestampGE{};
    std::uint64_t m_timestampLT{};

    Map<MsgId, std::function<FuncId(Message&)>> m_idleMap{
        {MsgId::kError, std::bind(&FuncHistory::Error, this, std::placeholders::_1)},
        {MsgId::kVpmGetCampaignHistory, std::bind(&FuncHistory::vpmGetCampaignHistory, this, std::placeholders::_1)},
    };

    Map<MsgId, std::function<FuncId(Message&)>> m_getHistoryMap{
        {MsgId::kError, std::bind(&FuncHistory::Error, this, std::placeholders::_1)},
        {MsgId::kPmGetHistory, std::bind(&FuncHistory::pmGetHistory, this, std::placeholders::_1)},
    };

    Map<StsId, Map<MsgId, std::function<FuncId(Message&)>>> m_stsMap{
        {StsId::kIdle, m_idleMap},
        {StsId::kGetHistory, m_getHistoryMap},
    };
};

}  // namespace ucmm
}  // namespace bsw
}  // namespace bosch

#endif
