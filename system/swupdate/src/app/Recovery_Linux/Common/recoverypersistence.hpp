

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

/// @file         src/app/otaclient/Common/otapersistence.hpp
/// @brief
/// @copyright    Robert Bosch GmbH 2022
/// @author       XQU7SGH
/// @version
/// @remarks

#ifndef RECOVERYPERSISTENCE_HPP
#define RECOVERYPERSISTENCE_HPP

#include "typesdefine.hpp"
#include "persistence.hpp"
#include "stringhelper.hpp"
#include "upgradehistory.hpp"
#include <sstream>

namespace bosch
{
namespace bsw
{
namespace recovery
{
using bosch::bsw::swupdate::per::Persistence;
static const String TRANSFERID_DELIM = " ";

class OtaPersistence
{
public:
    static UInt16 getCurrentSocVariant(Persistence::Ptr per, UInt16 defaultValue)
    {
        const String SOCVARIANT{"SocVariant"};
        return per->GetValue(SOCVARIANT, defaultValue);
    }

    static void setCurrentSocVariant(Persistence::Ptr per, const UInt16 value)
    {
        const String SOCVARIANT{"SocVariant"};
        per->StoreValue(SOCVARIANT, value);
    }

    static String getSocIP(Persistence::Ptr per, const String& defaultValue)
    {
        const String SocIP{"SocIP"};
        return per->GetValue(SocIP, defaultValue);
    }

    static String getMcuIP(Persistence::Ptr per, const String& defaultValue)
    {
        const String McuIP{"McuIP"};
        return per->GetValue(McuIP, defaultValue);
    }

    static UInt16 getSocPort(Persistence::Ptr per, UInt16 defaultValue)
    {
        const String SocPort{"SocPort"};
        return per->GetValue(SocPort, defaultValue);
    }

    static UInt16 getMcuPort(Persistence::Ptr per, UInt16 defaultValue)
    {
        const String McuPort{"McuPort"};
        return per->GetValue(McuPort, defaultValue);
    }

    static UInt16 getLogLevel(Persistence::Ptr per, UInt16 defaultValue)
    {
        const String HOST{"LogLevelField"};
        return per->GetValue(HOST, defaultValue);
    }
    static String getHost(Persistence::Ptr per, const String& defaultValue)
    {
        const String HOST{"ServerHostField"};
        return per->GetValue(HOST, defaultValue);
    }
    static UInt16 getPort(Persistence::Ptr per, UInt16 defaultValue)
    {
        const String HOST{"ServerPortField"};
        return per->GetValue(HOST, defaultValue);
    }
    static void setStartUpdateFlag(Persistence::Ptr per, Bool value)
    {
        const String FLAG{"StartUpdateFlagField"};
        per->StoreValue(FLAG, static_cast<UInt16>(value));
    }
    static Bool getStartUpdateFlag(Persistence::Ptr per, Bool defaultValue)
    {
        const String FLAG{"StartUpdateFlagField"};
        UInt16 uInt16DefaultValue = static_cast<UInt16>(defaultValue);
        return static_cast<Bool>(per->GetValue(FLAG, uInt16DefaultValue));
    }

    static void setOTAState(Persistence::Ptr per, UInt16 value)
    {
        const String FLAG{"OtaStateField"};
        per->StoreValue(FLAG, static_cast<UInt16>(value));
    }

    static UInt16 getOTAState(Persistence::Ptr per, UInt16 defaultValue)
    {
        const String FLAG{"OtaStateField"};
        UInt16 uInt16DefaultValue = static_cast<UInt16>(defaultValue);
        return static_cast<UInt16>(per->GetValue(FLAG, uInt16DefaultValue));
    }

    static void setDoingCampaignFlag(Persistence::Ptr per, Bool value)
    {
        const String CAMPAIGN{"DoingCampaignFlagField"};
        per->StoreValue(CAMPAIGN, static_cast<UInt16>(value));
    }
    static Bool getDoingCampaignFlag(Persistence::Ptr per, Bool defaultValue)
    {
        const String CAMPAIGN{"DoingCampaignFlagField"};
        UInt16 uInt16DefaultValue = static_cast<UInt16>(defaultValue);
        return static_cast<Bool>(per->GetValue(CAMPAIGN, uInt16DefaultValue));
    }
    static String getPackagePath(Persistence::Ptr per, const String& defaultValue)
    {
        const String PACKAGEPATH{"PackagePathField"};
        return per->GetValue(PACKAGEPATH, defaultValue);
    }
    static void setPackagePath(Persistence::Ptr per, const String& value)
    {
        const String PACKAGEPATH{"PackagePathField"};
        per->StoreValue(PACKAGEPATH, value);
    }

    static String getTransferIds(Persistence::Ptr per, const String& defaultValue)
    {
        const String FLAG{"TransferIdsField"};
        return per->GetValue(FLAG, defaultValue);
    }
    static void setTransferIds(Persistence::Ptr per, const String& value)
    {
        const String FLAG{"TransferIdsField"};
        per->StoreValue(FLAG, value);
    }
    static Vector<String> getTransferIds(Persistence::Ptr per, Vector<String> defaultValue)
    {
        Vector<String> transferIds;
        String str;
        str = getTransferIds(per, "");
        if (str.empty()) {
            return defaultValue;
        }
        transferIds = swupdate::utl::stringSplit(str, TRANSFERID_DELIM);
        return transferIds;
    }
    static void setTransferIds(Persistence::Ptr per, const Vector<String>& value)
    {
        String transferIds;
        for (auto&& it : value) {
            if (transferIds.empty()) {
                transferIds = it;
            }
            else {
                transferIds = transferIds + TRANSFERID_DELIM + it;
            }
        }
        setTransferIds(per, transferIds);
    }

    static Bool getSecurityCheckSwitchFlag(Persistence::Ptr per, Bool defaultValue)
    {
        const String FLAG{"SecurityCheckSwitchFlagField"};
        UInt16 uInt16DefaultValue = static_cast<UInt16>(defaultValue);
        return static_cast<Bool>(per->GetValue(FLAG, uInt16DefaultValue));
    }

    static void setSecurityCheckSwitchFlag(Persistence::Ptr per, Bool value)
    {
        const String FLAG{"SecurityCheckSwitchFlagField"};
        per->StoreValue(FLAG, static_cast<UInt16>(value));
    }

    static Bool getVerifySignIndependentlyFlag(Persistence::Ptr per, Bool defaultValue)
    {
        const String FLAG{"VerifySignIndependentlyFlagField"};
        UInt16 uInt16DefaultValue = static_cast<UInt16>(defaultValue);
        return static_cast<Bool>(per->GetValue(FLAG, uInt16DefaultValue));
    }
    static void setVerifySignIndependentlyFlag(Persistence::Ptr per, Bool value)
    {
        const String FLAG{"VerifySignIndependentlyFlagField"};
        per->StoreValue(FLAG, static_cast<UInt16>(value));
    }

    static Bool getRebootIndependentlyAfterUpdateFlag(Persistence::Ptr per, Bool defaultValue)
    {
        const String FLAG{"RebootIndependentlyAfterUpdateFlagField"};
        UInt16 uInt16DefaultValue = static_cast<UInt16>(defaultValue);
        return static_cast<Bool>(per->GetValue(FLAG, uInt16DefaultValue));
    }
    static void setRebootIndependentlyAfterUpdateFlag(Persistence::Ptr per, Bool value)
    {
        const String FLAG{"RebootIndependentlyAfterUpdateFlagField"};
        per->StoreValue(FLAG, static_cast<UInt16>(value));
    }

    static Bool getEnableRollbackFlag(Persistence::Ptr per, Bool defaultValue)
    {
        const String FLAG{"EnableRollbackFlagField"};
        UInt16 uInt16DefaultValue = static_cast<UInt16>(defaultValue);
        return static_cast<Bool>(per->GetValue(FLAG, uInt16DefaultValue));
    }
    static void setEnableRollbackFlag(Persistence::Ptr per, Bool value)
    {
        const String FLAG{"EnableRollbackFlagField"};
        per->StoreValue(FLAG, static_cast<UInt16>(value));
    }

    static void setProgrammingDependencyCheckCounter(Persistence::Ptr per, UInt32 value)
    {
        const String FLAG{"DID_F0F3_ProgrammingDependencyCheckCounterField"};
        per->StoreValue(FLAG, static_cast<UInt32>(value));
    }
    static UInt32 getProgrammingDependencyCheckCounter(Persistence::Ptr per, UInt32 defaultValue)
    {
        const String FLAG{"DID_F0F3_ProgrammingDependencyCheckCounterField"};
        UInt32 uInt32DefaultValue = static_cast<UInt32>(defaultValue);
        return static_cast<UInt32>(per->GetValue(FLAG, uInt32DefaultValue));
    }
    static void setProgrammingAttemptsCounter(Persistence::Ptr per, UInt32 value)
    {
        const String FLAG{"DID_F0F1_ProgrammingAttemptsCounterField"};
        per->StoreValue(FLAG, static_cast<UInt32>(value));
    }

    static UInt32 getProgrammingAttemptsCounter(Persistence::Ptr per, UInt32 defaultValue)
    {
        const String FLAG{"DID_F0F1_ProgrammingAttemptsCounterField"};
        UInt32 uInt32DefaultValue = static_cast<UInt32>(defaultValue);
        return static_cast<UInt32>(per->GetValue(FLAG, uInt32DefaultValue));
    }

    static void setFingerPrintYear(Persistence::Ptr per, UInt8 value)
    {
        const String FLAG{"DID_F184_FingerPrintYearField"};
        per->StoreValue(FLAG, static_cast<UInt8>(value));
    }

    static UInt8 getFingerPrintYear(Persistence::Ptr per, UInt8 defaultValue)
    {
        const String FLAG{"DID_F184_FingerPrintYearField"};
        UInt8 uInt8DefaultValue = static_cast<UInt8>(defaultValue);
        return static_cast<UInt8>(per->GetValue(FLAG, uInt8DefaultValue));
    }

    static void setFingerPrintMonth(Persistence::Ptr per, UInt8 value)
    {
        const String FLAG{"DID_F184_FingerPrintMonthField"};
        per->StoreValue(FLAG, static_cast<UInt8>(value));
    }
    static UInt8 getFingerPrintMonth(Persistence::Ptr per, UInt8 defaultValue)
    {
        const String FLAG{"DID_F184_FingerPrintMonthField"};
        UInt8 uInt8DefaultValue = static_cast<UInt8>(defaultValue);
        return static_cast<UInt8>(per->GetValue(FLAG, uInt8DefaultValue));
    }

    static void setFingerPrintDay(Persistence::Ptr per, UInt8 value)
    {
        const String FLAG{"DID_F184_FingerPrintDayField"};
        per->StoreValue(FLAG, static_cast<UInt8>(value));
    }

    static UInt8 getFingerPrintDay(Persistence::Ptr per, UInt8 defaultValue)
    {
        const String FLAG{"DID_F184_FingerPrintDayField"};
        UInt8 uInt8DefaultValue = static_cast<UInt8>(defaultValue);
        return static_cast<UInt8>(per->GetValue(FLAG, uInt8DefaultValue));
    }

    static String getFingerprintData(Persistence::Ptr per, const String& defaultValue)
    {
        const String FINGERPRINT{"DID_F184_FingerPrintDataField"};
        return per->GetValue(FINGERPRINT, defaultValue);
    }

    static void setFingerprintData(Persistence::Ptr per, const String& value)
    {
        const String FINGERPRINT{"DID_F184_FingerPrintDataField"};
        per->StoreValue(FINGERPRINT, value);
    }

    using UCM_State = swupdate::com::UpgradeResultType;

    static UCM_State getUcmState(Persistence::Ptr per, UCM_State defaultValue)
    {
        const String KEY{"UcmState"};
        UInt16 uInt16DefaultValue = static_cast<UInt16>(defaultValue);
        return static_cast<UCM_State>(per->GetValue(KEY, uInt16DefaultValue));
    }
    static void setUcmState(Persistence::Ptr per, const UCM_State& value)
    {
        const String FINGERPRINT{"UcmState"};
        per->StoreValue(FINGERPRINT, static_cast<UInt16>(value));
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
};

}  // namespace recovery
}  // namespace bsw
}  // namespace bosch

#endif  //RECOVERYPERSISTENCE_HPP
