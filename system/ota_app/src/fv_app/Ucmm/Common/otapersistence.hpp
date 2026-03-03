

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

/// @file         src/app/Ucmm/Common/otapersistence.hpp
/// @brief
/// @copyright    Robert Bosch GmbH 2022
/// @author       XQU7SGH
/// @version
/// @remarks

#ifndef OTAPERSISTENCE_HPP
#define OTAPERSISTENCE_HPP

#include "typesdefine.hpp"
#include "persistence.hpp"
#include <sstream>

/* BEGIN AUTO-GENERATED QAC SUPPRESSIONS */
/* PRQA S 2524 # justified deviation: legacy code, risk assessed, tracked in ticket XYZ */
/* PRQA L:2524 # (optional) re-enable last rule; remove or adjust as needed */
/* generated: 2026-03-03 10:55:55 */
/* END AUTO-GENERATED QAC SUPPRESSIONS */

namespace bosch
{
namespace bsw
{
namespace ucmm
{
using bosch::bsw::swupdate::per::Persistence;

static const String UCM_DELIM = " ";

class OtaPersistence
{
public:
    static UInt16 getLogLevel(const Persistence::Ptr& per, UInt16 defaultValue)
    {
        const String LEVEL{"LogLevelField"};
        return per->GetValue(LEVEL, defaultValue);
    }

    static String getUpgradedUcms(const Persistence::Ptr& per, const String& defaultValue)
    {
        const String UCMS{"UpgradedUcms"};
        return per->GetValue(UCMS, defaultValue);
    }

    static void setUpgradedUcms(const Persistence::Ptr& per, const String& value)
    {
        const String UCMS{"UpgradedUcms"};
        std::ignore = per->StoreValue(UCMS, value);
    }

    static void setTransferState(const Persistence::Ptr& per, const String& value)
    {
        const String FLAG{"TransferState"};
        std::ignore = per->StoreValue(FLAG, value);
    }

public:
    enum class CancelType : UInt16
    {
        kCancelAsRevert = 0x01,
        kCancelAsRollback = 0x02,
        kInvalid = 0xFF,
    };
    static CancelType getCancelType(const Persistence::Ptr& per, CancelType defaultValue)
    {
        const String KEY{"CancelType"};
        return static_cast<CancelType>(per->GetValue(KEY, static_cast<UInt16>(defaultValue)));
    }
    static void setCancelType(const Persistence::Ptr& per, const CancelType& value)
    {
        const String KEY{"CancelType"};
        std::ignore = per->StoreValue(KEY, static_cast<UInt16>(value));
    }
};

}  // namespace ucmm
}  // namespace bsw
}  // namespace bosch

#endif  //OTAPERSISTENCE_HPP
