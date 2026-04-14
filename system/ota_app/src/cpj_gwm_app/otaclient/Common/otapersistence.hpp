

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

namespace bosch
{
namespace bsw
{
namespace otaclient
{
using bosch::bsw::swupdate::per::Persistence;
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
        return static_cast<Bool>(per->GetValue(FLAG, static_cast<UInt16>(defaultValue)));
    }
    static void setStartRevertFlag(const Persistence::Ptr& per, Bool value)
    {
        const String FLAG{"StartRevertFlagField"};
        std::ignore = per->StoreValue(FLAG, static_cast<UInt16>(value));
    }
    static Bool getStartRevertFlag(const Persistence::Ptr& per, Bool defaultValue)
    {
        const String FLAG{"StartRevertFlagField"};
        return static_cast<Bool>(per->GetValue(FLAG, static_cast<UInt16>(defaultValue)));
    }
    // J6E this is simillar to StartUpdateFlag and StartRevertFlag, to tell otaclient what to do: update/revert/activate
    static void setStartActivateFlag(const Persistence::Ptr& per, Bool value)
    {
        const String FLAG{"StartActivateFlagField"};
        std::ignore = per->StoreValue(FLAG, static_cast<UInt16>(value));
    }
    static Bool getStartActivateFlag(const Persistence::Ptr& per, Bool defaultValue)
    {
        const String FLAG{"StartActivateFlagField"};
        const UInt16 uInt16DefaultValue = static_cast<UInt16>(defaultValue);
        return static_cast<Bool>(per->GetValue(FLAG, uInt16DefaultValue));
    }
    // J6E this is simillar to Wave3's StartActivateFlag, for scenario: SOC was reset during activate
    static void setActivatingFlag(const Persistence::Ptr& per, Bool value)
    {
        const String FLAG{"ActivatingFlagField"};
        std::ignore = per->StoreValue(FLAG, static_cast<UInt16>(value));
    }
    static Bool getActivatingFlag(const Persistence::Ptr& per, Bool defaultValue)
    {
        const String FLAG{"ActivatingFlagField"};
        const UInt16 uInt16DefaultValue = static_cast<UInt16>(defaultValue);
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
        return static_cast<Bool>(per->GetValue(CAMPAIGN, static_cast<UInt16>(defaultValue)));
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
        return static_cast<Bool>(per->GetValue(FLAG, static_cast<UInt16>(defaultValue)));
    }

    static void setSecurityCheckSwitchFlag(const Persistence::Ptr& per, Bool value)
    {
        const String FLAG{"SecurityCheckSwitchFlagField"};
        std::ignore = per->StoreValue(FLAG, static_cast<UInt16>(value));
    }

    static Bool getVersionCheckSwitchFlag(const Persistence::Ptr& per, Bool defaultValue)
    {
        const String FLAG{"VersionCheckSwitchFlagField"};
        return static_cast<Bool>(per->GetValue(FLAG, static_cast<UInt16>(defaultValue)));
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
        return static_cast<Bool>(per->GetValue(FLAG, static_cast<UInt16>(defaultValue)));
    }

    // for test easily
    static Bool getSkipUpdateModeCheckForTestFlag(const Persistence::Ptr& per, Bool defaultValue)
    {
        const String FLAG{"SkipUpdateModeCheckForTestField"};
        return static_cast<Bool>(per->GetValue(FLAG, static_cast<UInt16>(defaultValue)));
    }

    // 'independently' means the action would be done by diag or vflash, not OTAClient
    static Bool getCheckVehicleConditionIndependentlyFlag(const Persistence::Ptr& per, Bool defaultValue)
    {
        const String FLAG{"CheckVehicleConditionIndependentlyField"};
        return static_cast<Bool>(per->GetValue(FLAG, static_cast<UInt16>(defaultValue)));
    }
    static void setCheckVehicleConditionIndependentlyFlag(const Persistence::Ptr& per, Bool value)
    {
        const String FLAG{"CheckVehicleConditionIndependentlyField"};
        std::ignore = per->StoreValue(FLAG, static_cast<UInt16>(value));
    }

    static Bool getVerifySignIndependentlyFlag(const Persistence::Ptr& per, Bool defaultValue)
    {
        const String FLAG{"VerifySignIndependentlyFlagField"};
        return static_cast<Bool>(per->GetValue(FLAG, static_cast<UInt16>(defaultValue)));
    }
    static void setVerifySignIndependentlyFlag(const Persistence::Ptr& per, Bool value)
    {
        const String FLAG{"VerifySignIndependentlyFlagField"};
        std::ignore = per->StoreValue(FLAG, static_cast<UInt16>(value));
    }

    // 'independently' means the action would be done by diag or vflash, not OTAClient
    static Bool getRebootIndependentlyAfterUpdateFlag(const Persistence::Ptr& per, Bool defaultValue)
    {
        const String FLAG{"RebootIndependentlyAfterUpdateFlagField"};
        return static_cast<Bool>(per->GetValue(FLAG, static_cast<UInt16>(defaultValue)));
    }
    static void setRebootIndependentlyAfterUpdateFlag(const Persistence::Ptr& per, Bool value)
    {
        const String FLAG{"RebootIndependentlyAfterUpdateFlagField"};
        std::ignore = per->StoreValue(FLAG, static_cast<UInt16>(value));
    }

    static Bool getRebootAfterActivateFlag(const Persistence::Ptr& per, Bool defaultValue)
    {
        const String FLAG{"RebootAfterActivateFlagField"};
        return static_cast<Bool>(per->GetValue(FLAG, static_cast<UInt16>(defaultValue)));
    }
    static void setRebootAfterActivateFlag(const Persistence::Ptr& per, Bool value)
    {
        const String FLAG{"RebootAfterActivateFlagField"};
        std::ignore = per->StoreValue(FLAG, static_cast<UInt16>(value));
    }

    // For OTA, finish is triggered by Lion
    // For DoIP, finish is triggered automatically by OTAClient after activate
    static Bool getAutoFinishFlag(const Persistence::Ptr& per, Bool defaultValue)
    {
        const String FLAG{"AutoFinishFlagField"};
        return static_cast<Bool>(per->GetValue(FLAG, static_cast<UInt16>(defaultValue)));
    }
    static void setAutoFinishFlag(const Persistence::Ptr& per, Bool value)
    {
        const String FLAG{"AutoFinishFlagField"};
        std::ignore = per->StoreValue(FLAG, static_cast<UInt16>(value));
    }

    static Bool getReportFinalSucceedFlag(const Persistence::Ptr& per, Bool defaultValue)
    {
        const String FLAG{"ReportFinalSucceedFlagField"};
        return static_cast<Bool>(per->GetValue(FLAG, static_cast<UInt16>(defaultValue)));
    }
    static void setReportFinalSucceedFlag(const Persistence::Ptr& per, Bool value)
    {
        const String FLAG{"ReportFinalSucceedFlagField"};
        std::ignore = per->StoreValue(FLAG, static_cast<UInt16>(value));
    }

    static Bool getEnableRollbackFlag(const Persistence::Ptr& per, Bool defaultValue)
    {
        const String FLAG{"EnableRollbackFlagField"};
        return static_cast<Bool>(per->GetValue(FLAG, static_cast<UInt16>(defaultValue)));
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

    static String getFingerprintDataF0FF(const Persistence::Ptr& per, const String& defaultValue)
    {
        const String FINGERPRINT{"DID_F0FF_FingerPrintDataField"};
        return per->GetValue(FINGERPRINT, defaultValue);
    }

    static void setFingerprintDataF0FF(const Persistence::Ptr& per, const String& value)
    {
        const String FINGERPRINT{"DID_F0FF_FingerPrintDataField"};
        std::ignore = per->StoreValue(FINGERPRINT, value);
    }

    static String getPackageHashTemp(const Persistence::Ptr& per, const String& defaultValue)
    {
        const String FLAG{"PackageHashTempField"};
        return per->GetValue(FLAG, defaultValue);
    }

    static void setPackageHashTemp(const Persistence::Ptr& per, const String& value)
    {
        const String FLAG{"PackageHashTempField"};
        std::ignore = per->StoreValue(FLAG, value);
    }

    static String getPackageHashA(const Persistence::Ptr& per, const String& defaultValue)
    {
        const String FLAG{"PackageHashAField"};
        return per->GetValue(FLAG, defaultValue);
    }

    static void setPackageHashA(const Persistence::Ptr& per, const String& value)
    {
        const String FLAG{"PackageHashAField"};
        std::ignore = per->StoreValue(FLAG, value);
    }

    static String getPackageHashB(const Persistence::Ptr& per, const String& defaultValue)
    {
        const String FLAG{"PackageHashBField"};
        return per->GetValue(FLAG, defaultValue);
    }

    static void setPackageHashB(const Persistence::Ptr& per, const String& value)
    {
        const String FLAG{"PackageHashBField"};
        std::ignore = per->StoreValue(FLAG, value);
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
        return static_cast<Bool>(per->GetValue(FLAG, static_cast<UInt16>(defaultValue)));
    }
    
    // - add for resume feature for 38 service - file download flag
    // - File download start, set to true
    // - File download finished, set to false
    static void setFileDownloadFlag(const Persistence::Ptr& per, Bool value)
    {
        const String FLAG{"FileDownloadFlag"};
        std::ignore = per->StoreValue(FLAG, static_cast<UInt16>(value));
    }
    static Bool getFileDownloadFlag(const Persistence::Ptr& per, Bool defaultValue)
    {
        const String FLAG{"FileDownloadFlag"};
        return static_cast<Bool>(per->GetValue(FLAG, static_cast<UInt16>(defaultValue)));
    }

    // - add for resume feature during 36 service - file download flag
    // - Accumulate the size of 36 blocks already received
    static void setFileDownloadedSize(const Persistence::Ptr& per, UInt64 value)
    {
        const String FLAG{"FileDownloadedSize"};
        std::ignore = per->StoreValue(FLAG, value);
    }

    static UInt64 getFileDownloadedSize(const Persistence::Ptr& per, UInt64 defaultValue)
    {
        const String FLAG{"FileDownloadedSize"};
        return per->GetValue(FLAG, defaultValue);
    }

    // - test for system mode
    // enum class ModeType : UInt8
    // {
    //     kUpdate = 0,
    //     kNormal = 1,
    //     kInvalid = 0xFF,
    // };
    static void setSystemMode(const Persistence::Ptr& per, UInt8 value)
    {
        const String FLAG{"SystemMode"};
        std::ignore = per->StoreValue(FLAG, value);
    }

    static UInt8 getSystemMode(const Persistence::Ptr& per, UInt8 defaultValue)
    {
        const String FLAG{"SystemMode"};
        return per->GetValue(FLAG, defaultValue);
    }

    // - test for secure boot mode
    // enum class SecureBootMode : UInt8
    // {
    //     NonSecure = 0,
    //     Secure = 1,
    //     kInvalid = 0xFF,
    // };

    static UInt8 getSecureBootMode(const Persistence::Ptr& per, UInt8 defaultValue)
    {
        const String FLAG{"SecureBoot"};
        return per->GetValue(FLAG, defaultValue);
    }

    // - test for Dummy Security Container
    // enum class DummySecurityContainer : UInt8
    // {
    //     SecurityContainer = 0,
    //     DummySecurityContainer = 1,
    //     kInvalid = 0xFF,
    // };

    static UInt8 getDummySecurityContainer(const Persistence::Ptr& per, UInt8 defaultValue)
    {
        const String FLAG{"DummySecurityContainer"};
        return per->GetValue(FLAG, defaultValue);
    }
    
    // install progress read flow: 100 -> 98 -> reboot -> 100
    static Bool getInstallProgressRebootedFlag(const Persistence::Ptr& per, Bool defaultValue)
    {
        const String FLAG{"InstallProgressRebootedFlagField"};
        return static_cast<Bool>(per->GetValue(FLAG, static_cast<UInt16>(defaultValue)));
    }

    static void setInstallProgressRebootedFlag(const Persistence::Ptr& per, Bool value)
    {
        const String FLAG{"InstallProgressRebootedFlagField"};
        std::ignore = per->StoreValue(FLAG, static_cast<UInt16>(value));
    }
    
    // first 97
    static Bool getInstallFirst97(const Persistence::Ptr& per, Bool defaultValue)
    {
        const String FLAG{"InstallFirst97FlagField"};
        return static_cast<Bool>(per->GetValue(FLAG, static_cast<UInt16>(defaultValue)));
    }

    static void setInstallFirst97(const Persistence::Ptr& per, Bool value)
    {
        const String FLAG{"InstallFirst97FlagField"};
        std::ignore = per->StoreValue(FLAG, static_cast<UInt16>(value));
    }

    static Bool getInstallCompleted(const Persistence::Ptr& per, Bool defaultValue)
    {
        const String FLAG{"InstallCompletedFlagField"};
        return static_cast<Bool>(per->GetValue(FLAG, static_cast<UInt16>(defaultValue)));
    }

    static void setInstallCompleted(const Persistence::Ptr& per, Bool value)
    {
        const String FLAG{"InstallCompletedFlagField"};
        std::ignore = per->StoreValue(FLAG, static_cast<UInt16>(value));
    }

    static void setUpdateMD5Data(const Persistence::Ptr& per, const String& value)
    {
        const String FLAG{"RID_210_MD5DataField"};
        std::ignore = per->StoreValue(FLAG, value);
    }

    static String getUpdateMD5Data(const Persistence::Ptr& per, const String& defaultValue)
    {
        const String FLAG{"RID_210_MD5DataField"};
        return per->GetValue(FLAG, defaultValue);
    }
};

}  // namespace otaclient
}  // namespace bsw
}  // namespace bosch

#endif  //OTAPERSISTENCE_HPP
