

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

/// @file         src/app/otaclient/Components/DiagProvider/inc/didmessage.hpp
/// @brief
/// @copyright    Robert Bosch GmbH 2023
/// @author       XQU7SGH
/// @version
/// @remarks

#ifndef DIDMESSAGE_HPP
#define DIDMESSAGE_HPP
#include "udsmessage.hpp"
#include "otaclient_const.hpp"

namespace bosch
{
namespace bsw
{
namespace otaclient
{
static constexpr UInt8 SID_DID_22_READ = 0x22;
static constexpr UInt8 SID_DID_22_READ_ACK = 0x62;

static constexpr UInt8 SID_DID_2E_WRITE = 0x2E;
static constexpr UInt8 SID_DID_2E_WRITE_ACK = 0x6E;

class DID_MessageBaseRead : public UDSMessage
{
public:
    explicit DID_MessageBaseRead(UInt16 did)
        : UDSMessage{SID_DID_22_READ}
        , m_did{did}
    {
    }

protected:
    UInt16 m_did{};
};

class DID_MessageBaseWrite : public UDSMessage
{
public:
    explicit DID_MessageBaseWrite(UInt16 did)
        : UDSMessage{SID_DID_2E_WRITE}
        , m_did{did}
    {
    }

protected:
    UInt16 m_did{};
};

class DID_MessageBaseReadAck : public UDSMessage
{
public:
    explicit DID_MessageBaseReadAck(UInt16 did)
        : UDSMessage{SID_DID_22_READ_ACK}
        , m_did{did}
    {
    }
    Vector<UInt8> serialzeMsg() override
    {
        std::ignore = setValue(m_did);
        return Serialzers::serialzeMsg();
    }

protected:
    UInt16 m_did{};
};

class DID_MessageBaseWriteAck : public UDSMessage
{
public:
    explicit DID_MessageBaseWriteAck(UInt16 did)
        : UDSMessage{SID_DID_2E_WRITE_ACK}
        , m_did{did}
    {
    }
    Vector<UInt8> serialzeMsg() override
    {
        std::ignore = setValue(m_did);
        return Serialzers::serialzeMsg();
    }

protected:
    UInt16 m_did{};
};

//////////////////////////////////////////////////////////////////////////////////////////////////

class DID_F184_FingerPrintDataWriting : public DID_MessageBaseWrite
{
public:
    DID_F184_FingerPrintDataWriting()
        : DID_MessageBaseWrite{DID_SOFTWARE_FINGERPRINT}
    {
    }

protected:
    bool parseMsg(const Vector<UInt8>& buffer) override
    {
        Bool bRet = Deserialzers::parseMsg(buffer);
        /* PRQA S 3230 EOF #RB_DEVIATION_PJ-W3_qacpp_3230 */
        bRet = bRet && getValue(year);
        bRet = bRet && getValue(month);
        bRet = bRet && getValue(day);
        bRet = bRet && getValue(data, 16);
        return bRet;
    }

public:
    UInt8 year{};
    UInt8 month{};
    UInt8 day{};
    Vector<UInt8> data{};
};

class DID_F0F2_InstallationProgressandResultObtainingRead : public DID_MessageBaseRead
{
public:
    DID_F0F2_InstallationProgressandResultObtainingRead()
        : DID_MessageBaseRead{DID_INSTALLATION_PROGRESS}
    {
    }
    Vector<UInt8> serialzeMsg() override
    {
        std::ignore = setValue(m_sid);
        std::ignore = setValue(m_did);
        return Serialzers::serialzeMsg();
    }
};
// finger print read
/* PRQA S 2008 EOF #RB_DEVIATION_PJ-W3_qacpp_2008 */
class DID_F184_FingerPrintDataReadingAck : public DID_MessageBaseReadAck
{
public:
    DID_F184_FingerPrintDataReadingAck() = delete;
    DID_F184_FingerPrintDataReadingAck(UInt8 inYear,
                                       UInt8 inMonth,
                                       UInt8 inDay,
                                       Vector<UInt8> inData)
        : DID_MessageBaseReadAck{DID_SOFTWARE_FINGERPRINT}, year{inYear}, month{inMonth}, day{inDay}, data(std::move(inData))
    {
    }

    Vector<UInt8> serialzeMsg() override
    {
        std::ignore = setValue(year);
        std::ignore = setValue(month);
        std::ignore = setValue(day);
        std::ignore = setValue(data);
        return Serialzers::serialzeMsg();
    }

    Vector<UInt8> getPayload() override
    {
        std::ignore = setValue(year);
        std::ignore = setValue(month);
        std::ignore = setValue(day);
        std::ignore = setValue(data);
        return UDSMessage::getPayload();
    }

public:
    UInt8 year{};
    UInt8 month{};
    UInt8 day{};
    Vector<UInt8> data{};
};

// programing counter read
class DID_F0F1_ProgrammingCounterReadAck : public DID_MessageBaseReadAck
{
public:
    DID_F0F1_ProgrammingCounterReadAck() = delete;
    explicit DID_F0F1_ProgrammingCounterReadAck(UInt32 counter)
        : DID_MessageBaseReadAck{DID_NUMBER_OF_PROGRAM_ATTEMPTS}, counter_{counter}
    {
    }

    Vector<UInt8> serialzeMsg() override
    {
        std::ignore = setValue(counter_);
        return Serialzers::serialzeMsg();
    }

    Vector<UInt8> getPayload() override
    {
        std::ignore = setValue(counter_);
        return UDSMessage::getPayload();
    }

public:
    UInt32 counter_{};
};

// install progress obtaining
class DID_F0F2_InstallProgressObtainingReadAck : public DID_MessageBaseReadAck
{
public:
    DID_F0F2_InstallProgressObtainingReadAck()
        : DID_MessageBaseReadAck{DID_INSTALLATION_PROGRESS}
    {
    }

    Vector<UInt8> serialzeMsg() override
    {
        std::ignore = setValue(installStatus);
        std::ignore = setValue(installProgress);
        return Serialzers::serialzeMsg();
    }

    Vector<UInt8> getPayload() override
    {
        std::ignore = setValue(installStatus);
        std::ignore = setValue(installProgress);
        return UDSMessage::getPayload();
    }

public:
    UInt8 installStatus{0x02};
    UInt8 installProgress{0xFF};
};

// install progress obtain
class DID_F0F3_InstallSuccessCounterObtainingReadAck : public DID_MessageBaseReadAck
{
public:
    DID_F0F3_InstallSuccessCounterObtainingReadAck() = delete;
    explicit DID_F0F3_InstallSuccessCounterObtainingReadAck(UInt32 counter)
        : DID_MessageBaseReadAck{DID_NUMBER_OF_PROGRAM_SUCCESS}, counter_{counter}
    {
    }

    Vector<UInt8> serialzeMsg() override
    {
        std::ignore = setValue(counter_);
        return Serialzers::serialzeMsg();
    }

    Vector<UInt8> getPayload() override
    {
        std::ignore = setValue(counter_);
        return UDSMessage::getPayload();
    }

public:
    UInt32 counter_{};
};

// SW Version read
class DID_198D_SwVersionReadingAck : public DID_MessageBaseReadAck
{
public:
    DID_198D_SwVersionReadingAck() = delete;
    explicit DID_198D_SwVersionReadingAck(Vector<UInt8> inData)
        : DID_MessageBaseReadAck{DID_SW_VERSION}, data(std::move(inData))
    {
    }

    Vector<UInt8> serialzeMsg() override
    {
        std::ignore = setValue(data);
        return Serialzers::serialzeMsg();
    }

    Vector<UInt8> getPayload() override
    {
        std::ignore = setValue(data);
        return UDSMessage::getPayload();
    }

public:
    Vector<UInt8> data{};
};

// F194
class DID_F194_ReadAck : public DID_MessageBaseReadAck
{
public:
    DID_F194_ReadAck() = delete;
    explicit DID_F194_ReadAck(UInt32 counter)
        : DID_MessageBaseReadAck{DID_F194}
    {
    }

    Vector<UInt8> serialzeMsg() override
    {
        std::ignore = setValue(data);
        return Serialzers::serialzeMsg();
    }

    Vector<UInt8> getPayload() override
    {
        std::ignore = setValue(data);
        return UDSMessage::getPayload();
    }

public:
    UInt8 data[DID_F194_SIZE] = {0};
};

// F195
class DID_F195_ReadAck : public DID_MessageBaseReadAck
{
public:
    DID_F195_ReadAck() = delete;
    explicit DID_F195_ReadAck(UInt32 counter)
        : DID_MessageBaseReadAck{DID_F195}
    {
    }

    Vector<UInt8> serialzeMsg() override
    {
        std::ignore = setValue(data);
        return Serialzers::serialzeMsg();
    }

    Vector<UInt8> getPayload() override
    {
        std::ignore = setValue(data);
        return UDSMessage::getPayload();
    }

public:
    UInt8 data[DID_F195_SIZE] = {0};
};

// Vehicle Manufacturer Spare Part Number Nissan - F012
class DID_F012_VehicleManufacturerSparePartNumberNissanReadAck : public DID_MessageBaseReadAck
{
public:
    DID_F012_VehicleManufacturerSparePartNumberNissanReadAck()
        : DID_MessageBaseReadAck{DID_F012_VEHICLE_MANUFACTURER_SPARE_PART_NUMBER_N}
    {
    }

    Vector<UInt8> serialzeMsg() override
    {
        std::ignore = setValue(data);
        return Serialzers::serialzeMsg();
    }

    Vector<UInt8> getPayload() override
    {
        std::ignore = setValue(data);
        return UDSMessage::getPayload();
    }

public:
    UInt8 data[DID_F012_SIZE] = {0};
};

// FOTA Status - F0A0
class DID_F0A0_FotaStatusReadAck : public DID_MessageBaseReadAck
{
public:
    DID_F0A0_FotaStatusReadAck()
        : DID_MessageBaseReadAck{DID_F0A0_FOTA_STATUS}
    {
    }

    Vector<UInt8> serialzeMsg() override
    {
        std::ignore = setValue(data);
        return Serialzers::serialzeMsg();
    }

    Vector<UInt8> getPayload() override
    {
        std::ignore = setValue(data);
        return UDSMessage::getPayload();
    }

public:
    UInt8 data[DID_F0A0_SIZE] = {0};
};

// Resume flag and Address - F0A1
class DID_F0A1_ResumeFlagAndAddressReadAck : public DID_MessageBaseReadAck
{
public:
    DID_F0A1_ResumeFlagAndAddressReadAck()
        : DID_MessageBaseReadAck{DID_F0A1_RESUME_FLAG_AND_ADDRESS}
    {
    }

    Vector<UInt8> serialzeMsg() override
    {
        std::ignore = setValue(data);
        return Serialzers::serialzeMsg();
    }

    Vector<UInt8> getPayload() override
    {
        std::ignore = setValue(data);
        return UDSMessage::getPayload();
    }

public:
    UInt8 data[DID_F0A1_SIZE] = {0};
};

// Flash Memory Bank Number - F0A2
class DID_F0A2_FlashMemoryBankNumberReadAck : public DID_MessageBaseReadAck
{
public:
    DID_F0A2_FlashMemoryBankNumberReadAck()
        : DID_MessageBaseReadAck{DID_F0A2_FLASH_MEMORY_BANK_NUMBER}
    {
    }

    Vector<UInt8> serialzeMsg() override
    {
        std::ignore = setValue(data);
        return Serialzers::serialzeMsg();
    }

    Vector<UInt8> getPayload() override
    {
        std::ignore = setValue(data);
        return UDSMessage::getPayload();
    }

public:
    UInt8 data[DID_F0A2_SIZE] = {0};
};

// Digest - FD01
class DID_FD01_DigestReadAck : public DID_MessageBaseReadAck
{
public:
    DID_FD01_DigestReadAck()
        : DID_MessageBaseReadAck{DID_DIGEST_FD01}
    {
    }

    Vector<UInt8> serialzeMsg() override
    {
        std::ignore = setValue(data);
        return Serialzers::serialzeMsg();
    }

    Vector<UInt8> getPayload() override
    {
        std::ignore = setValue(data);
        return UDSMessage::getPayload();
    }

public:
    UInt8 data[DID_FD01_SIZE] = {0};
};

class DID_FD01_DigestWriteAck : public DID_MessageBaseWriteAck
{
public:
    DID_FD01_DigestWriteAck()
        : DID_MessageBaseWriteAck{DID_DIGEST_FD01}
    {
    }

    bool parseMsg(const Vector<UInt8>& buffer) override
    {
        Bool bRet = Deserialzers::parseMsg(buffer);
        /* PRQA S 3230 EOF #RB_DEVIATION_PJ-W3_qacpp_3230 */
        bRet = bRet && getValue(data);
        return bRet;
    }

public:
    UInt8 data[DID_FD01_SIZE] = {0};
};

}  // namespace otaclient
}  // namespace bsw
}  // namespace bosch

#endif  //DIDMESSAGE_HPP
