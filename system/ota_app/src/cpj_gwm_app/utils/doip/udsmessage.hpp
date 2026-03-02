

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

/// @file         src/app/otaclient/Components/DiagProvider/inc/udsmessage.hpp
/// @brief
/// @copyright    Robert Bosch GmbH 2023
/// @author       XQU7SGH
/// @version
/// @remarks

#ifndef UDSMESSAGE_HPP
#define UDSMESSAGE_HPP

#include "serialzers.hpp"
#include "ara/core/utility.h" /*PRQA S 1012 ++*/
#include "ara/diag/diag_uds_nrc_error_domain.h"

// PRQA S 5003, 2442 EOF 
// PRQA S 2442, 5003 EOF 
// 2442 # Lambda return type deduction enables efficient logging chaining
// 5003 # STUB and ErrorL macro expands to project-internal identifiers, widely used legacy code, refactoring prohibitive
namespace bosch
{
namespace bsw
{
namespace otaclient
{
using swupdate::utl::Deserialzers;
using swupdate::utl::Serialzers;

constexpr UInt32 MAX_NUMBER_OF_BLOCK_LENGTH = 1024 * 1024 * 2;  // 2MB

constexpr UInt8 SID_REQ_DOWNLOAD_34 = 0x34;
constexpr UInt8 SID_REQ_DOWNLOAD_34_ACK = 0x74;

constexpr UInt8 SID_REQ_UPLOAD_35 = 0x35;
constexpr UInt8 SID_REQ_UPLOAD_35_ACK = 0x75;

constexpr UInt8 SID_REQ_TRANSFER_FILE_38 = 0x38;
constexpr UInt8 SID_REQ_TRANSFER_FILE_38_ACK = 0x78;

constexpr UInt8 SID_TRANS_DATA_36 = 0x36;
constexpr UInt8 SID_TRANS_DATA_36_ACK = 0x76;

constexpr UInt8 SID_REQ_EXIT_DOWNLOAD_37 = 0x37;
constexpr UInt8 SID_REQ_EXIT_DOWNLOAD_37_ACK = 0x77;

// minimum length check: 5bytes (SI + MOOP + FPL_B1 + FPL_B2 + FP_B1)
constexpr UInt8 SID_38_MINIUM_DATA_LENGTH = 5;

// minimum length check: 5bytes
//--------------------------------------------------------
//| 34 | 00 | 44 | xx xx xx xx | xx xx xx  xx | 
//--------------------------------------------------------
//| 34 |TBD |TBD |  start addr |     len      |
constexpr UInt8 SID_34_MINIUM_DATA_LENGTH = 11;

// minimum length check: 3bytes RequestDownload(SI + BSC + minimum TRPR_)
constexpr UInt8 SID_36_MINIUM_DATA_LENGTH_DOWNLOAD = 3;

// minimum length check: 2bytes RequestUpload(SI + BSC)
constexpr UInt8 SID_36_MINIUM_DATA_LENGTH_UPLOAD = 2;

class UDS_37_RequestingtoExitDownloadingModeAck;
class UDS_38_RequestingtoTransferFileAck;
class UDS_36_TransmittingDataAck;
class UDS_34_RequestingtoDownloadAck;
class UDS_35_RequestingtouploadAck;

using UDSAck = Variant<UDS_37_RequestingtoExitDownloadingModeAck,
                       UDS_38_RequestingtoTransferFileAck,
                       UDS_34_RequestingtoDownloadAck,
                       UDS_36_TransmittingDataAck>;

class UDSMessage : public Deserialzers, public Serialzers
{
public:
    using UDSError = enum class UDSErrorDef : UInt8 {
        UDSOK = 0x00u,
        UDSNG = 0x01u,
    };
    /// Explicit parameterized constructor
    explicit UDSMessage() noexcept = delete;
    /// Virtual destructor
    ~UDSMessage() override = default;

    explicit UDSMessage(UInt8 sid)
        : Deserialzers{}
        , Serialzers{}
        , m_sid{sid}
    {
    }

    /**
     * @brief not inlucde the rid and did
     * @return
     */
    virtual Vector<UInt8> getPayload()
    {
        return Serialzers::serialzeMsg();
    }

    Bool hasError() const
    {
        return m_error;
    }

    void setError(UDSError code)
    {
        m_error = true;
        m_errorCode = code;
    }

protected:
    UInt8 m_sid{};
    Bool m_error{false};  // * add to head of ack, to judge whether result is ok
    UDSError m_errorCode{UDSError::UDSOK};
};

enum class WorkMode : UInt16
{
    AddFile = 0x01,
    DeleteFile = 0x02,
    ReplaceFile = 0x03,
    ReadFile = 0x04,
    ReadDir = 0x05,
    ResumeFile = 0x06,
};

class UDS_34_RequestingtoDownload : public UDSMessage
{
public:
    UDS_34_RequestingtoDownload()
        : UDSMessage{SID_REQ_DOWNLOAD_34}

    {
    }

protected:
/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
    bool parseMsg(const Vector<UInt8>& buffer) override
    {
        STUB;
        if (!Deserialzers::parseMsg(buffer)) {
            return false;
        }
        if (!getValue(dataForamtId)) {
            return false;
        }
        if (!getValue(addressAndLengthForamtId)) {
            return false;
        }
        const UInt8 addrBytes = static_cast<UInt8>(static_cast<UInt8>(addressAndLengthForamtId >> 4U) & 0x0FU);
        const UInt8 lenBytes = static_cast<UInt8>(addressAndLengthForamtId & 0x0FU);
        if (!getValue(memoryAddress, addrBytes)) {
            return false;
        }
        if (!getValue(memorySize, lenBytes)) {
            return false;
        }
        return convertFileSize(fileSize, memorySize);
    }

public:
/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
    Vector<UInt8> serialzeMsg() override
    {
        std::ignore = setValue(m_sid);
        std::ignore = setValue(dataForamtId);
        std::ignore = setValue(addressAndLengthForamtId);
        std::ignore = setValue(memoryAddress);
        std::ignore = setValue(memorySize);
        return Serialzers::serialzeMsg();
    }

/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
    Vector<UInt8> getPayload() override
    {
        std::ignore = setValue(m_sid);
        std::ignore = setValue(dataForamtId);
        std::ignore = setValue(addressAndLengthForamtId);
        std::ignore = setValue(memoryAddress);
        std::ignore = setValue(memorySize);
        return UDSMessage::getPayload();
    }

public:
    UInt8 dataForamtId{};
    UInt8 addressAndLengthForamtId{};
    Vector<UInt8> memoryAddress{};
    Vector<UInt8> memorySize{};

public:
    UInt64 fileSize{0};

private:
    /* coverity[uncaught_exception] : No exception can be thrown; input size is validated (<=8), and only read access is performed. */
    static bool convertFileSize(UInt64& output, const Vector<UInt8>& data) // PRQA S 4678，4287  # output parameter is pure out-param
    {
        if (data.empty() || data.size() > 8) {
            ErrorL << "$34 Req data size too long";
            return false;
        }

        output = 0;
        for (size_t i = 0; i < data.size(); ++i) {
            // data[0] - MSB
            output |= static_cast<UInt64>(data[i]) << (8 * (data.size() - 1 - i));
        }
        return true;
    }
};

class UDS_35_Requestingtoupload : public UDSMessage
{
public:
    UDS_35_Requestingtoupload()
        : UDSMessage{SID_REQ_UPLOAD_35}

    {
    }

protected:
    bool parseMsg(const Vector<UInt8>& buffer) override
    {
        STUB;
        Bool bRet = Deserialzers::parseMsg(buffer);
        bRet = bRet && getValue(dataForamtId);
        bRet = bRet && getValue(addressAndLengthForamtId);
        //Based on the addressAndLengthForamtId to parse the address and length
        UInt8 lenBytes = (addressAndLengthForamtId >> 4) & 0x0F;
        UInt8 addrBytes = addressAndLengthForamtId & 0x0F;
        bRet = bRet && getValue(memoryAddress,addrBytes);
        bRet = bRet && getValue(memorySize,lenBytes);
        bRet = bRet && convertFileSize(fileSize, memorySize);
        return bRet;
    }

public:
    Vector<UInt8> serialzeMsg() override
    {
        std::ignore = setValue(m_sid);
        std::ignore = setValue(dataForamtId);
        std::ignore = setValue(addressAndLengthForamtId);
        std::ignore = setValue(memoryAddress);
        std::ignore = setValue(memorySize);
        return Serialzers::serialzeMsg();
    }

    Vector<UInt8> getPayload() override
    {
        std::ignore = setValue(m_sid);
        std::ignore = setValue(dataForamtId);
        std::ignore = setValue(addressAndLengthForamtId);
        std::ignore = setValue(memoryAddress);
        std::ignore = setValue(memorySize);
        return UDSMessage::getPayload();
    }

public:
    UInt8 dataForamtId{};
    UInt8 addressAndLengthForamtId{};
    Vector<UInt8> memoryAddress{};
    Vector<UInt8> memorySize{};

public:
    UInt64 fileSize{0};

private:
    bool convertFileSize(UInt64& output, Vector<UInt8> data) /* PRQA S 2008 EOF #RB_DEVIATION_PJ-W3_qacpp_2008 */
    {
        /* PRQA S 3030 EOF #RB_DEVIATION_PJ-W3_qacpp_3030 */
        UInt8* const dest = reinterpret_cast<UInt8*>(&output);
        /* PRQA S 4297 EOF #RB_DEVIATION_PJ-W3_qacpp_4297 */
        for (UInt8 i = 0; i < data.size(); i++) {
            dest[data.size() - 1 - i] = data[i];  // MSB
        }
        return true;
    }
};

class UDS_38_RequestingtoTransferFile : public UDSMessage
{
public:
    UDS_38_RequestingtoTransferFile()
        : UDSMessage{SID_REQ_TRANSFER_FILE_38}

    {
    }

protected:
/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
    bool parseMsg(const Vector<UInt8>& buffer) override
    {
        STUB;
        Bool bRet = Deserialzers::parseMsg(buffer);
        bRet = bRet && getValue(workmode); /* PRQA S 3230 EOF #RB_DEVIATION_PJ-W3_qacpp_3230 */
        bRet = bRet && getValue(filePathLen);
        bRet = bRet && getValue(filePath, filePathLen);

        /* PRQA S 4899 EOF #RB_DEVIATION_PJ-W3_qacpp_4899 */
        const WorkMode wm = static_cast<WorkMode>(workmode);
        switch (wm) {
        case WorkMode::AddFile:  // add file
        {
            bRet = bRet && getValue(dataForamt);
            bRet = bRet && getValue(fileSizeParameterLen);
            bRet = bRet && getValue(uncompressedFileSize, fileSizeParameterLen);
            bRet = bRet && getValue(compressedFileSize, fileSizeParameterLen);
            bRet = bRet && convertFileSize(fileSize, compressedFileSize);
            bRet = bRet && convertFileSize(uncompfileSize, uncompressedFileSize);
            break;
        }
        case WorkMode::DeleteFile:  // delete file
        {
            // nothing
            break;
        }
        case WorkMode::ReplaceFile:  // replace file
        {
            bRet = bRet && getValue(dataForamt);
            bRet = bRet && getValue(fileSizeParameterLen);
            bRet = bRet && getValue(uncompressedFileSize, fileSizeParameterLen);
            bRet = bRet && getValue(compressedFileSize, fileSizeParameterLen);
            bRet = bRet && convertFileSize(fileSize, compressedFileSize);
            bRet = bRet && convertFileSize(uncompfileSize, uncompressedFileSize);
            bRet = bRet && (m_currentIndex == buffer.size());
            break;
        }
        case WorkMode::ReadFile:  // read file
        {
            bRet = bRet && getValue(dataForamt);
            break;
        }
        case WorkMode::ReadDir:  // read directory
        {
            // nothing
            break;
        }
        case WorkMode::ResumeFile:  // file resume
        {
            bRet = bRet && getValue(dataForamt);
            bRet = bRet && getValue(fileSizeParameterLen);
            bRet = bRet && getValue(uncompressedFileSize, fileSizeParameterLen);
            bRet = bRet && getValue(compressedFileSize, fileSizeParameterLen);
            bRet = bRet && convertFileSize(fileSize, compressedFileSize);
            bRet = bRet && convertFileSize(uncompfileSize, uncompressedFileSize);
            break;
        }
        default: {
            ErrorL << "$38 Req mode error";
            break;
        }
        }

        return bRet;
    }

public:
/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
    Vector<UInt8> serialzeMsg() override
    {
        std::ignore = setValue(m_sid);
        std::ignore = setValue(workmode);
        std::ignore = setValue(filePathLen);
        std::ignore = setValue(filePath);
        std::ignore = setValue(dataForamt);
        std::ignore = setValue(fileSizeParameterLen);
        std::ignore = setValue(uncompressedFileSize);
        std::ignore = setValue(compressedFileSize);
        return Serialzers::serialzeMsg();
    }

/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
    Vector<UInt8> getPayload() override
    {
        std::ignore = setValue(m_sid);
        std::ignore = setValue(workmode);
        std::ignore = setValue(filePathLen);
        std::ignore = setValue(filePath);
        std::ignore = setValue(dataForamt);
        std::ignore = setValue(fileSizeParameterLen);
        std::ignore = setValue(uncompressedFileSize);
        std::ignore = setValue(compressedFileSize);
        return UDSMessage::getPayload();
    }

public:
    UInt8 workmode{};
    UInt16 filePathLen{};
    /* PRQA S 4212 EOF # RB_DEVIATION_PJ-W3_qacpp_4212 */
    Vector<UInt8> filePath{};
    UInt8 dataForamt{};
    UInt8 fileSizeParameterLen{};
    Vector<UInt8> uncompressedFileSize{};
    Vector<UInt8> compressedFileSize{};

public:
    UInt64 fileSize{0};
    UInt64 uncompfileSize{0};

private:
    /* coverity[uncaught_exception] : No exception can be thrown; input size is validated (<=8), and only read access is performed. */
    static bool convertFileSize(UInt64& output, const Vector<UInt8>& data) // PRQA S 4678，4287  # output parameter is pure out-param
    {
        if (data.empty() || data.size() > 8) {
            ErrorL << "$38 Req file size too long";
            return false;
        }

        output = 0;
        for (size_t i = 0; i < data.size(); ++i) {
            // data[0] - MSB
            output |= static_cast<UInt64>(data[i]) << (8 * (data.size() - 1 - i));
        }
        return true;
    }
};

class UDS_36_TransmittingData : public UDSMessage
{
public:
    UDS_36_TransmittingData()
        : UDSMessage{SID_TRANS_DATA_36}
    {
    }

protected:
/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
    bool parseMsg(const Vector<UInt8>& buffer) override
    {
        Bool bRet = Deserialzers::parseMsg(buffer);
        bRet = bRet && getValue(blockSequenceCounter);
        bRet = bRet && getValue(data, buffer.size() - m_currentIndex);
        return bRet;
    }

public:
/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
    Vector<UInt8> serialzeMsg() override
    {
        std::ignore = setValue(m_sid);
        std::ignore = setValue(blockSequenceCounter);
        std::ignore = setValue(data);
        return Serialzers::serialzeMsg();
    }

/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
    Vector<UInt8> getPayload() override
    {
        std::ignore = setValue(m_sid);
        std::ignore = setValue(blockSequenceCounter);
        std::ignore = setValue(data);
        return UDSMessage::getPayload();
    }

public:
    UInt8 blockSequenceCounter{};
    Vector<UInt8> data{};
};

class UDS_37_RequestingtoExitDownloadingMode : public UDSMessage
{
public:
    UDS_37_RequestingtoExitDownloadingMode()
        : UDSMessage{SID_REQ_EXIT_DOWNLOAD_37}
    {
    }

public:
/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
    Vector<UInt8> serialzeMsg() override
    {
        std::ignore = setValue(m_sid);
        return Serialzers::serialzeMsg();
    }

protected:
};

class UDS_34_RequestingtoDownloadAck : public UDSMessage
{
public:
    UDS_34_RequestingtoDownloadAck()
        : UDSMessage{SID_REQ_DOWNLOAD_34_ACK}
    {
    }

public:
/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
    Vector<UInt8> serialzeMsg() override
    {
        STUB;
        setPayload();
        return Serialzers::serialzeMsg();
    }

    Vector<UInt8> getPayload() override
    {
        STUB;
        setPayload();
        return UDSMessage::getPayload();
    }

    UInt64 getMaxNumberOfBlockLength(void)
    {
        const UInt64 byte0 = maxNumberOfBlockLength[0];
        const UInt64 byte1 = maxNumberOfBlockLength[1];
        const UInt64 byte2 = maxNumberOfBlockLength[2];
        const UInt64 byte3 = maxNumberOfBlockLength[3];
        return static_cast<UInt64>(byte0 << 24) + static_cast<UInt64>(byte1 << 16) + static_cast<UInt64>(byte2 << 8) + byte3 - 2;
    }

    void setUdsNrcError(ara::diag::DiagUdsNrcErrc errCode)
    {
        if (hasError()) {
            m_udsNrcErrc = errCode;
        }
    }

    /* PRQA S 4287 EOF #RB_DEVIATION_PJ-W3_qacpp_4287 */
    /* PRQA S 4678 EOF #RB_DEVIATION_PJ-W3_qacpp_4678 */
    Bool getUdsNrcError(ara::diag::DiagUdsNrcErrc& errCode) const
    {
        if (hasError()) {
            errCode = m_udsNrcErrc;
        }
        return hasError();
    }

private:
    /* PRQA S 1724 EOF # RB_DEVIATION_PJ-W3_rcma_1724 */
    void setMaxNumberOfBlockLength(Vector<UInt8> data)
    {
        maxNumberOfBlockLength = std::move(data);
    }

/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
    void setPayload()
    {
        std::ignore = setValue(lengthFormatIdentifier);
        std::ignore = setValue(maxNumberOfBlockLength);
    }

public:

    UInt8 lengthFormatIdentifier{0x40};                            // max number of block is 4Byte
    Vector<UInt8> maxNumberOfBlockLength{0x00, 0x00, 0x50, 0x02};  // max num current set to 64KB
    ara::diag::DiagUdsNrcErrc m_udsNrcErrc{ara::diag::DiagUdsNrcErrc::kGeneralReject};
};

class UDS_35_RequestingtouploadAck : public UDSMessage
{
public:
    // 禁用默认构造，仅保留带参数构造（和你之前的类风格一致）
    UDS_35_RequestingtouploadAck() = delete;
    /**
     * @brief 构造函数
     * @param lengthFormatId: #2字节 LengthFormatIdentifier（决定m的大小）
     * @param maxBlockLength: 最大块长度数值（会按m字节大端序序列化）
     */
    explicit UDS_35_RequestingtouploadAck(UInt8 lengthFormatId, UInt64 maxBlockLength)
        : UDSMessage{0x75}  // #1字节：PositiveResponseServiceIdentifier=0x75
        , m_lengthFormatIdentifier(lengthFormatId)
        , m_maxNumberOfBlockLength(maxBlockLength)
    {
        // 校验LengthFormatIdentifier的合法性（0x00~0xF0，且m≤8）
        if (lengthFormatId > 0xF0 || lengthFormatId == 0) {
            // throw std::invalid_argument("LengthFormatIdentifier must be 0x01~0xF0");
        }
        m_blockLengthBytes = static_cast<size_t>(lengthFormatId); // m = LengthFormatIdentifier
    }

    Vector<UInt8> serialzeMsg() override
    {
        std::ignore = setValue(m_sid);
        std::ignore = setValue(m_lengthFormatIdentifier);
        // 3. 序列化#3~#n字节：MaxNumberOfBlockLength（m字节，MSB在前）
        Vector<UInt8> blockLengthBytes;
        // 按m字节截取maxBlockLength的高位字节（MSB在前）
        for (size_t i = 0; i < m_blockLengthBytes; i++) {
            size_t shift = 8 * (m_blockLengthBytes - 1 - i);
            UInt8 byteVal = static_cast<UInt8>((m_maxNumberOfBlockLength >> shift) & 0xFF);
            blockLengthBytes.push_back(byteVal);
        }
        std::ignore = setValue(blockLengthBytes); // 写入多字节
        return Serialzers::serialzeMsg();
    }

    // ========== 重写getPayload（和你之前的类风格一致） ==========
    Vector<UInt8> getPayload() override
    {
        std::ignore = setValue(m_sid);
        std::ignore = setValue(m_lengthFormatIdentifier);
        Vector<UInt8> blockLengthBytes;
        for (size_t i = 0; i < m_blockLengthBytes; i++) {
            size_t shift = 8 * (m_blockLengthBytes - 1 - i);
            UInt8 byteVal = static_cast<UInt8>((m_maxNumberOfBlockLength >> shift) & 0xFF);
            blockLengthBytes.push_back(byteVal);
        }
        std::ignore = setValue(blockLengthBytes);
        return UDSMessage::getPayload();
    }

    // ========== 反序列化（解析多字节MaxNumberOfBlockLength） ==========
    bool parseMsg(const Vector<UInt8>& buffer) override
    {
        if (!Deserialzers::parseMsg(buffer)) {
            setError(UDSError::UDSNG);
            return false;
        }
        // 1. 解析#1字节：PositiveResponseServiceIdentifier
        if (!getValue(m_sid) || m_sid != 0x75) {
            setError(UDSError::UDSNG);
            return false;
        }
        // 2. 解析#2字节：LengthFormatIdentifier
        if (!getValue(m_lengthFormatIdentifier)) {
            setError(UDSError::UDSNG);
            return false;
        }
        m_blockLengthBytes = static_cast<size_t>(m_lengthFormatIdentifier);
        // 3. 解析#3~#n字节：MaxNumberOfBlockLength（m字节，MSB在前）
        Vector<UInt8> blockLengthBytes;
        if (!getValue(blockLengthBytes, m_blockLengthBytes)) {
            setError(UDSError::UDSNG);
            return false;
        }
        // 拼接多字节为数值（MSB在前）
        m_maxNumberOfBlockLength = 0;
        for (UInt8 byteVal : blockLengthBytes) {
            m_maxNumberOfBlockLength = (m_maxNumberOfBlockLength << 8) | byteVal;
        }
        return true;
    }
    // ========== 字段访问接口 ==========
    UInt8 getLengthFormatIdentifier() const { return m_lengthFormatIdentifier; }
    UInt64 getMaxNumberOfBlockLength() const { return m_maxNumberOfBlockLength; }

public:
    // 公开成员变量（和你之前的类风格一致）
    UInt8 m_lengthFormatIdentifier{0};    // #2字节：LengthFormatIdentifier
    UInt64 m_maxNumberOfBlockLength{0};   // 最大块长度数值
    size_t m_blockLengthBytes{0};         // m：MaxNumberOfBlockLength的字节数
};

class UDS_38_RequestingtoTransferFileAck : public UDSMessage
{
public:
    UDS_38_RequestingtoTransferFileAck()
        : UDSMessage{SID_REQ_TRANSFER_FILE_38_ACK}
    {
    }

public:
/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
    Vector<UInt8> serialzeMsg() override
    {
        STUB;
        setPayload();
        return Serialzers::serialzeMsg();
    }

    Vector<UInt8> getPayload() override
    {
        STUB;
        setPayload();
        return UDSMessage::getPayload();
    }

    UInt64 getMaxNumberOfBlockLength(void)
    {
        const UInt64 byte0 = maxNumberOfBlockLength[0];
        const UInt64 byte1 = maxNumberOfBlockLength[1];
        const UInt64 byte2 = maxNumberOfBlockLength[2];
        const UInt64 byte3 = maxNumberOfBlockLength[3];
        return static_cast<UInt64>(byte0 << 24) + static_cast<UInt64>(byte1 << 16) + static_cast<UInt64>(byte2 << 8) + byte3;
    }

    void setUdsNrcError(ara::diag::DiagUdsNrcErrc errCode)
    {
        if (hasError()) {
            m_udsNrcErrc = errCode;
        }
    }

    /* PRQA S 4287 EOF #RB_DEVIATION_PJ-W3_qacpp_4287 */
    /* PRQA S 4678 EOF #RB_DEVIATION_PJ-W3_qacpp_4678 */
    Bool getUdsNrcError(ara::diag::DiagUdsNrcErrc& errCode) const
    {
        if (hasError()) {
            errCode = m_udsNrcErrc;
        }
        return hasError();
    }

    // to set the file position
    void setFilePosition(const Vector<UInt8>& position)
    {
        FilePosition = position;
    }

    // to set the data format
    void setDataFormat(UInt8 dataformat)
    {
        dataFormat = dataformat;
    }

private:
    /* PRQA S 1724 EOF # RB_DEVIATION_PJ-W3_rcma_1724 */
    void setMaxNumberOfBlockLength(Vector<UInt8> data)
    {
        maxNumberOfBlockLength = std::move(data);
    }

/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
    void setPayload()
    {
        const UInt8 wm = static_cast<UInt8>(workmode);
        std::ignore = setValue(wm);
        switch (workmode) {
        case WorkMode::AddFile:  // add file
        {
            std::ignore = setValue(lengthFormatIdentifier);
            std::ignore = setValue(maxNumberOfBlockLength);
            std::ignore = setValue(dataFormat);
            break;
        }
        case WorkMode::DeleteFile:  // delete file
        {
            break;
        }
        case WorkMode::ReplaceFile:  // replace file
        {
            std::ignore = setValue(lengthFormatIdentifier);
            std::ignore = setValue(maxNumberOfBlockLength);
            std::ignore = setValue(dataFormat);
            break;
        }
        case WorkMode::ReadFile:  // read file
        {
            std::ignore = setValue(lengthFormatIdentifier);
            std::ignore = setValue(maxNumberOfBlockLength);
            std::ignore = setValue(dataFormat);
            std::ignore = setValue(fileSizeParameterLen);
            std::ignore = setValue(uncompressedFileSize);
            std::ignore = setValue(compressedFileSize);
            break;
        }
        case WorkMode::ReadDir:  // read directory
        {
            std::ignore = setValue(lengthFormatIdentifier);
            std::ignore = setValue(maxNumberOfBlockLength);
            dataFormat = 0x00;
            std::ignore = setValue(dataFormat);
            std::ignore = setValue(fileSizeParameterLen);
            std::ignore = setValue(uncompressedFileSize);
            break;
        }
        case WorkMode::ResumeFile:
        {
            std::ignore = setValue(lengthFormatIdentifier);
            std::ignore = setValue(maxNumberOfBlockLength);
            std::ignore = setValue(dataFormat);
            std::ignore = setValue(FilePosition);
            break;
        }
        default: {
            ErrorL << "$38 Req Ack mode error";
            break;
        }
        }
    }

public:
    WorkMode workmode{};
    UInt8 lengthFormatIdentifier{0x04};                            // max number of block is 4Byte
    Vector<UInt8> maxNumberOfBlockLength{0x00, 0x01, 0x00, 0x02};  // max num current set to 64KB
    UInt8 dataFormat{0x10};
    UInt8 fileSizeParameterLen{};
    Vector<UInt8> uncompressedFileSize{};
    Vector<UInt8> compressedFileSize{};
    Vector<UInt8> FilePosition{};                              // resume default value form beginning
    ara::diag::DiagUdsNrcErrc m_udsNrcErrc{ara::diag::DiagUdsNrcErrc::kGeneralReject};
};

class UDS_36_TransmittingDataAck : public UDSMessage
{
public:
    UDS_36_TransmittingDataAck()
        : UDSMessage{SID_TRANS_DATA_36_ACK}
        , blockSequenceCounter{0}
    {
    }
/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
    Vector<UInt8> serialzeMsg() override
    {
        std::ignore = setValue(blockSequenceCounter);
        std::ignore = setValue(transferResponseParameterRecord);
        return Serialzers::serialzeMsg();
    }

/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
    Vector<UInt8> getPayload() override
    {
        std::ignore = setValue(blockSequenceCounter);
        std::ignore = setValue(transferResponseParameterRecord);
        return UDSMessage::getPayload();
    }

    void setUdsNrcError(ara::diag::DiagUdsNrcErrc errCode)
    {
        if (hasError()) {
            m_udsNrcErrc = errCode;
        }
    }

    Bool getUdsNrcError(ara::diag::DiagUdsNrcErrc& errCode) const
    {
        if (hasError()) {
            errCode = m_udsNrcErrc;
        }
        return hasError();
    }

    UInt8 blockSequenceCounter;
    Vector<UInt8> transferResponseParameterRecord{};
    ara::diag::DiagUdsNrcErrc m_udsNrcErrc{ara::diag::DiagUdsNrcErrc::kGeneralReject};
};

class UDS_37_RequestingtoExitDownloadingModeAck : public UDSMessage
{
public:
    UDS_37_RequestingtoExitDownloadingModeAck()
        : UDSMessage{SID_REQ_EXIT_DOWNLOAD_37_ACK}
    {
    }
    Vector<UInt8> serialzeMsg() override
    {
        return Serialzers::serialzeMsg();
    }

    Vector<UInt8> getPayload() override
    {
        return UDSMessage::getPayload();
    }
    void setUdsNrcError(ara::diag::DiagUdsNrcErrc errCode)
    {
        if (hasError()) {
            m_udsNrcErrc = errCode;
        }
    }

    Bool getUdsNrcError(ara::diag::DiagUdsNrcErrc& errCode) const
    {
        if (hasError()) {
            errCode = m_udsNrcErrc;
        }
        return hasError();
    }

private:
    ara::diag::DiagUdsNrcErrc m_udsNrcErrc{ara::diag::DiagUdsNrcErrc::kGeneralReject};
};

}  // namespace otaclient
}  // namespace bsw
}  // namespace bosch

#endif  //UDSMESSAGE_HPP
