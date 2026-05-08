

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
constexpr UInt16 RID_PROGRAM_DEPENDENCY_CHECK = 0xFF01;
constexpr UInt16 RID_SECURITY_SIGNATURE_VERIFY = 0xDD02;
constexpr UInt16 RID_VERSION_INSTALLATION = 0xDD03;
constexpr UInt16 RID_PARTITION_SWITCH = 0xDD04;
constexpr UInt16 RID_BLOCK_PARTITION_SWITCH = 0xDD0F;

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

class RID_MessageBaseResultAck : public UDSMessage
{
public:
    explicit RID_MessageBaseResultAck(UInt16 rid)
        : UDSMessage{SID_RID_31_ACK}
        , m_result{0x03}
        , m_rid{rid}
    {
    }

/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
    Vector<UInt8> serialzeMsg() override
    {
        std::ignore = setValue(m_rid);
        std::ignore = setValue(m_result);
        return Serialzers::serialzeMsg();
    }

protected:
    UInt8 m_result{0x03};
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

class RID_DD03_VersionInstallationStart : public RID_MessageBaseStart
{
public:
    RID_DD03_VersionInstallationStart()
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

class RID_DD04_PartitionSwitchStart : public RID_MessageBaseStart
{
public:
    RID_DD04_PartitionSwitchStart()
        : RID_MessageBaseStart{RID_PARTITION_SWITCH}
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

class RID_DD04_PartitionSwitchStartAck : public RID_MessageBaseStartAck
{
public:
    enum class IndicatesType : UInt8
    {
        Success = 0x00,
        Failure = 0x01,
        Pending = 0x02,
    };

    explicit RID_DD04_PartitionSwitchStartAck(IndicatesType indicates)
        : RID_MessageBaseStartAck{RID_PARTITION_SWITCH}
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

    UInt8 getIndicates() const
    {
        return static_cast<UInt8>(m_indicates);
    }

private:
    IndicatesType m_indicates{IndicatesType::Pending};
};

class RID_DD04_PartitionSwitchResultAck : public RID_MessageBaseResultAck
{
public:
    enum class IndicatesType : UInt8
    {
        Completed = 0x00,
        Failed = 0x01,
        InProgress = 0x02,
    };

    explicit RID_DD04_PartitionSwitchResultAck(IndicatesType indicates)
        : RID_MessageBaseResultAck{RID_PARTITION_SWITCH}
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
    IndicatesType m_indicates{IndicatesType::InProgress};
};

class RID_DD0F_BlockPartitionSwitchStart : public RID_MessageBaseStart
{
public:
    RID_DD0F_BlockPartitionSwitchStart()
        : RID_MessageBaseStart{RID_BLOCK_PARTITION_SWITCH}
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

class RID_DD0F_BlockPartitionSwitchStartAck : public RID_MessageBaseStartAck
{
public:
    enum class IndicatesType : UInt8
    {
        Successful = 0x00,
        AlreadySet = 0x01,
    };

    explicit RID_DD0F_BlockPartitionSwitchStartAck(IndicatesType indicates)
        : RID_MessageBaseStartAck{RID_BLOCK_PARTITION_SWITCH}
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
