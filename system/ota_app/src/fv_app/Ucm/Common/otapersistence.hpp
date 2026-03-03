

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

/// @file         src/app/Ucm/Common/otapersistence.hpp
/// @brief
/// @copyright    Robert Bosch GmbH 2022
/// @author       XQU7SGH
/// @version
/// @remarks

#ifndef OTAPERSISTENCE_HPP
#define OTAPERSISTENCE_HPP

#include "typesdefine.hpp"
#include "persistence.hpp"
#include "upgradehistory.hpp"
#include <sstream>

/* BEGIN AUTO-GENERATED QAC SUPPRESSIONS */
/* PRQA S 1050, 2524, 3068 # justified deviation: legacy code, risk assessed, tracked in ticket XYZ */
/* PRQA L:3068 # (optional) re-enable last rule; remove or adjust as needed */
/* generated: 2026-03-03 10:55:55 */
/* END AUTO-GENERATED QAC SUPPRESSIONS */

namespace bosch
{
namespace bsw
{
namespace ucm
{
using bosch::bsw::swupdate::per::Persistence;

class OtaPersistence
{
public:
    static UInt16 getLogLevel(const Persistence::Ptr& per, UInt16 defaultValue) /* PRQA S 2009 EOF #RB_DEVIATION_PJ-W3_qacpp_2009 */
    {
        const String HOST{"LogLevelField"};
        return per->GetValue(HOST, defaultValue);
    }

public:
    using UCM_State = swupdate::com::UpgradeResultType;

    static UCM_State getUcmState(const Persistence::Ptr& per, UCM_State defaultValue)
    {
        const String FLAG{"UcmState"};
        return static_cast<UCM_State>(per->GetValue(FLAG, static_cast<UInt16>(defaultValue)));
    }
    static void setUcmState(const Persistence::Ptr& per, const UCM_State& value)
    {
        const String FLAG{"UcmState"};
        std::ignore = per->StoreValue(FLAG, static_cast<UInt16>(value));
    }

    static UInt16 getDeployChain(const Persistence::Ptr& per, UInt16 defaultValue)
    {
        const String FLAG{"DeployChain"};
        return per->GetValue(FLAG, defaultValue);
    }
    static void setDeployChain(const Persistence::Ptr& per, const UInt16& value)
    {
        const String FLAG{"DeployChain"};
        std::ignore = per->StoreValue(FLAG, value);
    }
    static UInt16 getEnableClone(const Persistence::Ptr& per, UInt16 defaultValue)
    {
        const String FLAG{"EnableClone"};
        return per->GetValue(FLAG, defaultValue);
    }
    static void setEnableClone(const Persistence::Ptr& per, const UInt16& value)
    {
        const String FLAG{"EnableClone"};
        std::ignore = per->StoreValue(FLAG, value);
    }
    static UInt16 getEnableRollback(const Persistence::Ptr& per, UInt16 defaultValue)
    {
        const String FLAG{"EnableRollback"};
        return per->GetValue(FLAG, defaultValue);
    }
    static void setEnableRollback(const Persistence::Ptr& per, const UInt16& value)
    {
        const String FLAG{"EnableRollback"};
        std::ignore = per->StoreValue(FLAG, value);
    }
    // for test easily
    static Bool getAutoDeployTestFlag(const Persistence::Ptr& per, Bool defaultValue)
    {
        const String FLAG{"AutoDeployTestField"};
        return static_cast<Bool>(per->GetValue(FLAG, static_cast<UInt16>(defaultValue)));
    }
    // for test easily
    static Bool getUseExistPkgTestFlag(const Persistence::Ptr& per, Bool defaultValue)
    {
        const String FLAG{"UseExistPkgTestField"};
        return static_cast<Bool>(per->GetValue(FLAG, static_cast<UInt16>(defaultValue)));
    }
    // for test easily
    static Bool getNotResponseInitDoneForTestFlag(const Persistence::Ptr& per, Bool defaultValue)
    {
        const String FLAG{"NotResponseInitDoneForTestField"};
        return static_cast<Bool>(per->GetValue(FLAG, static_cast<UInt16>(defaultValue)));
    }
    // for test easily
    static Bool getDeployFailedForTestFlag(const Persistence::Ptr& per, Bool defaultValue)
    {
        const String FLAG{"DeployFailedForTestField"};
        return static_cast<Bool>(per->GetValue(FLAG, static_cast<UInt16>(defaultValue)));
    }
    // for test easily
    static Bool getSetNextBootChainFailedForTestFlag(const Persistence::Ptr& per, Bool defaultValue)
    {
        const String FLAG{"SetNextBootChainFailedForTestField"};
        return static_cast<Bool>(per->GetValue(FLAG, static_cast<UInt16>(defaultValue)));
    }
    // for test easily
    static Bool getSetDefaultBootChainFailedForTestFlag(const Persistence::Ptr& per, Bool defaultValue)
    {
        const String FLAG{"SetDefaultBootChainFailedForTestField"};
        return static_cast<Bool>(per->GetValue(FLAG, static_cast<UInt16>(defaultValue)));
    }
    // for test easily
    static Bool getActivateFailedForTestFlag(const Persistence::Ptr& per, Bool defaultValue)
    {
        const String FLAG{"ActivateFailedForTestField"};
        return static_cast<Bool>(per->GetValue(FLAG, static_cast<UInt16>(defaultValue)));
    }
    // for test easily
    static Bool getCloneFailedForTestFlag(const Persistence::Ptr& per, Bool defaultValue)
    {
        const String FLAG{"CloneFailedForTestField"};
        return static_cast<Bool>(per->GetValue(FLAG, static_cast<UInt16>(defaultValue)));
    }
    // for test easily
    static Bool getRevertFailedForTestFlag(const Persistence::Ptr& per, Bool defaultValue)
    {
        const String FLAG{"RevertFailedForTestField"};
        return static_cast<Bool>(per->GetValue(FLAG, static_cast<UInt16>(defaultValue)));
    }
    // for test easily
    static Bool getRollbackFailedForTestFlag(const Persistence::Ptr& per, Bool defaultValue)
    {
        const String FLAG{"RollbackFailedForTestField"};
        return static_cast<Bool>(per->GetValue(FLAG, static_cast<UInt16>(defaultValue)));
    }
};

}  // namespace ucm
}  // namespace bsw
}  // namespace bosch

#endif  //OTAPERSISTENCE_HPP
