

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
        std::ignore = setValue(startMSB);
        std::ignore = setValue(startLSB);
        std::ignore = setValue(diagIdByte1);
        std::ignore = setValue(diagIdByte2);
        std::ignore = setValue(installStatus);
        std::ignore = setValue(installProgress);
        std::ignore = setValue(stopMSB);
        std::ignore = setValue(stopLSB);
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
        return UDSMessage::getPayload();
    }

public:

    UInt8 startMSB{0x2A};                  
    UInt8 startLSB{0x2F};                 
    UInt8 diagIdByte1{0x11};  
    UInt8 diagIdByte2{0x3A};   
    UInt8 installStatus{0x02};
    UInt8 installProgress{0xFF};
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
    UInt16   start{0};          // 2字节（MSB+LSB）
    UInt32   memoryAddress{0};  // 4字节（MSB~LSB）
    UInt32   memorySize{0};     // 4字节（MSB~LSB）
    std::string name{};         // 原始文件名（任意长度）
    UInt16   stop{0};           // 2字节（MSB+LSB）
 
    // 序列化单个文件为字节流（固定文件名长度 = 16 字节）
    Vector<UInt8> serializeSingleFile() const {
        Vector<UInt8> singleFileBuffer;
 
        // 1. 序列化固定字段
        Serialzers::setValue2Vec(singleFileBuffer, start);
        Serialzers::setValue2Vec(singleFileBuffer, memoryAddress);
        Serialzers::setValue2Vec(singleFileBuffer, memorySize);
 
        // 2. 处理文件名：固定 16 字节，右填充 '\0'
        Vector<UInt8> nameBytes(16, 0); // 初始化为16个0
        size_t copyLen = std::min(name.size(), static_cast<size_t>(16));
        std::copy(name.begin(), name.begin() + copyLen, nameBytes.begin());
        singleFileBuffer.insert(singleFileBuffer.end(), nameBytes.begin(), nameBytes.end());
 
        // 3. 序列化 stop
        Serialzers::setValue2Vec(singleFileBuffer, stop);
 
        return singleFileBuffer;
    }
};
 
// ========== 核心：模仿DID_198D_SwVersionReadingAck风格实现 ==========

class DID_F1BB_SwVersionReadingAck : public DID_MessageBaseReadAck
{
public:
    // 禁用默认构造，仅保留带参数构造（和目标类一致）
    DID_F1BB_SwVersionReadingAck() = delete;
 
    // 构造函数：传入多文件信息列表
    explicit DID_F1BB_SwVersionReadingAck(Vector<SingleLogFileInfo> inLogFiles)
        : DID_MessageBaseReadAck{DID_LOGFILE_INFORMATION}
        , logFiles(std::move(inLogFiles))
    {
        // 计算总文件数（对应报文字节#3）
        totalFileCount = static_cast<UInt8>(logFiles.size());
    }
 
    // ========== 模仿目标类：重写serialzeMsg ==========
    Vector<UInt8> serialzeMsg() override
    {
        // 1. 先序列化基类的DID（0xF1BB）
        DID_MessageBaseReadAck::serialzeMsg();
 
        // 2. 序列化总文件数（#3字节）
        std::ignore = setValue(totalFileCount);
 
        // 3. 循环序列化每个文件的信息（模仿setValue(data)的写法）
        for (const auto& file : logFiles) {
            Vector<UInt8> singleFileData = file.serializeSingleFile();
            std::ignore = setValue(singleFileData); // 和目标类std::ignore = setValue(data)对齐
        }
 
        // 4. 返回序列化后的字节流（和目标类逻辑一致）
        return Serialzers::serialzeMsg();
    }
 
    // ========== 模仿目标类：重写getPayload ==========
    Vector<UInt8> getPayload() override
    {
        // 核心逻辑和serialzeMsg对齐，和目标类getPayload写法一致
        // 先序列化DID+总文件数+所有文件信息
        std::ignore = setValue(totalFileCount);
        for (const auto& file : logFiles) {
            Vector<UInt8> singleFileData = file.serializeSingleFile();
            std::ignore = setValue(singleFileData);
        }
 
        // 调用UDSMessage的getPayload返回结果（和目标类一致）
        return UDSMessage::getPayload();
    }
 
public:
    // 公开成员变量（和目标类的data成员对齐）
    UInt8 totalFileCount{0};                      // 总文件数（对应报文字节#3）
    Vector<SingleLogFileInfo> logFiles{};         // 多日志文件信息列表
};

}  // namespace otaclient
}  // namespace bsw
}  // namespace bosch

#endif  //DIDMESSAGE_HPP
