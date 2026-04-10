

/// ==============================================================================
/// C O P Y R I G H T
/// ------------------------------------------------------------------------------
/// Copyright (c) 2022 by Robert Bosch GmbH. All rights reserved.
///
/// The reproduction, distribution and utilization of this file as
/// well as the communication of its contents to others without express
/// authorization is prohibited. Offenders will be held liable for the
/// payment of damages. All rights reserved in the event of the grant
/// of a patent, utility model or design.
/// ==============================================================================

/// @file         src/app/otaclient/Components/FunctionManager/inc/functionbase.hpp
/// @brief
/// @copyright    Robert Bosch GmbH 2022
/// @author       XQU7SGH
/// @version
/// @remarks

#ifndef FUNCTIONBASE_HPP
#define FUNCTIONBASE_HPP
#include "typesdefine.hpp"
#include "message.hpp"
#include "event.hpp"
#include "componentParameterRef.hpp"

namespace bosch
{
namespace bsw
{
namespace otaclient
{
// FuncId enum type of std::uint16_t
enum class FuncId : UInt16
{
    kinit = 0U,      /// Init
    kIdle = 1U,      /// Idle state
    kSync = 2U,      /// Sync state
    kCampaign = 3U,  /// Campaign state
    kDelPkg = 4U,    /// Delete state
    kHistory = 5U,   /// History state
    kDownload = 6U,  /// History state
    kError = 7U,     /// Error
};

inline std::ostringstream& operator<<(std::ostringstream& out, const FuncId& funcId)
{
    /* PRQA S 2328 EOF # RB_DEVIATION_PJ-W3_qacpp_2328 */
    out << "FuncId::";
    switch (funcId) {
    case FuncId::kinit: {
        out << "kinit";
        break;
    }
    case FuncId::kIdle: {
        out << "kIdle";
        break;
    }
    case FuncId::kSync: {
        out << "kSync";
        break;
    }
    case FuncId::kCampaign: {
        out << "kCampaign";
        break;
    }
    case FuncId::kDelPkg: {
        out << "kDelPkg";
        break;
    }
    case FuncId::kHistory: {
        out << "kHistory";
        break;
    }
    case FuncId::kDownload: {
        out << "kDownload";
        break;
    }
    case FuncId::kError: {
        out << "kError";
        break;
    }
    default: {
        out << "Unknown";
        break;
    }
    }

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

    /// Copy Semantics
    FunctionBase(const FunctionBase&) = delete;
    /// Move Semantics
    FunctionBase(FunctionBase&& that) noexcept = delete;
    /// Copy Semantics
    FunctionBase& operator=(const FunctionBase& that) = delete;
    /// Move Semantics
    FunctionBase& operator=(FunctionBase&&) = delete;

    /// Virtual destructor
    virtual ~FunctionBase() = default;

    /// Pure method for processing messages
    virtual FuncId proc(Message& msg) = 0;

    FuncId getFuncId() const;

    void notifyProgress() const;

protected:
    FuncId Error(const Message& msg) const;
    ComponentParameterRef& m_paraRef;
    Event& m_event;

private:
    const FuncId m_funcId;
};

}  // namespace otaclient
}  // namespace bsw
}  // namespace bosch

#endif  //FUNCTIONBASE_HPP
