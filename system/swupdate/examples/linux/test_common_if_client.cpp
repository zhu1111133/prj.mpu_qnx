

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

/// @file         examples/linux/test_common_if_client.cpp
/// @brief
/// @copyright    Robert Bosch GmbH 2023
/// @author       XQU7SGH
/// @version
/// @remarks

#include <iostream>
#include <unistd.h>
#include <typesdefine.hpp>

#include <Poco/Net/DatagramSocket.h>
#include <Poco/Net/SocketAddress.h>
#include <Poco/Timestamp.h>
#include <Poco/DateTimeFormatter.h>

#include "logcontextcapturer.hpp"
#include "sourcelocation.hpp"
#include "consolechannel.hpp"
#include "oncetoken.hpp"
#include "threadhelper.hpp"
#include "logwrapper.hpp"
#include "filechannel.hpp"
#include "serialzers.hpp"
#include "event.hpp"

/**
 * @brief https://inside-docupedia.bosch.com/confluence/display/wave3/ORIN-BootChain
 */

using namespace std;
using namespace bosch::bsw;
using namespace bosch::bsw::swupdate::log;
using namespace bosch::bsw::swupdate::utl;

using bosch::bsw::swupdate::com::SeqId;
using DatagramSocket = Poco::Net::DatagramSocket;
using SocketAddress = Poco::Net::SocketAddress;
using Timespan = Poco::Timespan;

using BlockID = enum class NVBlockID : uint8_t {
    BootChainBlockID = 0x14U,
};

using FunctionID = enum class NVFunctionID : uint8_t {
    DefaultID = 0x00U,
    SetDefaultBootChain = 0x01U,
    SetNextBootChain = 0x02U,
    GetDefaultBootChain = 0x03U,
    GetActiveBootChain = 0x04U,
};

using SocID = enum class NVSocID : uint8_t {
    TEGRA_X1 = 0x00U,
};

using BootChainID = enum class NVBootChainID : uint8_t {
    BootChainA = 0x00U,
    BootChainB = 0x01U,
    BootChainC = 0x02U,
    BootChainD = 0x03U,
};

using RetTypes = enum class NVRetTypes : uint8_t {
    Success = 0x55U,
    DataOutofRange = 0xF2,     // Response data out of range, such as Default BootChain in NVM out of range when SOC request to get default BootChain
    FunctionIDInvalid = 0xF3,  // Function ID Invalid
    ConditionNotMeet = 0xF5,   // Not Use
    DataLengthError = 0xF6,    // Data Length Error
    CheckSumError = 0xFD,      // CheckSum Error
    DataInvalid = 0xFE,        // Data Length Error Parameter of request message out of range
    BlockIDInvalid = 0xFF,     // CheckSum Error

};

inline std::ostringstream& operator<<(std::ostringstream& out, BootChainID bootChainId)
{
    const std::ios::fmtflags ostFlag(out.flags());
    static Map<BootChainID, String> strMap =
        {
            {BootChainID::BootChainA, "Chain A"},
            {BootChainID::BootChainB, "Chain B"},
            {BootChainID::BootChainC, "Chain C"},
            {BootChainID::BootChainD, "Chain D"},

        };
    out << strMap[bootChainId];

    out.flags(ostFlag);
    return out;
}

class NvMsgResDecoder : public Deserialzers
{
public:
    UInt8 getRespID() const
    {
        return m_respID;
    }
    BlockID getBlockId() const
    {
        return m_blockId;
    }
    FunctionID getFunctionId() const
    {
        return m_functionId;
    }
    UInt8 getErrorCode() const
    {
        return m_errorCode;
    }
    UInt16 getDataLen() const
    {
        return m_dataLen;
    }
    const Vector<UInt8>& getPayload() const
    {
        return m_payload;
    }
    UInt8 getChecksum() const
    {
        return m_checksum;
    }
    bool checkRespID()
    {
        return m_respID == 0xF0U;
    }

protected:
    virtual bool parseMsg(const Vector<UInt8>& buffer) override
    {
        Bool bRet = Deserialzers::parseMsg(buffer);
        bRet = bRet && getValue(m_respID);
        bRet = bRet && getValue(m_blockId);
        bRet = bRet && getValue(m_functionId);
        bRet = bRet && getValue(m_errorCode);
        bRet = bRet && getValue(m_dataLen);
        bRet = bRet && getValue(m_payload, m_dataLen);
        UInt64 index = getCurrentIndex();

        UInt8 checksum{0x00};

        for (UInt64 i = 0; i < index; i++) {
            checksum = checksum ^ buffer[i];
        }
        checksum = checksum & 0xFF;

        bRet = bRet && getValue(m_checksum);
        InfoL << "Len:" << index << " check sum is:" << std::hex << static_cast<UInt32>(checksum) << "->" << std::hex << static_cast<UInt32>(m_checksum);

        bRet = bRet && (m_checksum == checksum);
        return bRet;
    }

protected:
    UInt8 m_respID;
    BlockID m_blockId;
    FunctionID m_functionId;
    UInt8 m_errorCode;
    UInt16 m_dataLen;
    Vector<UInt8> m_payload;
    UInt8 m_checksum;
};

class NvMsgBaseReq : public Serialzers
{
public:
    NvMsgBaseReq(BlockID blockId, FunctionID functionId, UInt16 dataLen)
        : m_blockId{blockId}
        , m_functionId{functionId}
        , m_dataLen{dataLen}
    {
        // Request Data0 is socid (00)
        m_payload.push_back(static_cast<UInt8>(SocID::TEGRA_X1));
    }
    Vector<UInt8> serialzeMsg() override
    {
        setValue(m_blockId);
        setValue(m_functionId);
        setValue(m_dataLen);
        setValue(m_payload);

        for (auto byte : m_buffer) {
            m_checksum = m_checksum ^ byte;
        }
        m_checksum = m_checksum & 0xFF;

        setValue(m_checksum);
        return Serialzers::serialzeMsg();
    }

    virtual bool isRespHeadMatch(const Vector<UInt8>& data)
    {
        bool bRet{false};
        if (m_msgDecode.deserialzeMsg(data)) {
            if (m_msgDecode.getRespID() == 0xF0) {
                if (m_msgDecode.getBlockId() == m_blockId) {
                    if (m_msgDecode.getFunctionId() == m_functionId) {
                        bRet = true;
                    }
                    else {
                        ErrorL << "function id not match";
                    }
                }
                else {
                    ErrorL << "block id not match";
                }
            }
            else {
                ErrorL << "resp id not match";
            }
        }
        else {
            ErrorL << "deserialze Msg not match";
        }
        return bRet;
    }

protected:
    NvMsgResDecoder m_msgDecode{};

    BlockID m_blockId{BlockID::BootChainBlockID};
    FunctionID m_functionId{FunctionID::DefaultID};
    UInt16 m_dataLen{0x00};
    Vector<UInt8> m_payload{};
    UInt8 m_checksum{0x00};
};

class SetDefaultBootChainReq : public NvMsgBaseReq
{
public:
    SetDefaultBootChainReq()
        : NvMsgBaseReq(BlockID::BootChainBlockID, FunctionID::SetDefaultBootChain, 2)
    {
    }
    void setDefaultBootChain(BootChainID chainID)
    {
        m_payload.push_back(static_cast<UInt8>(chainID));
    }

private:
};

class SetNextBootChainReq : public NvMsgBaseReq
{
public:
    SetNextBootChainReq()
        : NvMsgBaseReq(BlockID::BootChainBlockID, FunctionID::SetNextBootChain, 2)
    {
    }
    void setNextBootChain(BootChainID chainID)
    {
        m_payload.push_back(static_cast<UInt8>(chainID));
    }

private:
};

class GetActiveBootChainReq : public NvMsgBaseReq
{
public:
    GetActiveBootChainReq()
        : NvMsgBaseReq(BlockID::BootChainBlockID, FunctionID::GetActiveBootChain, 1)
    {
    }

    RetTypes getActiveBootChainFromResp(BootChainID& bootChainId)
    {
        RetTypes bRet{RetTypes::DataInvalid};

        if (m_msgDecode.getDataLen() == 2) {
            SocID socid = static_cast<SocID>(m_msgDecode.getPayload().at(0));
            if (socid == SocID::TEGRA_X1) {
                bRet = RetTypes::Success;
                bootChainId = static_cast<BootChainID>(m_msgDecode.getPayload().at(1));
            }
        }

        return bRet;
    }
};

class GetDefaultBootChainReq : public NvMsgBaseReq
{
public:
    GetDefaultBootChainReq()
        : NvMsgBaseReq(BlockID::BootChainBlockID, FunctionID::GetDefaultBootChain, 1)
    {
    }

    RetTypes getDefaultBootChainFromResp(BootChainID& bootChainId)
    {
        RetTypes bRet{RetTypes::DataInvalid};

        if (m_msgDecode.getDataLen() == 2) {
            SocID socid = static_cast<SocID>(m_msgDecode.getPayload().at(0));
            if (socid == SocID::TEGRA_X1) {
                bRet = RetTypes::Success;
                bootChainId = static_cast<BootChainID>(m_msgDecode.getPayload().at(1));
            }
        }

        return bRet;
    }

private:
};

void printData(Vector<UInt8> buff)
{
    stringstream ss;
    for (auto byte : buff) {
        ss << std::setw(2) << std::hex << std::setfill('0') << static_cast<UInt32>(byte) << " ";
    }
    DebugL << ss.str();
}

class BootChainRequester
{
public:
    BootChainRequester(const String& clientIP, UInt16 clientSendPort, const String& serverIP, UInt16 serverRecvPort)
        : m_clientIP{clientIP}
        , m_clientSendPort{clientSendPort}
        , m_serverIP{serverIP}
        , m_serverRecvPort{serverRecvPort}
    {
        this->connect();
    }
    RetTypes SetNextBootChain(BootChainID bootchain);
    RetTypes SetDefaultBootChain(BootChainID bootchain);
    RetTypes GetActive_BootChain(BootChainID& bootchain);
    RetTypes GetDefaultBootChain(BootChainID& bootchain);

private:
    RetTypes sendAndrecvMessage(const Vector<UInt8>& senderData, Vector<UInt8>& recvData);
    bool connect();
    bool sendBytes(const Vector<UInt8>& data, UInt32 timeout);
    bool receiveFrom(Vector<UInt8>& data, SocketAddress& sender, UInt32 timeout);

    String m_clientIP{};
    UInt16 m_clientSendPort{};
    String m_serverIP{};
    UInt16 m_serverRecvPort{};
    DatagramSocket m_DatagramSocket;
};

bool BootChainRequester::connect()
{
    bool bRet{false};
    try {
        SocketAddress clientAddress(m_clientIP.c_str(), m_clientSendPort);
        m_DatagramSocket.bind(clientAddress);
    }
    catch (...) {
        ErrorL << "bind  failed " << m_clientIP.c_str() << " " << m_clientSendPort;
        bRet = true;
    }

    try {
        SocketAddress serverAddress(m_serverIP.c_str(), m_serverRecvPort);
        m_DatagramSocket.connect(serverAddress);
        bRet = true;
    }
    catch (...) {
        ErrorL << "connect  failed " << m_serverIP.c_str() << " " << m_serverRecvPort;
    }

    return bRet;
}

RetTypes BootChainRequester::SetNextBootChain(BootChainID bootchain)
{
    RetTypes bRet{RetTypes::DataInvalid};
    SetNextBootChainReq setNextBootChainReq{};

    setNextBootChainReq.setNextBootChain(bootchain);

    Vector<UInt8> sendData = setNextBootChainReq.serialzeMsg();
    // send data size shall be 512
    sendData.resize(512, 0);
    //    printData(sendData);

    // receive data size shall be 100
    Vector<UInt8> recvData{0};
    recvData.resize(100, 0);

    this->sendAndrecvMessage(sendData, recvData);

    if (setNextBootChainReq.isRespHeadMatch(recvData)) {
        bRet = RetTypes::Success;
    }

    return bRet;
}
RetTypes BootChainRequester::SetDefaultBootChain(BootChainID bootchain)
{
    RetTypes bRet{RetTypes::DataInvalid};
    SetDefaultBootChainReq setDefaultBootChainReq{};

    setDefaultBootChainReq.setDefaultBootChain(bootchain);

    Vector<UInt8> sendData = setDefaultBootChainReq.serialzeMsg();
    // send data size shall be 512
    sendData.resize(512, 0);
    //    printData(sendData);

    // receive data size shall be 100
    Vector<UInt8> recvData{0};
    recvData.resize(100, 0);

    this->sendAndrecvMessage(sendData, recvData);

    if (setDefaultBootChainReq.isRespHeadMatch(recvData)) {
        bRet = RetTypes::Success;
    }

    return bRet;
}

RetTypes BootChainRequester::GetActive_BootChain(BootChainID& bootchain)
{
    RetTypes bRet{RetTypes::DataInvalid};
    GetActiveBootChainReq activeBootChainReq{};
    Vector<UInt8> sendData = activeBootChainReq.serialzeMsg();
    // send data size shall be 512
    sendData.resize(512, 0);
    //    printData(sendData);

    // receive data size shall be 100
    Vector<UInt8> recvData{0};
    recvData.resize(100, 0);

    this->sendAndrecvMessage(sendData, recvData);

    if (activeBootChainReq.isRespHeadMatch(recvData)) {
        bRet = activeBootChainReq.getActiveBootChainFromResp(bootchain);
    }

    return bRet;
}
RetTypes BootChainRequester::GetDefaultBootChain(BootChainID& bootchain)
{
    RetTypes bRet{RetTypes::DataInvalid};
    GetDefaultBootChainReq defaultBootChainReq{};
    Vector<UInt8> sendData = defaultBootChainReq.serialzeMsg();
    // send data size shall be 512
    sendData.resize(512, 0);
    //    printData(sendData);

    // receive data size shall be 100
    Vector<UInt8> recvData{0};
    recvData.resize(100, 0);

    this->sendAndrecvMessage(sendData, recvData);

    if (defaultBootChainReq.isRespHeadMatch(recvData)) {
        bRet = defaultBootChainReq.getDefaultBootChainFromResp(bootchain);
    }

    return bRet;
}

bool BootChainRequester::sendBytes(const Vector<UInt8>& data, UInt32 timeout)
{
    STUB;
    bool bRet{false};
    //    if(m_DatagramSocket.available())
    {
        try {
            // m_DatagramSocket.setSendTimeout(Timespan{timeout});
            UInt32 sendByteNum = m_DatagramSocket.sendBytes(data.data(), static_cast<int>(data.size()));
            if (sendByteNum == data.size()) {
                bRet = true;
            }
            else {
                ErrorL << "Send Bytes not match!";
            }
        }
        catch (...) {
            ErrorL << "Error when invoke the sendBytes";
        }
    }
    //    else
    //    {
    //        ErrorL << "Socket is not avaiable";
    //    }
    return bRet;
}

bool BootChainRequester::receiveFrom(Vector<UInt8>& data, SocketAddress& sender, UInt32 timeout)
{
    STUB;
    bool bRet{false};
    data.resize(1024, 0);
    // m_DatagramSocket.setReceiveTimeout(Timespan{timeout});
    try {
        UInt32 recvNum = m_DatagramSocket.receiveFrom(data.data(), static_cast<int>(data.size() - 1), sender);
        if (recvNum > 0) {
            printData(data);
        }
        else {
            ErrorL << "Error recv size is 0";
        }
    }
    catch (...) {
        ErrorL << "Error due to invoke receiveFrom";
    }

    return bRet;
}

RetTypes BootChainRequester::sendAndrecvMessage(const Vector<UInt8>& senderData, Vector<UInt8>& recvData)
{
    if (this->sendBytes(senderData, 1000 * 1000)) {
        SocketAddress sender;
        if (this->receiveFrom(recvData, sender, 1000 * 1000)) {
            printData(recvData);
        }
    }

    return RetTypes::DataInvalid;
}

int main()
{
    LogChannel::Ptr logChannel = make_shared<ConsoleChannel>("aaa", LogLevel::LTrace);
    Logger::get()->add(logChannel);
    ThreadHelper::setThreadName("test_log");
    BootChainRequester requester{"10.43.0.28", 5001, "10.43.0.147", 5001};

    std::string cmd_line;
    while (cin.good()) {
        InfoL << "1.GetActiveBootChain" << endl;
        InfoL << "2.GetDefaultBootChain" << endl;
        InfoL << "3.SetNextBootChain" << endl;
        InfoL << "4.SetDefaultBootChain" << endl;
        InfoL << "0.exit" << endl;

        DebugL << "> please input action number:" << endl;
        try {
            cout << "> ";
            getline(cin, cmd_line);
            if (cmd_line == "1") {
                BootChainID bootchain;
                if (requester.GetActive_BootChain(bootchain) == RetTypes::Success) {
                    WarnL << "ActiveBootChain: " << bootchain;
                }
            }
            else if (cmd_line == "2") {
                BootChainID bootchain;
                if (requester.GetDefaultBootChain(bootchain) == RetTypes::Success) {
                    WarnL << "DefaultBootChain: " << bootchain;
                }
            }
            else if (cmd_line == "3") {
                std::string chain_name{""};
                DebugL << "> please input Chain (A/B):" << endl;
                cout << "> ";
                getline(cin, chain_name);

                if (chain_name == "A") {
                    if (requester.SetNextBootChain(BootChainID::BootChainA) == RetTypes::Success) {
                        InfoL << "Success";
                    }
                }
                else if (chain_name == "B") {
                    if (requester.SetNextBootChain(BootChainID::BootChainB) == RetTypes::Success) {
                        InfoL << "Success";
                    }
                }
                else {
                    ErrorL << "Chain input error";
                }
            }
            else if (cmd_line == "4") {
                std::string chain_name{""};
                DebugL << "> please input Chain (A/B):" << endl;
                cout << "> ";
                getline(cin, chain_name);

                if (chain_name == "A") {
                    if (requester.SetDefaultBootChain(BootChainID::BootChainA) == RetTypes::Success) {
                        InfoL << "Success";
                    }
                }
                else if (chain_name == "B") {
                    if (requester.SetDefaultBootChain(BootChainID::BootChainB) == RetTypes::Success) {
                        InfoL << "Success";
                    }
                }
                else {
                    ErrorL << "Chain input error";
                }
            }

            else if (cmd_line == "0") {
                return 0;
            }
            else {
                ErrorL << "Action error" << std::endl;
            }
        }
        catch (std::exception& ex) {
            ErrorL << ex.what() << endl;
        }

        std::cout << "\n---------------------------------------------------------------" << std::endl;
    }

    //    for(;;)
    //    {
    //        Poco::Timestamp now;
    //        std::string request = Poco::DateTimeFormatter::format(now,"<14>%w %f %H:%M:%S Hello, world!");
    //
    //
    //        dgs.sendBytes(request.data(), request.size());
    //
    //        Poco::Net::SocketAddress sender;
    //        std::cout << "wait.." <<std::endl;
    //        int n = dgs.receiveFrom(buffer, sizeof(buffer)-1, sender);
    //        buffer[n] = '\0';
    //        std::cout << sender.toString() << ": " << buffer << std::endl;
    //        sleep(1);
    //    }

}  //main
