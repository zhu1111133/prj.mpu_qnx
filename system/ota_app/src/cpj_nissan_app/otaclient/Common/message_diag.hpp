

/// ==============================================================================
/// C O P Y R I G H T
/// ------------------------------------------------------------------------------
/// Copyright (c) 2023 by Robert Bosch GmbH. All rights reserved.
///
/// The reproduction, distribution and utilization of this file as
/// well as the communication of its contents to others without express
/// authorization is prohibited. Offenders will be held liable for the
/// payment of damages. All rights reserved in the event of the grant
/// of a patent, utility model or design.
/// ==============================================================================

/// @file         src/app/otaclient/Common/message_diag.hpp
/// @brief
/// @copyright    Robert Bosch GmbH 2023
/// @author       XQU7SGH
/// @version
/// @remarks

#ifndef MESSAGE_DIAG_HPP
#define MESSAGE_DIAG_HPP
#include "typesdefine.hpp"
#include "message.hpp"
#include "messageinfo.hpp"
#include "upgradehistory.hpp"

namespace bosch
{
namespace bsw
{
namespace otaclient
{
using swupdate::com::ErrorCode;
using swupdate::com::Message;
using swupdate::com::MessageInfo;
using swupdate::com::MsgId;
using swupdate::com::MsgType;

class MessageDiag : public Message
{
public:
    explicit MessageDiag(const MessageInfo& msgInfo)
        : Message{msgInfo}
    {
    }
};

class DiagRequestDownloadReq : public MessageDiag /*PRQA S 0204 EOF*/
{
public:
    DiagRequestDownloadReq()
        : MessageDiag{MessageInfo(MsgType::kPrcReq, MsgId::kDiagRequestDownload)}
        , m_fileSize{0}
        , m_filepath{""}
        , m_startAddress{0}

    {
    }
    String filepath() const
    {
        return m_filepath;
    }
    void setFilepath(const String& filepath)
    {
        m_filepath = filepath;
    }

    UInt64 fileSize() const
    {
        return m_fileSize;
    }
    void setFileSize(UInt64 filesize)
    {
        m_fileSize = filesize;
    }

    UInt64 startAddress() const
    {
        return m_startAddress;
    }
    void setStartAddress(UInt64 startAddress)
    {
        m_startAddress = startAddress;
    }

private:
    UInt64 m_fileSize;
    String m_filepath;
    UInt64 m_startAddress;
};

class DiagRequestFileReq : public MessageDiag /*PRQA S 0204 EOF*/
{
public:
    DiagRequestFileReq()
        : MessageDiag{MessageInfo(MsgType::kPrcReq, MsgId::kDiagRequestFile)}
        , m_fileSize{0}
        , m_filepath{""}
        , m_workMode{0}
        , m_dataFormat{0}

    {
    }
    String filepath() const
    {
        return m_filepath;
    }
    void setFilepath(const String& filepath)
    {
        m_filepath = filepath;
    }

    UInt64 fileSize() const
    {
        return m_fileSize;
    }
    void setFileSize(UInt64 filesize)
    {
        m_fileSize = filesize;
    }

    UInt16 workMode() const
    {
        return m_workMode;
    }

    void setWorkMode(UInt16 workmode)
    {
        m_workMode = workmode;
    }

    UInt8 dataFormat() const
    {
        return m_dataFormat;
    }

    void setdataFormat(UInt8 dataformat)
    {
        m_dataFormat = dataformat;
    }
private:
    UInt64 m_fileSize;
    String m_filepath;
    UInt16 m_workMode;
    UInt8  m_dataFormat;
};

class DiagRequestFileResumeReq : public MessageDiag /*PRQA S 0204 EOF*/
{
public:
    DiagRequestFileResumeReq()
        : MessageDiag{MessageInfo(MsgType::kPrcReq, MsgId::kDiagRequestFileResume)}
        , m_fileSize{0}
        , m_filepath{""}
        , m_dataForamt{0}

    {
    }
    String filepath() const
    {
        return m_filepath;
    }
    void setFilepath(const String& filepath)
    {
        m_filepath = filepath;
    }

    UInt64 fileSize() const
    {
        return m_fileSize;
    }
    void setFileSize(UInt64 filesize)
    {
        m_fileSize = filesize;
    }

    UInt8 dataFormat() const
    {
        return m_dataForamt;
    }
    void setDataFormat(UInt8 dataformat)
    {
        m_dataForamt = dataformat;
    }

private:
    UInt64 m_fileSize;
    String m_filepath;
    UInt8 m_dataForamt;
};

class DiagTransferDataReq : public MessageDiag
{
public:
    DiagTransferDataReq()
        : MessageDiag{MessageInfo(MsgType::kPrcReq, MsgId::kDiagTransferData)}
        , m_data{}

    {
    }

    // for fixing qacpp-6.2.0:4619
    void data() && = delete;
    const Vector<UInt8>& data() const&
    {
        return m_data;
    }
    void setData(const Vector<UInt8>& data)
    {
        m_data = data;
    }

    UInt8 blockCounter() const
    {
        return m_blockCounter;
    }
    void setBlockCounter(const UInt8 data)
    {
        m_blockCounter = data;
    }

private:
    UInt8 m_blockCounter{0};
    Vector<UInt8> m_data;
};

class DiagTransferExitReq : public MessageDiag
{
public:
    DiagTransferExitReq()
        : MessageDiag{MessageInfo(MsgType::kPrcReq, MsgId::kDiagTransferExit)}
    {
    }
};

class DiagRequestFileRes : public MessageDiag
{
public:
    DiagRequestFileRes(UInt16 workmode, UInt8 dataformat)
        : MessageDiag{MessageInfo(MsgType::kPrcRes, MsgId::kDiagRequestFile)}
        , m_filepath{""}
        , m_workmode{workmode}
        , m_dataformat{dataformat}

    {
    }
    String filepath() const
    {
        return m_filepath;
    }
    void setFilepath(const String& filepath)
    {
        m_filepath = filepath;
    }
    UInt16 workmode() const
    {
        return m_workmode;
    }

    UInt8 dataformat() const
    {
        return m_dataformat;
    }
private:
    String m_filepath;
    UInt16 m_workmode;
    UInt8  m_dataformat;
};

class DiagRequestFileResumeRes : public MessageDiag
{
public:
    DiagRequestFileResumeRes(UInt64 fileposition, UInt8 dataformat)
        : MessageDiag{MessageInfo(MsgType::kPrcRes, MsgId::kDiagRequestFileResume)}
        , m_filepath{""}
        , m_fileposition{fileposition}
        , m_dataformat{dataformat}

    {
    }
    String filepath() const
    {
        return m_filepath;
    }
    void setFilepath(const String& filepath)
    {
        m_filepath = filepath;
    }

    UInt64 fileposition() const
    {
        return m_fileposition;
    }

    UInt8 dataformat() const
    {
        return m_dataformat;
    }

private:
    String m_filepath;
    UInt64 m_fileposition;
    UInt8 m_dataformat;
};

class DiagRequestDownloadRes : public MessageDiag
{
public:
    DiagRequestDownloadRes(UInt64 startAddress = 0)
        : MessageDiag{MessageInfo(MsgType::kPrcRes, MsgId::kDiagRequestDownload)}
        , m_filepath{""}
        , m_startAddress{startAddress}

    {
    }
    String filepath() const
    {
        return m_filepath;
    }
    void setFilepath(const String& filepath)
    {
        m_filepath = filepath;
    }

    UInt64 startAddress() const
    {
        return m_startAddress;
    }

private:
    String m_filepath;
    UInt64 m_startAddress;
};


class DiagTransferDataRes : public MessageDiag
{
public:
    explicit DiagTransferDataRes(UInt8 blockCounter)
        : MessageDiag{MessageInfo(MsgType::kPrcRes, MsgId::kDiagTransferData)}
        , m_data{}
        , m_blockCounter{blockCounter}

    {
    }

    // for fixing qacpp-6.2.0:4619
    void data() && = delete;
    const Vector<UInt8>& data() const&
    {
        return m_data;
    }
    void setData(const Vector<UInt8>& data)
    {
        m_data = data;
    }

    UInt8 blockCounter() const
    {
        return m_blockCounter;
    }

private:
    Vector<UInt8> m_data;
    UInt8 m_blockCounter{0};
};

class DiagTransferExitRes : public MessageDiag
{
public:
    DiagTransferExitRes()
        : MessageDiag{MessageInfo(MsgType::kPrcRes, MsgId::kDiagTransferExit)}
    {
    }
};

class DiagUpgradeStartReq : public MessageDiag
{
    /* PRQA S 2008 EOF #RB_DEVIATION_PJ-W3_qacpp_2008 */
public:
    DiagUpgradeStartReq(Bool checkVehicleConditionIndependently, Bool verifySignIndependently, Bool rebootIndependently, Bool rebootAfterActivate, Bool autoFinish, String packagepath)
        : MessageDiag{MessageInfo(MsgType::kPrcReq, MsgId::kDiagUpgradeStart)}
        , m_checkVehicleConditionIndependentlyFlag{checkVehicleConditionIndependently}
        , m_verifySignIndependentlyFlag{verifySignIndependently}
        , m_rebootIndependentlyAfterUpdateFlag{rebootIndependently}
        , m_rebootAfterActivateFlag{rebootAfterActivate}
        , m_autoFinishFlag{autoFinish}
        , m_packagepath(std::move(packagepath))
    {
    }
    Bool getCheckVehicleConditionIndependentlyFlag() const { return m_checkVehicleConditionIndependentlyFlag; }  // DoIp case would call check vehicle condition independently, then call upgrade, while OTA case would do check vehicle condition and upgrade together.
    Bool getVerifySignIndependentlyFlag() const { return m_verifySignIndependentlyFlag; }                        // DoIp case would call verify signature independently, then call upgrade, while OTA case would do verification and upgrade together.
    Bool getRebootIndependentlyAfterUpdateFlag() const { return m_rebootIndependentlyAfterUpdateFlag; }          // DoIp case would reboot system after UPDATE finishes independently, for this case, OTAClient does not need to reboot system.
    Bool getRebootAfterActivateFlag() const { return m_rebootAfterActivateFlag; }                                // DoIp case: the vflash/tester does not reboot system after ACTIVATE finishes. WORKAROUND: reboot system in OTAClient. While OTA case, CarOTA would trigger clearDtc and we reboot system in that function.
    Bool getAutoFinishFlag() const { return m_autoFinishFlag; }                                                  // DoIp case: OTAClient would activate after reboot automatically, OTA case: activate is trigger by Lion
    String getPackagePath() const { return m_packagepath; }

private:
    Bool m_checkVehicleConditionIndependentlyFlag;
    Bool m_verifySignIndependentlyFlag;
    Bool m_rebootIndependentlyAfterUpdateFlag;
    Bool m_rebootAfterActivateFlag;
    Bool m_autoFinishFlag;
    String m_packagepath;
};

class DiagUpgradeStartRes : public MessageDiag
{
public:
    DiagUpgradeStartRes()
        : MessageDiag{MessageInfo(MsgType::kPrcRes, MsgId::kDiagUpgradeStart)}
    {
    }

private:
};

class DiagGetVehicleStatusReq : public MessageDiag
{
public:
    DiagGetVehicleStatusReq()
        : MessageDiag{MessageInfo(MsgType::kPrcReq, MsgId::kDiagVehicleStatusCheck)}
    {
    }
    ~DiagGetVehicleStatusReq() override = default;
};

class DiagGetVehicleStatusRes : public MessageDiag
{
public:
    explicit DiagGetVehicleStatusRes(Bool vehicleStatus)
        : MessageDiag{MessageInfo(MsgType::kPrcRes, MsgId::kDiagVehicleStatusCheck)}
        , m_vehicleStatus{vehicleStatus}
    {
    }
    Bool getVehicleStatus() const
    {
        return m_vehicleStatus;
    }
private:
    Bool m_vehicleStatus{false};
};

class STMDiagUpgradeStartRes : public MessageDiag
{
public:
    STMDiagUpgradeStartRes()
        : MessageDiag{MessageInfo(MsgType::kPrcRes, MsgId::kStmEnterUpdateMode)}
    {
    }

private:
};

class DiagGetResultInd : public MessageDiag
{
public:
    using DiagGetResultDef = enum class DiagGetResultDef : UInt8  /// install status
    {
        kInstallSucceed = 0x00,  // install successed
        kOtherFailures = 0x01,   // other failures
        kInstalling = 0x02,      // is installing
        kVerifying = 0x03,       // is being verified
        kInstallFailed = 0x04,   // install failed
        kVerifyFailed = 0x05,
        kInvalid = 0xFF,  // invalid value
    };
    DiagGetResultInd(DiagGetResultDef status, UInt8 progress)
        : MessageDiag{MessageInfo(MsgType::kEvtInd, MsgId::kDiagGetResultInd)}
        , m_installStatus{status}
        , m_installProgress{progress}
    {
    }
    static String str(DiagGetResultDef result)
    {
        std::stringstream out;
        /* PRQA S 2328 EOF # RB_DEVIATION_PJ-W3_qacpp_2328 */
        static Map<DiagGetResultDef, String> resultStrMap{
            {DiagGetResultDef::kInstallSucceed, "kInstallSucceed"},
            {DiagGetResultDef::kOtherFailures, "kOtherFailures"},
            {DiagGetResultDef::kInstalling, "kInstalling"},
            {DiagGetResultDef::kVerifying, "kVerifying"},
            {DiagGetResultDef::kInstallFailed, "kInstallFailed"},
            {DiagGetResultDef::kVerifyFailed, "kVerifyFailed"},
            {DiagGetResultDef::kInvalid, "kInvalid"},
        };

        if (resultStrMap.count(result) != 0) {
            out << resultStrMap[result];
        }

        else {
            out << "need defined in " << __builtin_FILE();
        }
        /* PRQA S 2976 EOF #RB_DEVIATION_PJ-W3_qacpp_2976 */
        return out.str();
    }

    DiagGetResultDef installStatus() const
    {
        return m_installStatus;
    }
    void setInstallStatus(DiagGetResultDef installStatus)
    {
        DiagGetResultInd::m_installStatus = installStatus;
    }
    UInt8 installProgress() const
    {
        return m_installProgress;
    }
    void setInstallProgress(UInt8 installProgress)
    {
        DiagGetResultInd::m_installProgress = installProgress;
    }

private:
    DiagGetResultDef m_installStatus{DiagGetResultDef::kInvalid};
    UInt8 m_installProgress{0xFF};
};

class DiagFOTAStatus  : public MessageDiag
{
public:
    using DiagFOTAStatusDef = enum class DiagFOTAStatusDef : UInt8  /// install status
    {
        kIdle = 0x00,
        kInstallationInProgress = 0x01,
        kCopyingInProgress = 0x02,
        kVehicleConditionCheckInProgress = 0x03,
        kReadyForActivation = 0x04,
        kSwitchInProgress = 0x05,
        kRebootInProgress = 0x06,
        kComponentVersionCheckInProgress = 0x07,
        kConfigurationInstallInProgress = 0x0A,
        kActivationComplete = 0x0B,
        kErrorDetected = 0x80,
        kCancelInProgress = 0x81,
        kUpdateErrorDetected = 0x82,
        kRollBackInProgress = 0x83,
        kRollbackComplete = 0x84
    };
    DiagFOTAStatus(DiagFOTAStatusDef FOTAStatus)
        : MessageDiag{MessageInfo(MsgType::kEvtInd, MsgId::kGetFOTAStatus)}
        , m_FOTAStatus{FOTAStatus}
    {
    }
    static String str(DiagFOTAStatusDef result)
    {
        std::stringstream out;
        /* PRQA S 2328 EOF # RB_DEVIATION_PJ-W3_qacpp_2328 */
        static Map<DiagFOTAStatusDef, String> resultStrMap{
            {DiagFOTAStatusDef::kIdle                           , "kIdle"                           },
            {DiagFOTAStatusDef::kInstallationInProgress         , "kInstallationInProgress"         },
            {DiagFOTAStatusDef::kCopyingInProgress              , "kCopyingInProgress"              },
            {DiagFOTAStatusDef::kVehicleConditionCheckInProgress, "kVehicleConditionCheckInProgress"},
            {DiagFOTAStatusDef::kReadyForActivation             , "kReadyForActivation"             },
            {DiagFOTAStatusDef::kSwitchInProgress               , "kSwitchInProgress"               },
            {DiagFOTAStatusDef::kRebootInProgress               , "kRebootInProgress"               },
            {DiagFOTAStatusDef::kComponentVersionCheckInProgress, "kComponentVersionCheckInProgress"},
            {DiagFOTAStatusDef::kConfigurationInstallInProgress , "kConfigurationInstallInProgress" },
            {DiagFOTAStatusDef::kActivationComplete             , "kActivationComplete"             },
            {DiagFOTAStatusDef::kErrorDetected                  , "kErrorDetected"                  },
            {DiagFOTAStatusDef::kCancelInProgress               , "kCancelInProgress"               },
            {DiagFOTAStatusDef::kUpdateErrorDetected            , "kUpdateErrorDetected"            },
            {DiagFOTAStatusDef::kRollBackInProgress             , "kRollBackInProgress"             },
            {DiagFOTAStatusDef::kRollbackComplete               , "kRollbackComplete"               },
        };

        if (resultStrMap.count(result) != 0) {
            out << resultStrMap[result];
        }
        else {
            out << "need defined in " << __builtin_FILE();
        }
        /* PRQA S 2976 EOF #RB_DEVIATION_PJ-W3_qacpp_2976 */
        return out.str();
    }

    DiagFOTAStatusDef getFOTAStatus() const
    {
        return m_FOTAStatus;
    }
    void setFOTAStatus(DiagFOTAStatusDef FOTAStatus)
    {
        DiagFOTAStatus::m_FOTAStatus = FOTAStatus;
    }

private:
    DiagFOTAStatusDef m_FOTAStatus{DiagFOTAStatusDef::kIdle};
};

class DiagVerifyReq : public MessageDiag
{
public:
    explicit DiagVerifyReq(const Vector<UInt8>& securitySignatureValue)
        : MessageDiag{MessageInfo(MsgType::kPrcReq, MsgId::kDiagVerifyCheck)}
        , m_securitySignatureValue{securitySignatureValue}
    {
    }

    /* PRQA S 4024 EOF #RB_DEVIATION_PJ-W3_qacpp_4024 */
    void getSecuritySignatureValue() && = delete;
    Vector<UInt8>& getSecuritySignatureValue() &
    {
        return m_securitySignatureValue;
    }

private:
    Vector<UInt8> m_securitySignatureValue;
};

class DiagVerifyRes : public MessageDiag
{
public:
    explicit DiagVerifyRes(Bool verifyResult)
        : MessageDiag{MessageInfo(MsgType::kPrcRes, MsgId::kDiagSecurityVerify)}
        , m_verifyResult{verifyResult}
    {
    }
    Bool getVerifyResult() const
    {
        return m_verifyResult;
    }

public:
    Bool m_verifyResult{false};
};

class DiagSecurityVerifyReq : public MessageDiag
{
public:
    DiagSecurityVerifyReq()
        : MessageDiag{MessageInfo(MsgType::kPrcReq, MsgId::kDiagSecurityVerify)}
    {
    }
    ~DiagSecurityVerifyReq() override = default;
};

class DiagSecurityVerifyRes : public MessageDiag
{
public:
    enum class SecurityVerifyResult : uint8_t {
        E_SUCCESS = 0,
        E_ProcessSecureContainerHeader_FAIL,
        E_VerifySecureHeaderCrc_FAIL,
        E_ExtractSecureHeaderEcdsa_FAIL,
        E_ExtractIvFromSecureHeader_FAIL,
        E_ExtractContainerHashFromSecureHeader_FAIL,
        E_SignatureVerifyResult_FAIL,
        E_AesDecryptResult_FAIL
    };
    explicit DiagSecurityVerifyRes(SecurityVerifyResult securityVerifyResult)
        : MessageDiag{MessageInfo(MsgType::kPrcRes, MsgId::kDiagSecurityVerify)}
        , m_securityVerifyResult{securityVerifyResult}
    {
    }
    SecurityVerifyResult getSecurityVerifyResult() const
    {
        return m_securityVerifyResult;
    }
    void setSecurityVerifyResult(const SecurityVerifyResult& verifyResult)
    {
        m_securityVerifyResult = verifyResult;
    }
private:
    SecurityVerifyResult m_securityVerifyResult{SecurityVerifyResult::E_SUCCESS};
};

class DiagFileTransferUploadReq : public MessageDiag
{
public:
    DiagFileTransferUploadReq()
        : MessageDiag{MessageInfo(MsgType::kPrcReq, MsgId::kDiagSlaveFileTransferUpload)}
        , m_filepath{""}

    {
    }
    String filepath() const
    {
        return m_filepath;
    }
    void setFilepath(const String& filepath)
    {
        m_filepath = filepath;
    }

private:
    String m_filepath;
};

class DiagFileTransferUploadRes : public MessageDiag
{
public:
    explicit DiagFileTransferUploadRes(UInt64 filesize)
        : MessageDiag{MessageInfo(MsgType::kPrcRes, MsgId::kDiagSlaveFileTransferUpload)}
        , m_fileSize{filesize}
    {
    }

    UInt64 fileSize() const
    {
        return m_fileSize;
    }

private:
    UInt64 m_fileSize{0};
};
class DiagFileTransferDeleteReq : public MessageDiag
{
public:
    DiagFileTransferDeleteReq()
        : MessageDiag{MessageInfo(MsgType::kPrcReq, MsgId::kDiagSlaveFileTransferDelete)}
        , m_filepath{""}

    {
    }
    void filepath() && = delete;
    const String& filepath() const&
    {
        return m_filepath;
    }
    void setFilepath(const String& filepath)
    {
        m_filepath = filepath;
    }

private:
    String m_filepath;
};
class DiagFileTransferDeleteRes : public MessageDiag
{
public:
    explicit DiagFileTransferDeleteRes(Bool deleteResult)
        : MessageDiag{MessageInfo(MsgType::kPrcRes, MsgId::kDiagSlaveFileTransferDelete)}
        , m_deleteResult{deleteResult}
    {
    }
    Bool getdeleteResult() const
    {
        return m_deleteResult;
    }

public:
    Bool m_deleteResult{true};
};

class DiagFileTransferDataReq : public MessageDiag
{
public:
    DiagFileTransferDataReq()
        : MessageDiag{MessageInfo(MsgType::kPrcReq, MsgId::kDiagSlaveFileTransferData)}

    {
    }

    UInt64 blockCounter() const
    {
        return m_blockCounter;
    }
    void setblockCounter(UInt64 blockCounter)
    {
        m_blockCounter = blockCounter;
    }

private:
    UInt64 m_blockCounter{0};
};
class DiagFileTransferDataRes : public MessageDiag
{
public:
    DiagFileTransferDataRes(const Vector<UInt8>& data, UInt64 blockCounter)
        : MessageDiag{MessageInfo(MsgType::kPrcRes, MsgId::kDiagSlaveFileTransferData)}
        , m_data{data}
        , m_blockCounter{blockCounter}
    {
    }

    UInt64 blockCounter() const
    {
        return m_blockCounter;
    }

    // for fixing qacpp-6.2.0:4619
    void data() && = delete;
    const Vector<UInt8>& data() const&
    {
        return m_data;
    }

private:
    Vector<UInt8> m_data;
    UInt64 m_blockCounter{0};
};
class DiagFileTransferExitReq : public MessageDiag
{
public:
    DiagFileTransferExitReq()
        : MessageDiag{MessageInfo(MsgType::kPrcReq, MsgId::kDiagSlaveFileTransferExit)}
    {
    }
};

class DiagFileTransferExitRes : public MessageDiag
{
public:
    explicit DiagFileTransferExitRes(Bool eixtResult)
        : MessageDiag{MessageInfo(MsgType::kPrcRes, MsgId::kDiagSlaveFileTransferExit)}
        , m_eixtResult{eixtResult}
    {
    }
    Bool geteixtResult() const
    {
        return m_eixtResult;
    }

public:
    Bool m_eixtResult{true};
};

class DiagGetActiveBootChainReq : public MessageDiag
{
public:
    explicit DiagGetActiveBootChainReq()
        : MessageDiag{MessageInfo(MsgType::kPrcReq, MsgId::kDiagGetActiveBootChain)}
    {
    }
};

class DiagGetActiveBootChainRes : public MessageDiag
{
public:
    explicit DiagGetActiveBootChainRes(const String& activeBootChain)
        : MessageDiag{MessageInfo(MsgType::kPrcRes, MsgId::kDiagGetActiveBootChain)}
        , m_activeBootChain(activeBootChain)
    {
    }

    // for fixing qacpp-6.2.0:4619
    void getActiveBootChain() && = delete;
    const String& getActiveBootChain() const&
    {
        return m_activeBootChain;
    }

private:
    String m_activeBootChain;
};

class DiagSetActiveBootChainReq : public MessageDiag
{
public:
    explicit DiagSetActiveBootChainReq(const UInt8& input)
        : MessageDiag{MessageInfo(MsgType::kPrcReq, MsgId::kDiagSetActiveBootChain)}
        , m_input(input)
    {
    }

    // for fixing qacpp-6.2.0:4619
    void getInputBootChain() && = delete;

    // return Horizon input value (0 or 1)
    const UInt8& getInputBootChain() const&
    {
        // convert from Nissan input to Horizon input
        return (m_input == 0x02 ? 0x01 : 0x00);
    }

private:
    UInt8 m_input;
};

class DiagSetActiveBootChainRes : public MessageDiag
{
public:
    explicit DiagSetActiveBootChainRes(const Bool& result, const UInt8& activeBank)
        : MessageDiag{MessageInfo(MsgType::kPrcRes, MsgId::kDiagSetActiveBootChain)}
        , m_result(result)
        , m_activeBank(activeBank)
    {
    }

    // for fixing qacpp-6.2.0:4619
    void getResult() && = delete;
    const Bool& getResult() const&
    {
        return m_result;
    }

    // for fixing qacpp-6.2.0:4619
    void getActiveBank() && = delete;

    // return Horizon input value (0 or 1)
    const UInt8& getActiveBank() const&
    {
        return m_activeBank;
    }

private:
    Bool m_result;
    UInt8 m_activeBank;
};

}  // namespace otaclient
}  // namespace bsw
}  // namespace bosch
#endif  //MESSAGE_DIAG_HPP
