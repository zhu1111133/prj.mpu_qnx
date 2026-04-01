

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
constexpr UInt8 SID_DID_22_READ = 0x22;
constexpr UInt8 SID_DID_22_READ_ACK = 0x62;

constexpr UInt8 SID_DID_2E_WRITE = 0x2E;
constexpr UInt8 SID_DID_2E_WRITE_ACK = 0x6E;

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
/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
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
/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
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
        : DID_MessageBaseWrite{DID_SOFTWARE_FINGERPRINT_gwm}
    {
    }

protected:
/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
    bool parseMsg(const Vector<UInt8>& buffer) override
    {
        Bool bRet = Deserialzers::parseMsg(buffer);
        /* PRQA S 3230 EOF #RB_DEVIATION_PJ-W3_qacpp_3230 */
        bRet = bRet && getValue(supplierId);
        bRet = bRet && getValue(year);
        bRet = bRet && getValue(month);
        bRet = bRet && getValue(day);
        bRet = bRet && getValue(data, 6);
        return bRet;
    }

public:
    UInt8 supplierId{};
    UInt8 year{};
    UInt8 month{};
    UInt8 day{};
    Vector<UInt8> data{};
};

class DID_F0FF_FingerPrintDataWriting : public DID_MessageBaseWrite
{
public:
    DID_F0FF_FingerPrintDataWriting()
        : DID_MessageBaseWrite{DID_SOFTWARE_FINGERPRINT_gwm}
    {
    }

protected:
/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
    bool parseMsg(const Vector<UInt8>& buffer) override
    {
        Bool bRet = Deserialzers::parseMsg(buffer);
        /* PRQA S 3230 EOF #RB_DEVIATION_PJ-W3_qacpp_3230 */
        bRet = bRet && getValue(year);
        bRet = bRet && getValue(month);
        bRet = bRet && getValue(day);
        bRet = bRet && getValue(hour);
        bRet = bRet && getValue(minute);
        bRet = bRet && getValue(second);
        bRet = bRet && getValue(testerSupplierId, 4);
        bRet = bRet && getValue(testerSerialNumber, 6);
        bRet = bRet && getValue(shopOrGarageCoding, 4);
        bRet = bRet && getValue(supplierSpecificFingerPrintData, 6);
        bRet = bRet && getValue(fotaMasterNodeSerialNumber, 22);
        return bRet;
    }

public:
    UInt8 year{};
    UInt8 month{};
    UInt8 day{};
    UInt8 hour{};
    UInt8 minute{};
    UInt8 second{};
    Vector<UInt8> testerSupplierId{};
    Vector<UInt8> testerSerialNumber{};
    Vector<UInt8> shopOrGarageCoding{};
    Vector<UInt8> supplierSpecificFingerPrintData{};
    Vector<UInt8> fotaMasterNodeSerialNumber{};
};

class DID_F0F2_InstallationProgressandResultObtainingRead : public DID_MessageBaseRead
{
public:
    DID_F0F2_InstallationProgressandResultObtainingRead()
        : DID_MessageBaseRead{DID_INSTALLATION_PROGRESS_gwm}
    {
    }
/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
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
    DID_F184_FingerPrintDataReadingAck(UInt8 inSupplier,
                                       UInt8 inYear,
                                       UInt8 inMonth,
                                       UInt8 inDay,
                                       Vector<UInt8> inData)
        : DID_MessageBaseReadAck{DID_SOFTWARE_FINGERPRINT_gwm}, supplierId{inSupplier}, year{inYear}, month{inMonth}, day{inDay}, data(std::move(inData))
    {
    }

/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
    Vector<UInt8> serialzeMsg() override
    {
        std::ignore = setValue(supplierId);
        std::ignore = setValue(year);
        std::ignore = setValue(month);
        std::ignore = setValue(day);
        std::ignore = setValue(data);
        return Serialzers::serialzeMsg();
    }

/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
    Vector<UInt8> getPayload() override
    {
        std::ignore = setValue(supplierId);
        std::ignore = setValue(year);
        std::ignore = setValue(month);
        std::ignore = setValue(day);
        std::ignore = setValue(data);
        return UDSMessage::getPayload();
    }

public:
    UInt8 supplierId{};
    UInt8 year{};
    UInt8 month{};
    UInt8 day{};
    Vector<UInt8> data{};
};

class DID_F0FF_FingerPrintDataReadingAck : public DID_MessageBaseReadAck
{
public:
    DID_F0FF_FingerPrintDataReadingAck() = delete;
    DID_F0FF_FingerPrintDataReadingAck(UInt8 inYear,
                                       UInt8 inMonth,
                                       UInt8 inDay,
                                       UInt8 inHour,
                                       UInt8 inMinute,
                                       UInt8 inSecond,
                                       Vector<UInt8> inTesterSupplierId,
                                       Vector<UInt8> inTesterSerialNumber,
                                       Vector<UInt8> inShopOrGarageCoding,
                                       Vector<UInt8> inSupplierSpecificFingerPrintData,
                                       Vector<UInt8> inFotaMasterNodeSerialNumber)
        : DID_MessageBaseReadAck{DID_SOFTWARE_FINGERPRINT_gwm}
        , year{inYear}
        , month{inMonth}
        , day{inDay}
        , hour{inHour}
        , minute{inMinute}
        , second{inSecond}
        , testerSupplierId(std::move(inTesterSupplierId))
        , testerSerialNumber(std::move(inTesterSerialNumber))
        , shopOrGarageCoding(std::move(inShopOrGarageCoding))
        , supplierSpecificFingerPrintData(std::move(inSupplierSpecificFingerPrintData))
        , fotaMasterNodeSerialNumber(std::move(inFotaMasterNodeSerialNumber))
    {
    }

/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
    Vector<UInt8> serialzeMsg() override
    {
        std::ignore = setValue(year);
        std::ignore = setValue(month);
        std::ignore = setValue(day);
        std::ignore = setValue(hour);
        std::ignore = setValue(minute);
        std::ignore = setValue(second);
        std::ignore = setValue(testerSupplierId);
        std::ignore = setValue(testerSerialNumber);
        std::ignore = setValue(shopOrGarageCoding);
        std::ignore = setValue(supplierSpecificFingerPrintData);
        std::ignore = setValue(fotaMasterNodeSerialNumber);
        return Serialzers::serialzeMsg();
    }

/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
    Vector<UInt8> getPayload() override
    {
        std::ignore = setValue(year);
        std::ignore = setValue(month);
        std::ignore = setValue(day);
        std::ignore = setValue(hour);
        std::ignore = setValue(minute);
        std::ignore = setValue(second);
        std::ignore = setValue(testerSupplierId);
        std::ignore = setValue(testerSerialNumber);
        std::ignore = setValue(shopOrGarageCoding);
        std::ignore = setValue(supplierSpecificFingerPrintData);
        std::ignore = setValue(fotaMasterNodeSerialNumber);
        return UDSMessage::getPayload();
    }

public:
    UInt8 year{};
    UInt8 month{};
    UInt8 day{};
    UInt8 hour{};
    UInt8 minute{};
    UInt8 second{};
    Vector<UInt8> testerSupplierId{};
    Vector<UInt8> testerSerialNumber{};
    Vector<UInt8> shopOrGarageCoding{};
    Vector<UInt8> supplierSpecificFingerPrintData{};
    Vector<UInt8> fotaMasterNodeSerialNumber{};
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

/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
    Vector<UInt8> serialzeMsg() override
    {
        std::ignore = setValue(counter_);
        return Serialzers::serialzeMsg();
    }

/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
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
        : DID_MessageBaseReadAck{DID_INSTALLATION_PROGRESS_gwm}
    {
    }

/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
    Vector<UInt8> serialzeMsg() override
    {
        // double send
        std::ignore = setValue(startMSB);
        std::ignore = setValue(startLSB);
        std::ignore = setValue(diagIdByte1);
        std::ignore = setValue(diagIdByte2);
        std::ignore = setValue(installStatus);
        std::ignore = setValue(installProgress);
        std::ignore = setValue(stopMSB);
        std::ignore = setValue(stopLSB);
        
        // std::ignore = setValue(startMSB);
        // std::ignore = setValue(startLSB);
        // std::ignore = setValue(diagIdByte1);
        // std::ignore = setValue(diagIdByte2);
        // std::ignore = setValue(installStatus_2);
        // std::ignore = setValue(installProgress_2);
        // std::ignore = setValue(stopMSB);
        // std::ignore = setValue(stopLSB);
        return Serialzers::serialzeMsg();
    }

/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
    Vector<UInt8> getPayload() override
    {
        std::ignore = setValue(startMSB);
        std::ignore = setValue(startLSB);
        std::ignore = setValue(diagIdByte1);
        std::ignore = setValue(diagIdByte2);
        std::ignore = setValue(installStatus);
        std::ignore = setValue(installProgress);
        std::ignore = setValue(stopMSB);
        std::ignore = setValue(stopLSB);
        
        // std::ignore = setValue(startMSB);
        // std::ignore = setValue(startLSB);
        // std::ignore = setValue(diagIdByte1);
        // std::ignore = setValue(diagIdByte2);
        // std::ignore = setValue(installStatus_2);
        // std::ignore = setValue(installProgress_2);
        // std::ignore = setValue(stopMSB);
        // std::ignore = setValue(stopLSB);
        return UDSMessage::getPayload();
    }

public:

    UInt8 startMSB{0x2A};                  
    UInt8 startLSB{0x2F};                 
    UInt8 diagIdByte1{0x11};  
    UInt8 diagIdByte2{0x3A};   
    UInt8 installStatus{0x02};
    UInt8 installProgress{0xFF};
    UInt8 installStatus_2{0x03};
    UInt8 installProgress_2{0xFF};
    UInt8 stopMSB{0x2F};                 
    UInt8 stopLSB{0x2A};  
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

/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
    Vector<UInt8> serialzeMsg() override
    {
        std::ignore = setValue(counter_);
        return Serialzers::serialzeMsg();
    }

/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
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
        : DID_MessageBaseReadAck{DID_SW_VERSION_gwm}, data(std::move(inData))
    {
    }

/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
    Vector<UInt8> serialzeMsg() override
    {
        std::ignore = setValue(data);
        return Serialzers::serialzeMsg();
    }

/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
    Vector<UInt8> getPayload() override
    {
        std::ignore = setValue(data);
        return UDSMessage::getPayload();
    }

public:
    Vector<UInt8> data{};
};
struct SingleLogFileInfo {
    UInt16   start{0};          // 2 bytes (MSB + LSB)
    UInt32   memoryAddress{0};  // 4 bytes (MSB to LSB)
    UInt32   memorySize{0};     // 4 bytes (MSB to LSB)
    std::string name{};         // Original file name (variable length)
    UInt16   stop{0};           // 2 bytes (MSB + LSB)
 
    // Serialize a single file into bytes (fixed file name length = 16 bytes)
    Vector<UInt8> serializeSingleFile() const {
        Vector<UInt8> singleFileBuffer;
 
        
        Serialzers::setValue2Vec(singleFileBuffer, start);
        Serialzers::setValue2Vec(singleFileBuffer, memoryAddress);
        Serialzers::setValue2Vec(singleFileBuffer, memorySize);
 
        // Handle file name: fixed 16 bytes, right-padded with '\0'
        Vector<UInt8> nameBytes(16, 0); 
        const size_t copyLen = std::min(name.size(), static_cast<size_t>(16));
        std::copy(name.begin(), name.begin() + copyLen, nameBytes.begin());
        singleFileBuffer.insert(singleFileBuffer.cend(), nameBytes.begin(), nameBytes.end());
 
        
        Serialzers::setValue2Vec(singleFileBuffer, stop);
 
        return singleFileBuffer;
    }
};
 


class DID_F1BB_SwVersionReadingAck : public DID_MessageBaseReadAck
{
public:
   
    DID_F1BB_SwVersionReadingAck() = delete;
 
    
    explicit DID_F1BB_SwVersionReadingAck(Vector<SingleLogFileInfo> inLogFiles)
        : DID_MessageBaseReadAck{DID_LOGFILE_INFORMATION}
        , logFiles(std::move(inLogFiles))
    {
        totalFileCount = static_cast<UInt8>(logFiles.size());
    }
 
    Vector<UInt8> serialzeMsg() override
    {
        DID_MessageBaseReadAck::serialzeMsg();
        std::ignore = setValue(totalFileCount);
 
        for (const auto& file : logFiles) {
            Vector<UInt8> singleFileData = file.serializeSingleFile();
            std::ignore = setValue(singleFileData);
        }
 
        return Serialzers::serialzeMsg();
    }
 
    Vector<UInt8> getPayload() override
    {
        std::ignore = setValue(totalFileCount);
        for (const auto& file : logFiles) {
            Vector<UInt8> singleFileData = file.serializeSingleFile();
            std::ignore = setValue(singleFileData);
        }
        return UDSMessage::getPayload();
    }
 
public:
    UInt8 totalFileCount{0};                      
    Vector<SingleLogFileInfo> logFiles{};        
};

}  // namespace otaclient
}  // namespace bsw
}  // namespace bosch

#endif  //DIDMESSAGE_HPP
