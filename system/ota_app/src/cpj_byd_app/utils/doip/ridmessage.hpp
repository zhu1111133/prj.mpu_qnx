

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

// PRQA S 2442, 5003 EOF 
// 2442 # Lambda return type deduction enables efficient logging chaining
// 5003 # STUB macro expands to project-internal identifiers, widely used legacy code, refactoring prohibitive
namespace bosch
{
namespace bsw
{
namespace otaclient
{
using swupdate::utl::Deserialzers;
using swupdate::utl::Serialzers;

constexpr UInt8 SID_RID_31 = 0x31;
constexpr UInt8 SID_RID_31_ACK = 0x71;
// RoutineControl
constexpr UInt16 RID_PROGRAM_DEPENDENCY_CHECK = 0x0203;
constexpr UInt16 RID_SECURITY_SIGNATURE_VERIFY = 0xDD02;
constexpr UInt16 RID_VERSION_INSTALLATION = 0xFF12;
constexpr UInt16 RID_SOFTWARE_INSTALL_PROGRESS_CHECK = 0xFF13;
constexpr UInt16 RID_SOFTWARE_INSTALL_STATUS_CHECK = 0xFF14;
constexpr UInt16 RID_FILE_MD5_VALIDATION = 0xFF11;
constexpr UInt16 RID_DIGITAL_SIGNATURE = 0x0204;
constexpr UInt16 RID_ENCRYPTION_FACTOR_DISTRIBUTION = 0xFF15;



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

/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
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
/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
    Vector<UInt8> serialzeMsg() override
    {
        std::ignore = setValue(m_indicates);
        return Serialzers::serialzeMsg();
    }
/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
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
class RID_FF12_VersionInstallationStart : public RID_MessageBaseStart
{
public:
    RID_FF12_VersionInstallationStart()
        : RID_MessageBaseStart{RID_VERSION_INSTALLATION}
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

class RID_FF12_VersionInstallationStartAck : public RID_MessageBaseStartAck
{
public:
    enum class IndicatesType : UInt8
    {
        Successful = 0x00,
        Failure = 0x01,
        SignatureVerifyResult_FAIL = 0x02
    };
    explicit RID_FF12_VersionInstallationStartAck(IndicatesType indicates)
        : RID_MessageBaseStartAck{RID_VERSION_INSTALLATION}
        , m_indicates{indicates}
    {
    }
/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
    Vector<UInt8> serialzeMsg() override
    {
        std::ignore = setValue(m_indicates);
        return Serialzers::serialzeMsg();
    }
/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
    Vector<UInt8> getPayload() override
    {
        std::ignore = setValue(m_indicates);
        return UDSMessage::getPayload();
    }

private:
    IndicatesType m_indicates{IndicatesType::Successful};
};

class RID_FF13_SoftwareInstallProgressCheckStart : public RID_MessageBaseStart
{
public:
    RID_FF13_SoftwareInstallProgressCheckStart()
        : RID_MessageBaseStart{RID_SOFTWARE_INSTALL_PROGRESS_CHECK}
    {
    }
};
class RID_FF13_SoftwareInstallProgressCheckStartAck : public RID_MessageBaseStartAck
{
public:
    explicit RID_FF13_SoftwareInstallProgressCheckStartAck()
        : RID_MessageBaseStartAck{RID_SOFTWARE_INSTALL_PROGRESS_CHECK}
    {
    }
    Vector<UInt8> serialzeMsg() override
    {
        std::ignore = setValue(installProgress);
        return Serialzers::serialzeMsg();
    }
    Vector<UInt8> getPayload() override
    {
        std::ignore = setValue(installProgress);
        return UDSMessage::getPayload();
    }
    UInt8 installProgress{0x00};
};

class RID_FF14_SoftwareInstallStatusCheckStart : public RID_MessageBaseStart
{
public:
    RID_FF14_SoftwareInstallStatusCheckStart()
        : RID_MessageBaseStart{RID_SOFTWARE_INSTALL_STATUS_CHECK}
    {
    }
};
class RID_FF14_SoftwareInstallStatusCheckStartAck : public RID_MessageBaseStartAck
{
public:
    enum class IndicatesType : UInt8
    {
        Successful = 0x00,
        InProgress = 0x01,
        BackupSyncSuccessful = 0x02,
        Failure = 0x03,
    };
    explicit RID_FF14_SoftwareInstallStatusCheckStartAck()
        : RID_MessageBaseStartAck{RID_SOFTWARE_INSTALL_STATUS_CHECK}
    {
    }
    Vector<UInt8> serialzeMsg() override
    {
        std::ignore = setValue(installStatus);
        return Serialzers::serialzeMsg();
    }
    Vector<UInt8> getPayload() override
    {
        std::ignore = setValue(installStatus);
        return UDSMessage::getPayload();
    }
    IndicatesType installStatus{IndicatesType::Successful};
};

class RID_FF11_FileMD5ValidationStart : public RID_MessageBaseStart
{
public:
    RID_FF11_FileMD5ValidationStart()
        : RID_MessageBaseStart{RID_FILE_MD5_VALIDATION}
    {
    }

    Vector<UInt8> serialzeMsg() override
    {
        std::ignore = setValue(m_sid);
        std::ignore = setValue(m_start);
        std::ignore = setValue(m_rid);
        std::ignore = setValue(fileMD5Value);
        return Serialzers::serialzeMsg();
    }

protected:
    bool parseMsg(const Vector<UInt8>& buffer) override
    {
        STUB;
        Bool bRet = Deserialzers::parseMsg(buffer);
        bRet = bRet && getValue(fileMD5Value, buffer.size()); /* PRQA S 3230 EOF #RB_DEVIATION_PJ-W3_qacpp_3230 */
        return bRet;
    }

public:
    Vector<UInt8> fileMD5Value{};
};

class RID_FF11_FileMD5ValidationStartAck : public RID_MessageBaseStartAck
{
public:
    enum class IndicatesType : UInt8
    {
        Successful = 0x00,
        Failure = 0x01,
    };
    explicit RID_FF11_FileMD5ValidationStartAck()
        : RID_MessageBaseStartAck{RID_FILE_MD5_VALIDATION}
    {
    }
/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
    Vector<UInt8> serialzeMsg() override
    {
        std::ignore = setValue(m_indicateStatus);
        std::ignore = setValue(m_md5Value);
        return Serialzers::serialzeMsg();
    }
/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
    Vector<UInt8> getPayload() override
    {
        std::ignore = setValue(m_indicateStatus);
        return UDSMessage::getPayload();
    }
    IndicatesType m_indicateStatus{IndicatesType::Successful};
    Vector<UInt8> m_md5Value{};
};

class RID_0204_DigitalSignatureStartAck : public RID_MessageBaseStartAck
{
public:
    enum class IndicatesType : UInt8
    {
        Successful = 0x00,
        Failure = 0x01,
    };
    explicit RID_0204_DigitalSignatureStartAck()
        : RID_MessageBaseStartAck{RID_DIGITAL_SIGNATURE}
    {
    }
/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
    Vector<UInt8> serialzeMsg() override
    {
        std::ignore = setValue(m_indicateStatus);
        return Serialzers::serialzeMsg();
    }
/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
    Vector<UInt8> getPayload() override
    {
        std::ignore = setValue(m_indicateStatus);
        return UDSMessage::getPayload();
    }
    IndicatesType m_indicateStatus{IndicatesType::Successful};
};

class RID_FF15_EncryptionFactorDistributionStartAck : public RID_MessageBaseStartAck
{
public:
    enum class IndicatesType : UInt8
    {
        Successful = 0x00,
        Failure = 0x01,
    };
    explicit RID_FF15_EncryptionFactorDistributionStartAck()
        : RID_MessageBaseStartAck{RID_ENCRYPTION_FACTOR_DISTRIBUTION}
    {
    }
/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
    Vector<UInt8> serialzeMsg() override
    {
        std::ignore = setValue(m_indicateStatus);
        return Serialzers::serialzeMsg();
    }
/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
    Vector<UInt8> getPayload() override
    {
        std::ignore = setValue(m_indicateStatus);
        return UDSMessage::getPayload();
    }
    IndicatesType m_indicateStatus{IndicatesType::Successful};
};

class RID_DD02_SecuritySignatureVerifyStart : public RID_MessageBaseStart
{
public:
    RID_DD02_SecuritySignatureVerifyStart()
        : RID_MessageBaseStart{RID_SECURITY_SIGNATURE_VERIFY}
    {
    }

/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
    Vector<UInt8> serialzeMsg() override
    {
        std::ignore = setValue(m_sid);
        std::ignore = setValue(m_start);
        std::ignore = setValue(m_rid);
        std::ignore = setValue(securitySignatureValue);
        return Serialzers::serialzeMsg();
    }

protected:
/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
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
/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
    Vector<UInt8> serialzeMsg() override
    {
        std::ignore = setValue(m_indicates);
        return Serialzers::serialzeMsg();
    }
/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
    Vector<UInt8> getPayload() override
    {
        std::ignore = setValue(m_indicates);
        return UDSMessage::getPayload();
    }

private:
    IndicatesType m_indicates{IndicatesType::Successful};
};

class RID_0203_ProgramDepedenceCheckStart : public RID_MessageBaseStart
{
public:
    RID_0203_ProgramDepedenceCheckStart()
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

class RID_0203_ProgramDepedenceCheckStartAck : public RID_MessageBaseStartAck
{
public:
    enum class IndicatesType : UInt8
    {
        Successful = 0x00,
        VehicleSpeedFail = 0x02,
        VoltageLowFail = 0x03,
        VoltageHighFail = 0x04,
        GearPositionFail = 0x05,
    };
    explicit RID_0203_ProgramDepedenceCheckStartAck(IndicatesType indicates)
        : RID_MessageBaseStartAck{RID_PROGRAM_DEPENDENCY_CHECK}
        , m_indicates{indicates}
    {
    }
/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
    Vector<UInt8> serialzeMsg() override
    {
        std::ignore = setValue(m_indicates);
        return Serialzers::serialzeMsg();
    }

/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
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
