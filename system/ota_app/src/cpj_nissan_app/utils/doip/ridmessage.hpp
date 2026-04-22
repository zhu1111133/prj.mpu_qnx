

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

/// @file         src/app/otaclient/Components/DiagProvider/inc/ridmessage.hpp
/// @brief
/// @copyright    Robert Bosch GmbH 2023
/// @author       XQU7SGH
/// @version
/// @remarks

#ifndef RIDMESSAGE_HPP
#define RIDMESSAGE_HPP

#include "udsmessage.hpp"
namespace bosch
{
namespace bsw
{
namespace otaclient
{
using swupdate::utl::Deserialzers;
using swupdate::utl::Serialzers;

static constexpr UInt8 SID_RID_31 = 0x31;
static constexpr UInt8 SID_RID_31_ACK = 0x71;
// RoutineControl
static constexpr UInt16 RID_PROGRAM_DEPENDENCY_CHECK = 0xFF01;
static constexpr UInt16 RID_SECURITY_SIGNATURE_VERIFY = 0xDD02;
static constexpr UInt16 RID_VERSION_INSTALLATION = 0xDD03;
static constexpr UInt16 RID_C000 = 0xC000;
static constexpr UInt16 RID_C001 = 0xC001;
static constexpr UInt16 RID_C002 = 0xC002;
static constexpr UInt16 RID_02A0_FOTA_STATUS = 0x02A0;
static constexpr UInt16 RID_02A2_SWITCH_AB_BANK = 0x02A2;
static constexpr UInt16 RID_FF06_SELF_CHECK = 0xFF06;
static constexpr UInt16 RID_02A4 = 0x02A4;

// RoutineControl

class RID_MessageBaseStart : public UDSMessage
{
public:
    explicit RID_MessageBaseStart(UInt16 rid)
        : UDSMessage{SID_RID_31}
        , m_start{0x01}
        , m_rid{rid}

    {
    }

protected:
    UInt8 m_start{0x01};
    UInt16 m_rid{};
};

class RID_MessageBaseStartAck : public UDSMessage
{
public:
    explicit RID_MessageBaseStartAck(UInt16 rid)
        : UDSMessage{SID_RID_31_ACK}
        , m_start{0x01}
        , m_rid{rid}
    {
    }

    Vector<UInt8> serialzeMsg() override
    {
        std::ignore = setValue(m_rid);
        std::ignore = setValue(m_start);
        return Serialzers::serialzeMsg();
    }

protected:
    UInt8 m_start{0x01};
    UInt16 m_rid{};
};

//////////////////////////////////////////////////////////////////////////////////////////////////

class SecurityVerifyStartAck : public RID_MessageBaseStartAck
{
public:
    enum class IndicatesType : UInt8
    {
        Successful = 0,
        ProcessSecureContainerHeader_FAIL = 0x01,
        VerifySecureHeaderCrc_FAIL = 0x02,
        ExtractSecureHeaderEcdsa_FAIL = 0x03,
        ExtractIvFromSecureHeader_FAIL = 0x04,
        ExtractContainerHashFromSecureHeader_FAIL = 0x05,
        SignatureVerifyResult_FAIL = 0x06,
        AesDecryptResult_FAIL
    };

    explicit SecurityVerifyStartAck(IndicatesType indicates)
        : RID_MessageBaseStartAck{RID_VERSION_INSTALLATION}
        , m_indicates{indicates}
    {
    }

    Vector<UInt8> serialzeMsg() override
    {
        std::ignore = setValue(m_indicates);
        return Serialzers::serialzeMsg();
    }

    Vector<UInt8> getPayload() override
    {
        std::ignore = setValue(m_indicates);
        return UDSMessage::getPayload();
    }

    uint8_t getIndicates() const
    {
        return static_cast<uint8_t>(m_indicates);
    }

private:
    IndicatesType m_indicates{IndicatesType::Successful};
};

class RID_DD03_VersionInstallationStart : public RID_MessageBaseStart
{
public:
    RID_DD03_VersionInstallationStart()
        : RID_MessageBaseStart{RID_VERSION_INSTALLATION}
    {
    }
    Vector<UInt8> serialzeMsg() override
    {
        std::ignore = setValue(m_sid);
        std::ignore = setValue(m_start);
        std::ignore = setValue(m_rid);
        return Serialzers::serialzeMsg();
    }
};

class RID_DD03_VersionInstallationStartAck : public RID_MessageBaseStartAck
{
public:
    enum class IndicatesType : UInt8
    {
        Successful = 0x00,
        Failure = 0x01,
        SignatureVerifyResult_FAIL = 0x02
    };
    explicit RID_DD03_VersionInstallationStartAck(IndicatesType indicates)
        : RID_MessageBaseStartAck{RID_VERSION_INSTALLATION}
        , m_indicates{indicates}
    {
    }
    Vector<UInt8> serialzeMsg() override
    {
        std::ignore = setValue(m_indicates);
        return Serialzers::serialzeMsg();
    }
    Vector<UInt8> getPayload() override
    {
        std::ignore = setValue(m_indicates);
        return UDSMessage::getPayload();
    }

private:
    IndicatesType m_indicates{IndicatesType::Successful};
};

class RID_DD02_SecuritySignatureVerifyStart : public RID_MessageBaseStart
{
public:
    RID_DD02_SecuritySignatureVerifyStart()
        : RID_MessageBaseStart{RID_SECURITY_SIGNATURE_VERIFY}
    {
    }

    Vector<UInt8> serialzeMsg() override
    {
        std::ignore = setValue(m_sid);
        std::ignore = setValue(m_start);
        std::ignore = setValue(m_rid);
        std::ignore = setValue(securitySignatureValue);
        return Serialzers::serialzeMsg();
    }

protected:
    bool parseMsg(const Vector<UInt8>& buffer) override
    {
        STUB;
        Bool bRet = Deserialzers::parseMsg(buffer);
        bRet = bRet && getValue(securitySignatureValue, buffer.size()); /* PRQA S 3230 EOF #RB_DEVIATION_PJ-W3_qacpp_3230 */
        return bRet;
    }

public:
    Vector<UInt8> securitySignatureValue{};
};

class RID_DD02_SecuritySignatureVerifyStartAck : public RID_MessageBaseStartAck
{
public:
    enum class IndicatesType : UInt8
    {
        Successful = 0x00,
        SupplierSignatureFails = 0x01,
        OEMSignatureFails = 0x02,
        KeysDoNotExist = 0x03,
    };

    explicit RID_DD02_SecuritySignatureVerifyStartAck(IndicatesType indicates)
        : RID_MessageBaseStartAck{RID_SECURITY_SIGNATURE_VERIFY}
        , m_indicates{indicates}
    {
    }
    Vector<UInt8> serialzeMsg() override
    {
        std::ignore = setValue(m_indicates);
        return Serialzers::serialzeMsg();
    }
    Vector<UInt8> getPayload() override
    {
        std::ignore = setValue(m_indicates);
        return UDSMessage::getPayload();
    }

private:
    IndicatesType m_indicates{IndicatesType::Successful};
};

class RID_FF01_ProgramDepedenceCheckStart : public RID_MessageBaseStart
{
public:
    RID_FF01_ProgramDepedenceCheckStart()
        : RID_MessageBaseStart{RID_PROGRAM_DEPENDENCY_CHECK}
    {
    }
/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
    Vector<UInt8> serialzeMsg() override
    {
        std::ignore = setValue(m_sid);
        std::ignore = setValue(m_start);
        std::ignore = setValue(m_rid);
        return Serialzers::serialzeMsg();
    }
};

class RID_FF01_ProgramDepedenceCheckStartAck : public RID_MessageBaseStartAck
{
public:
    enum class IndicatesType : UInt8
    {
        Successful = 0x00,
        VehicleStatusFail = 0x01,
        ProgramCounterFail = 0x02,
    };
    explicit RID_FF01_ProgramDepedenceCheckStartAck(IndicatesType indicates)
        : RID_MessageBaseStartAck{RID_PROGRAM_DEPENDENCY_CHECK}
        , m_indicates{indicates}
    {
    }
    Vector<UInt8> serialzeMsg() override
    {
        std::ignore = setValue(m_indicates);
        return Serialzers::serialzeMsg();
    }

    Vector<UInt8> getPayload() override
    {
        std::ignore = setValue(m_indicates);
        return UDSMessage::getPayload();
    }

private:
    IndicatesType m_indicates{IndicatesType::Successful};
};

class RID_C000_Start : public RID_MessageBaseStart
{
public:
    RID_C000_Start()
        : RID_MessageBaseStart{RID_C000}
    {
    }
    Vector<UInt8> serialzeMsg() override
    {
        std::ignore = setValue(m_sid);
        std::ignore = setValue(m_start);
        std::ignore = setValue(m_rid);
        return Serialzers::serialzeMsg();
    }
};

class RID_C000_StartAck : public RID_MessageBaseStartAck
{
public:
    enum class IndicatesType : UInt8
    {
        Successful = 0x20,
        Failure = 0x21,
        Inprogress = 0x22,
    };
    explicit RID_C000_StartAck(IndicatesType indicates)
        : RID_MessageBaseStartAck{RID_C000}
        , m_indicates{indicates}
    {
    }
    Vector<UInt8> serialzeMsg() override
    {
        std::ignore = setValue(m_indicates);
        return Serialzers::serialzeMsg();
    }
    Vector<UInt8> getPayload() override
    {
        std::ignore = setValue(m_indicates);
        return UDSMessage::getPayload();
    }

private:
    IndicatesType m_indicates{IndicatesType::Successful};
};

class RID_C001_Start : public RID_MessageBaseStart
{
public:
    RID_C001_Start()
        : RID_MessageBaseStart{RID_C001}
    {
    }
    Vector<UInt8> serialzeMsg() override
    {
        std::ignore = setValue(m_sid);
        std::ignore = setValue(m_start);
        std::ignore = setValue(m_rid);
        return Serialzers::serialzeMsg();
    }
};
class RID_C001_StartAck : public RID_MessageBaseStartAck
{
public:
    enum class IndicatesType : UInt8
    {
        Successful = 0x20,
        Failure = 0x21,
        Inprogress = 0x22,
    };
    explicit RID_C001_StartAck(IndicatesType indicates)
        : RID_MessageBaseStartAck{RID_C001}
        , m_indicates{indicates}
    {
    }
    Vector<UInt8> serialzeMsg() override
    {
        std::ignore = setValue(m_indicates);
        return Serialzers::serialzeMsg();
    }
    Vector<UInt8> getPayload() override
    {
        std::ignore = setValue(m_indicates);
        return UDSMessage::getPayload();
    }

private:
    IndicatesType m_indicates{IndicatesType::Successful};
};

class RID_C002_Start : public RID_MessageBaseStart
{
public:
    RID_C002_Start()
        : RID_MessageBaseStart{RID_C002}
    {
    }
    Vector<UInt8> serialzeMsg() override
    {
        std::ignore = setValue(m_sid);
        std::ignore = setValue(m_start);
        std::ignore = setValue(m_rid);
        return Serialzers::serialzeMsg();
    }
};

class RID_C002_StartAck : public RID_MessageBaseStartAck
{
public:
    enum class IndicatesType : UInt8
    {
        Successful = 0x20,
        Failure = 0x21,
        Inprogress = 0x22,
    };
    explicit RID_C002_StartAck(IndicatesType indicates)
        : RID_MessageBaseStartAck{RID_C002}
        , m_indicates{indicates}
    {
    }
    Vector<UInt8> serialzeMsg() override
    {
        std::ignore = setValue(m_indicates);
        return Serialzers::serialzeMsg();
    }
    Vector<UInt8> getPayload() override
    {
        std::ignore = setValue(m_indicates);
        return UDSMessage::getPayload();
    }

private:
    IndicatesType m_indicates{IndicatesType::Successful};
};

class RID_02A0_FotaStatus_Start : public RID_MessageBaseStart
{
public:
    RID_02A0_FotaStatus_Start()
        : RID_MessageBaseStart{RID_02A0_FOTA_STATUS}
    {
    }
    Vector<UInt8> serialzeMsg() override
    {
        std::ignore = setValue(m_sid);
        std::ignore = setValue(m_start);
        std::ignore = setValue(m_rid);
        return Serialzers::serialzeMsg();
    }
};

class RID_02A0_FotaStatus_StartAck : public RID_MessageBaseStartAck
{
public:
    enum class IndicatesType : UInt8
    {
        Successful = 0x20,
        Failure = 0x21,
        Inprogress = 0x22,
    };

    enum class FotaStatusType : UInt8
    {
        Idle = 0x00,
        InstallationInProgress = 0x01,
        CopyingInProgress = 0x02,
        VehicleConditionCheckInProgress = 0x03,
        ReadyForActivation = 0x04,
        SwitchInProgress = 0x05,
        RebootInProgress = 0x06,
        ComponentVersionCheckInpPogress = 0x07,
        ConfigurationInstallInProgress = 0x0A,
        ActivationComplete = 0x0B,
        ErrorDetected = 0x80,
        CancelInProgress = 0x81,
        UpdateErrorDetected = 0x82,
        RollBackInProgress = 0x83,
        RollbackComplete = 0x84
    };

    enum class FotaStatusChangeType : UInt8
    {
        BackToIdle = 0x00,
        CancelFOTASequence = 0x01,
        ChangeToCopyingInProgressFromInstallationInProgress = 0x02,
        ChangeToActivationComplete = 0x03,
        ChangeToCopyingInProgressFromIdle = 0x04
    };

    explicit RID_02A0_FotaStatus_StartAck(IndicatesType indicates, FotaStatusType fotaStatus)
        : RID_MessageBaseStartAck{RID_02A0_FOTA_STATUS}
        , m_indicates{indicates}
        , m_fotaStatus{fotaStatus}
    {
    }
    Vector<UInt8> serialzeMsg() override
    {
        std::ignore = setValue(m_indicates);
        std::ignore = setValue(m_fotaStatus);
        return Serialzers::serialzeMsg();
    }
    Vector<UInt8> getPayload() override
    {
        std::ignore = setValue(m_indicates);
        std::ignore = setValue(m_fotaStatus);
        return UDSMessage::getPayload();
    }

private:
    IndicatesType m_indicates{IndicatesType::Successful};
    FotaStatusType m_fotaStatus{FotaStatusType::Idle};
};

class RID_02A2_SwitchABBank_Start : public RID_MessageBaseStart
{
public:
    RID_02A2_SwitchABBank_Start()
        : RID_MessageBaseStart{RID_02A2_SWITCH_AB_BANK}
    {
    }
    Vector<UInt8> serialzeMsg() override
    {
        std::ignore = setValue(m_sid);
        std::ignore = setValue(m_start);
        std::ignore = setValue(m_rid);
        return Serialzers::serialzeMsg();
    }
};

class RID_02A2_SwitchAbBank_StartAck : public RID_MessageBaseStartAck
{
public:
    enum class IndicatesType : UInt8
    {
        Successful = 0x20,
        Failure = 0x21,
        Inprogress = 0x22,
    };

    enum class BankNumberType : UInt8
    {
        BankA = 0x01,
        BankB = 0x02,
    };
    explicit RID_02A2_SwitchAbBank_StartAck(IndicatesType indicates, BankNumberType bankNumber)
        : RID_MessageBaseStartAck{RID_02A2_SWITCH_AB_BANK}
        , m_indicates{indicates}
        , m_bankNumber{bankNumber}
    {
    }
    Vector<UInt8> serialzeMsg() override
    {
        std::ignore = setValue(m_indicates);
        std::ignore = setValue(m_bankNumber);
        return Serialzers::serialzeMsg();
    }
    Vector<UInt8> getPayload() override
    {
        std::ignore = setValue(m_indicates);
        std::ignore = setValue(m_bankNumber);
        return UDSMessage::getPayload();
    }

private:
    IndicatesType m_indicates{IndicatesType::Successful};
    BankNumberType m_bankNumber{BankNumberType::BankA};
};

class RID_FF06_SelfCheck_Start : public RID_MessageBaseStart
{
public:
    RID_FF06_SelfCheck_Start()
        : RID_MessageBaseStart{RID_FF06_SELF_CHECK}
    {
    }
    Vector<UInt8> serialzeMsg() override
    {
        std::ignore = setValue(m_sid);
        std::ignore = setValue(m_start);
        std::ignore = setValue(m_rid);
        return Serialzers::serialzeMsg();
    }
};

class RID_FF06_SelfCheck_StartAck : public RID_MessageBaseStartAck
{
public:
    enum class IndicatesType : UInt8
    {
        Successful = 0x10,
        Failure = 0x11,
        Inprogress = 0x12,
    };

    enum class SelfCheckResultType : UInt8
    {
        Passed = 0x00,
        Failed = 0x01,
    };

    explicit RID_FF06_SelfCheck_StartAck(IndicatesType indicates, SelfCheckResultType selfCheckResult)
        : RID_MessageBaseStartAck{RID_FF06_SELF_CHECK}
        , m_indicates{indicates}
        , m_selfCheckResult{selfCheckResult}
    {
    }
    Vector<UInt8> serialzeMsg() override
    {
        std::ignore = setValue(m_indicates);
        std::ignore = setValue(m_selfCheckResult);
        return Serialzers::serialzeMsg();
    }
    Vector<UInt8> getPayload() override
    {
        std::ignore = setValue(m_indicates);
        std::ignore = setValue(m_selfCheckResult);
        return UDSMessage::getPayload();
    }

private:
    IndicatesType m_indicates{IndicatesType::Successful};
    SelfCheckResultType m_selfCheckResult{SelfCheckResultType::Passed};
};

class RID_02A4_Start : public RID_MessageBaseStart
{
public:
    RID_02A4_Start()
        : RID_MessageBaseStart{RID_02A4}
    {
    }
    Vector<UInt8> serialzeMsg() override
    {
        std::ignore = setValue(m_sid);
        std::ignore = setValue(m_start);
        std::ignore = setValue(m_rid);
        return Serialzers::serialzeMsg();
    }
};

class RID_02A4_StartAck : public RID_MessageBaseStartAck
{
public:
    enum class IndicatesType : UInt8
    {
        Successful = 0x10,
        Failure = 0x11,
        Inprogress = 0x12,
    };

    explicit RID_02A4_StartAck(IndicatesType indicates)
        : RID_MessageBaseStartAck{RID_02A4}
        , m_indicates{indicates}
    {
    }
    Vector<UInt8> serialzeMsg() override
    {
        std::ignore = setValue(m_indicates);
        return Serialzers::serialzeMsg();
    }
    Vector<UInt8> getPayload() override
    {
        std::ignore = setValue(m_indicates);
        return UDSMessage::getPayload();
    }

private:
    IndicatesType m_indicates{IndicatesType::Successful};
};

}  // namespace otaclient
}  // namespace bsw
}  // namespace bosch

#endif  //RIDMESSAGE_HPP
