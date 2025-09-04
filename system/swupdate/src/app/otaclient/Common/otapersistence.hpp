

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

#ifndef OTAPERSISTENCE_HPP
#define OTAPERSISTENCE_HPP

#include "typesdefine.hpp"
#include "persistence.hpp"
#include "statemachine.hpp"
#include "stringhelper.hpp"
#include <sstream>
//#include "Ucmm/Components/VpkgFunctionManager/inc/functionmanager.hpp"
namespace bosch
{
namespace bsw
{
namespace otaclient
{
using bosch::bsw::swupdate::per::Persistence;
//using bosch::bsw::ucmm::ARATypes::TransferStateType;
static const String TRANSFERID_DELIM = " ";

class OtaPersistence
{
public:
    static UInt16 getLogLevel(const Persistence::Ptr& per, UInt16 defaultValue)
    {
        const String HOST{"LogLevelField"};
        return per->GetValue(HOST, defaultValue);
    }
    static String getHost(const Persistence::Ptr& per, const String& defaultValue)
    {
        const String HOST{"ServerHostField"};
        return per->GetValue(HOST, defaultValue);
    }
    static UInt16 getPort(const Persistence::Ptr& per, UInt16 defaultValue)
    {
        const String HOST{"ServerPortField"};
        return per->GetValue(HOST, defaultValue);
    }
    static void setStartUpdateFlag(const Persistence::Ptr& per, Bool value)
    {
        const String FLAG{"StartUpdateFlagField"};
        std::ignore = per->StoreValue(FLAG, static_cast<UInt16>(value));
    }
    static Bool getStartUpdateFlag(const Persistence::Ptr& per, Bool defaultValue)
    {
        const String FLAG{"StartUpdateFlagField"};
        UInt16 uInt16DefaultValue = static_cast<UInt16>(defaultValue);
        return static_cast<Bool>(per->GetValue(FLAG, uInt16DefaultValue));
    }
    //xbxb add for STM, simulate system mode
    static void setSystemModeFlag(const Persistence::Ptr& per, Bool value)
    {
        const String FLAG{"SystemModeFlagField"};
        std::ignore = per->StoreValue(FLAG, static_cast<UInt16>(value));
    }
    static Bool getSystemModeFlag(const Persistence::Ptr& per, Bool defaultValue)
    {
        const String FLAG{"SystemModeFlagField"};
        UInt16 uInt16DefaultValue = static_cast<UInt16>(defaultValue);
        return static_cast<Bool>(per->GetValue(FLAG, uInt16DefaultValue));
    }

    //xbxb add for transfer state
    /*
    /// UCM Master is ready to start a software update campaign.
    kIdle = 0x00,
    /// Syncing state.
    kSyncing = 0x01,
    /// Vehicle or Software Packages are being transferred.
    kTransferring = 0x02,
    /// Software Clusters are being updated in the vehicle.
    kUpdating = 0x03,
    /// An error occurred, campaign is being cancelled, reverting changes.
    kCancelling = 0x04,
    */ 
   static UInt8 getTransStateFlag(const Persistence::Ptr& per, UInt8 defaultValue)
   {
       const String FLAG{"TransferStateFlagField"};
       UInt8 uInt16DefaultValue = static_cast<UInt8>(defaultValue);
       return static_cast<UInt8>(per->GetValue(FLAG, uInt16DefaultValue));
   }
   static void setTransStateFlag(const Persistence::Ptr& per, UInt8 defaultValue)
   {
       const String FLAG{"TransferStateFlagField"};
       std::ignore = per->StoreValue(FLAG, static_cast<UInt16>(defaultValue));
   }
    
   //xbxb add for RequestedPackage name
   static String getRequestedPackage(const Persistence::Ptr& per, const String& defaultValue)
   {
       const String PACKAGEPATH{"RequestedPackage"};
       return per->GetValue(PACKAGEPATH, defaultValue);
   }
   static void setRequestedPackage(const Persistence::Ptr& per, const String& value)
   {
       const String PACKAGEPATH{"RequestedPackage"};
       std::ignore = per->StoreValue(PACKAGEPATH, value);
   }



    static void setStartRevertFlag(const Persistence::Ptr& per, Bool value)
    {
        const String FLAG{"StartRevertFlagField"};
        std::ignore = per->StoreValue(FLAG, static_cast<UInt16>(value));
    }
    static Bool getStartRevertFlag(const Persistence::Ptr& per, Bool defaultValue)
    {
        const String FLAG{"StartRevertFlagField"};
        UInt16 uInt16DefaultValue = static_cast<UInt16>(defaultValue);
        return static_cast<Bool>(per->GetValue(FLAG, uInt16DefaultValue));
    }
    static void setStartActivateFlag(const Persistence::Ptr& per, Bool value)
    {
        const String FLAG{"StartActivateFlagField"};
        std::ignore = per->StoreValue(FLAG, static_cast<UInt16>(value));
    }
    static Bool getStartActivateFlag(const Persistence::Ptr& per, Bool defaultValue)
    {
        const String FLAG{"StartActivateFlagField"};
        UInt16 uInt16DefaultValue = static_cast<UInt16>(defaultValue);
        return static_cast<Bool>(per->GetValue(FLAG, uInt16DefaultValue));
    }

    static void setOTAState(const Persistence::Ptr& per, UInt16 value)
    {
        const String FLAG{"OtaStateField"};
        std::ignore = per->StoreValue(FLAG, value);
    }

    static UInt16 getOTAState(const Persistence::Ptr& per, UInt16 defaultValue)
    {
        const String FLAG{"OtaStateField"};
        return per->GetValue(FLAG, defaultValue);
    }

    static void setOTAErrorCode(const Persistence::Ptr& per, UInt16 value)
    {
        const String FLAG{"OtaErrorCodeField"};
        std::ignore = per->StoreValue(FLAG, value);
    }

    static UInt16 getOTAErrorCode(const Persistence::Ptr& per, UInt16 defaultValue)
    {
        const String FLAG{"OtaErrorCodeField"};
        return per->GetValue(FLAG, defaultValue);
    }

    static void setDoingCampaignFlag(const Persistence::Ptr& per, Bool value)
    {
        const String CAMPAIGN{"DoingCampaignFlagField"};
        std::ignore = per->StoreValue(CAMPAIGN, static_cast<UInt16>(value));
    }
    static Bool getDoingCampaignFlag(const Persistence::Ptr& per, Bool defaultValue)
    {
        const String CAMPAIGN{"DoingCampaignFlagField"};
        UInt16 uInt16DefaultValue = static_cast<UInt16>(defaultValue);
        return static_cast<Bool>(per->GetValue(CAMPAIGN, uInt16DefaultValue));
    }
    static String getPackagePath(const Persistence::Ptr& per, const String& defaultValue)
    {
        const String PACKAGEPATH{"PackagePathField"};
        return per->GetValue(PACKAGEPATH, defaultValue);
    }
    static void setPackagePath(const Persistence::Ptr& per, const String& value)
    {
        const String PACKAGEPATH{"PackagePathField"};
        std::ignore = per->StoreValue(PACKAGEPATH, value);
    }

    static Bool getSecurityCheckSwitchFlag(const Persistence::Ptr& per, Bool defaultValue)
    {
        const String FLAG{"SecurityCheckSwitchFlagField"};
        UInt16 uInt16DefaultValue = static_cast<UInt16>(defaultValue);
        return static_cast<Bool>(per->GetValue(FLAG, uInt16DefaultValue));
    }

    static void setSecurityCheckSwitchFlag(const Persistence::Ptr& per, Bool value)
    {
        const String FLAG{"SecurityCheckSwitchFlagField"};
        std::ignore = per->StoreValue(FLAG, static_cast<UInt16>(value));
    }

    static Bool getVersionCheckSwitchFlag(const Persistence::Ptr& per, Bool defaultValue)
    {
        const String FLAG{"VersionCheckSwitchFlagField"};
        UInt16 uInt16DefaultValue = static_cast<UInt16>(defaultValue);
        return static_cast<Bool>(per->GetValue(FLAG, uInt16DefaultValue));
    }

    static void setVersionCheckSwitchFlag(const Persistence::Ptr& per, Bool value)
    {
        const String FLAG{"VersionCheckSwitchFlagField"};
        std::ignore = per->StoreValue(FLAG, static_cast<UInt16>(value));
    }

    // for test easily
    static Bool getSkipCheckVehicleConditionForTestFlag(const Persistence::Ptr& per, Bool defaultValue)
    {
        const String FLAG{"SkipCheckVehicleConditionForTestField"};
        UInt16 uInt16DefaultValue = static_cast<UInt16>(defaultValue);
        return static_cast<Bool>(per->GetValue(FLAG, uInt16DefaultValue));
    }

    // for test easily
    static Bool getSkipUpdateModeCheckForTestFlag(const Persistence::Ptr& per, Bool defaultValue)
    {
        const String FLAG{"SkipUpdateModeCheckForTestField"};
        UInt16 uInt16DefaultValue = static_cast<UInt16>(defaultValue);
        return static_cast<Bool>(per->GetValue(FLAG, uInt16DefaultValue));
    }

    static Bool getCheckVehicleConditionIndependentlyFlag(const Persistence::Ptr& per, Bool defaultValue)
    {
        const String FLAG{"CheckVehicleConditionIndependentlyField"};
        UInt16 uInt16DefaultValue = static_cast<UInt16>(defaultValue);
        return static_cast<Bool>(per->GetValue(FLAG, uInt16DefaultValue));
    }
    static void setCheckVehicleConditionIndependentlyFlag(const Persistence::Ptr& per, Bool value)
    {
        const String FLAG{"CheckVehicleConditionIndependentlyField"};
        std::ignore = per->StoreValue(FLAG, static_cast<UInt16>(value));
    }

    static Bool getVerifySignIndependentlyFlag(const Persistence::Ptr& per, Bool defaultValue)
    {
        const String FLAG{"VerifySignIndependentlyFlagField"};
        UInt16 uInt16DefaultValue = static_cast<UInt16>(defaultValue);
        return static_cast<Bool>(per->GetValue(FLAG, uInt16DefaultValue));
    }
    static void setVerifySignIndependentlyFlag(const Persistence::Ptr& per, Bool value)
    {
        const String FLAG{"VerifySignIndependentlyFlagField"};
        std::ignore = per->StoreValue(FLAG, static_cast<UInt16>(value));
    }

    static Bool getRebootIndependentlyAfterUpdateFlag(const Persistence::Ptr& per, Bool defaultValue)
    {
        const String FLAG{"RebootIndependentlyAfterUpdateFlagField"};
        UInt16 uInt16DefaultValue = static_cast<UInt16>(defaultValue);
        return static_cast<Bool>(per->GetValue(FLAG, uInt16DefaultValue));
    }
    static void setRebootIndependentlyAfterUpdateFlag(const Persistence::Ptr& per, Bool value)
    {
        const String FLAG{"RebootIndependentlyAfterUpdateFlagField"};
        std::ignore = per->StoreValue(FLAG, static_cast<UInt16>(value));
    }

    static Bool getRebootAfterActivateFlag(const Persistence::Ptr& per, Bool defaultValue)
    {
        const String FLAG{"RebootAfterActivateFlagField"};
        UInt16 uInt16DefaultValue = static_cast<UInt16>(defaultValue);
        return static_cast<Bool>(per->GetValue(FLAG, uInt16DefaultValue));
    }
    static void setRebootAfterActivateFlag(const Persistence::Ptr& per, Bool value)
    {
        const String FLAG{"RebootAfterActivateFlagField"};
        std::ignore = per->StoreValue(FLAG, static_cast<UInt16>(value));
    }

    static Bool getReportFinalSucceedFlag(const Persistence::Ptr& per, Bool defaultValue)
    {
        const String FLAG{"ReportFinalSucceedFlagField"};
        UInt16 uInt16DefaultValue = static_cast<UInt16>(defaultValue);
        return static_cast<Bool>(per->GetValue(FLAG, uInt16DefaultValue));
    }
    static void setReportFinalSucceedFlag(const Persistence::Ptr& per, Bool value)
    {
        const String FLAG{"ReportFinalSucceedFlagField"};
        std::ignore = per->StoreValue(FLAG, static_cast<UInt16>(value));
    }

    static Bool getEnableRollbackFlag(const Persistence::Ptr& per, Bool defaultValue)
    {
        const String FLAG{"EnableRollbackFlagField"};
        UInt16 uInt16DefaultValue = static_cast<UInt16>(defaultValue);
        return static_cast<Bool>(per->GetValue(FLAG, uInt16DefaultValue));
    }
    static void setEnableRollbackFlag(const Persistence::Ptr& per, Bool value)
    {
        const String FLAG{"EnableRollbackFlagField"};
        std::ignore = per->StoreValue(FLAG, static_cast<UInt16>(value));
    }

    static void setProgrammingDependencyCheckCounter(const Persistence::Ptr& per, UInt32 value)
    {
        const String FLAG{"DID_F0F3_ProgrammingDependencyCheckCounterField"};
        std::ignore = per->StoreValue(FLAG, value);
    }
    static UInt32 getProgrammingDependencyCheckCounter(const Persistence::Ptr& per, UInt32 defaultValue)
    {
        const String FLAG{"DID_F0F3_ProgrammingDependencyCheckCounterField"};
        return per->GetValue(FLAG, defaultValue);
    }
    static void setProgrammingAttemptsCounter(const Persistence::Ptr& per, UInt32 value)
    {
        const String FLAG{"DID_F0F1_ProgrammingAttemptsCounterField"};
        std::ignore = per->StoreValue(FLAG, value);
    }

    static UInt32 getProgrammingAttemptsCounter(const Persistence::Ptr& per, UInt32 defaultValue)
    {
        const String FLAG{"DID_F0F1_ProgrammingAttemptsCounterField"};
        return per->GetValue(FLAG, defaultValue);
    }

    static void setFingerPrintYear(const Persistence::Ptr& per, UInt8 value)
    {
        const String FLAG{"DID_F184_FingerPrintYearField"};
        std::ignore = per->StoreValue(FLAG, value);
    }

    static UInt8 getFingerPrintYear(const Persistence::Ptr& per, UInt8 defaultValue)
    {
        const String FLAG{"DID_F184_FingerPrintYearField"};
        return per->GetValue(FLAG, defaultValue);
    }

    static void setFingerPrintMonth(const Persistence::Ptr& per, UInt8 value)
    {
        const String FLAG{"DID_F184_FingerPrintMonthField"};
        std::ignore = per->StoreValue(FLAG, value);
    }
    static UInt8 getFingerPrintMonth(const Persistence::Ptr& per, UInt8 defaultValue)
    {
        const String FLAG{"DID_F184_FingerPrintMonthField"};
        return per->GetValue(FLAG, defaultValue);
    }

    static void setFingerPrintDay(const Persistence::Ptr& per, UInt8 value)
    {
        const String FLAG{"DID_F184_FingerPrintDayField"};
        std::ignore = per->StoreValue(FLAG, value);
    }

    static UInt8 getFingerPrintDay(const Persistence::Ptr& per, UInt8 defaultValue)
    {
        const String FLAG{"DID_F184_FingerPrintDayField"};
        return per->GetValue(FLAG, defaultValue);
    }

    static String getFingerprintData(const Persistence::Ptr& per, const String& defaultValue)
    {
        const String FINGERPRINT{"DID_F184_FingerPrintDataField"};
        return per->GetValue(FINGERPRINT, defaultValue);
    }

    static void setFingerprintData(const Persistence::Ptr& per, const String& value)
    {
        const String FINGERPRINT{"DID_F184_FingerPrintDataField"};
        std::ignore = per->StoreValue(FINGERPRINT, value);
    }

    static Bool getEnableOTAAutoReset(const Persistence::Ptr& per, Bool defaultValue)
    {
        const String FLAG{"EnableOTAAutoReset"};
        return per->GetValue(FLAG, defaultValue);
    }
    static void setEnableOTAAutoReset(const Persistence::Ptr& per, const Bool& value)
    {
        const String FLAG{"EnableOTAAutoReset"};
        std::ignore = per->StoreValue(FLAG, value);
    }

    static Bool getAutoDeletePackage(const Persistence::Ptr& per, Bool defaultValue)
    {
        const String FLAG{"AutoDeletePackage"};
        return per->GetValue(FLAG, defaultValue);
    }

    static void setNeedNotifyResultFlag(const Persistence::Ptr& per, Bool value)
    {
        const String FLAG{"NeedNotifyResult"};
        std::ignore = per->StoreValue(FLAG, static_cast<UInt16>(value));
    }
    static Bool getNeedNotifyResultFlag(const Persistence::Ptr& per, Bool defaultValue)
    {
        const String FLAG{"NeedNotifyResult"};
        UInt16 uInt16DefaultValue = static_cast<UInt16>(defaultValue);
        return static_cast<Bool>(per->GetValue(FLAG, uInt16DefaultValue));
    }
};

}  // namespace otaclient
}  // namespace bsw
}  // namespace bosch

#endif  //OTAPERSISTENCE_HPP
