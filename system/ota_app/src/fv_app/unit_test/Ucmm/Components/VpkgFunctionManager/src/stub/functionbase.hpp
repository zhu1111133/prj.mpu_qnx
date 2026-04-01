#ifndef UCMM_VPKGFUNCTIONMANAGER_FUNCTIONBASE_STUB_HPP
#define UCMM_VPKGFUNCTIONMANAGER_FUNCTIONBASE_STUB_HPP

#include "typesdefine.hpp"
#include "message.hpp"
#include "event.hpp"
#include "componentParameterRef.hpp"

namespace bosch
{
namespace bsw
{
namespace ucmm
{

enum class FuncId : UInt16
{
    kinit = 0U,
    kIdle = 1U,
    kSync = 2U,
    kCampaign = 3U,
    kDelPkg = 4U,
    kHistory = 5U,
    kError = 6U,
};

inline std::ostringstream& operator<<(std::ostringstream& out, const FuncId& funcId)
{
    static Map<FuncId, String> funmap{{FuncId::kinit, "kinit"},
                                      {FuncId::kIdle, "kIdle"},
                                      {FuncId::kSync, "kSync"},
                                      {FuncId::kCampaign, "kCampaign"},
                                      {FuncId::kDelPkg, "kDelPkg"},
                                      {FuncId::kHistory, "kHistory"},
                                      {FuncId::kError, "kError"}};
    out << "FuncId::" << funmap[funcId];
    return out;
}

using bosch::bsw::swupdate::com::Event;
using bosch::bsw::swupdate::com::Message;
using swupdate::log::Logger;

class FunctionBase
{
public:
    using Ptr = std::shared_ptr<FunctionBase>;

    FunctionBase(ComponentParameterRef& paraRef, FuncId funcId, Event& event);
    virtual ~FunctionBase() = default;

    FunctionBase(const FunctionBase&) = delete;
    FunctionBase(FunctionBase&&) noexcept = delete;
    FunctionBase& operator=(const FunctionBase&) = delete;
    FunctionBase& operator=(FunctionBase&&) = delete;

    virtual FuncId proc(Message& msg) = 0;
    FuncId getFuncId() const;

protected:
    FuncId Error(const Message& msg) const;
    ComponentParameterRef& m_paraRef;
    Event& m_event;

private:
    const FuncId m_funcId;
};

}  // namespace ucmm
}  // namespace bsw
}  // namespace bosch

#endif
