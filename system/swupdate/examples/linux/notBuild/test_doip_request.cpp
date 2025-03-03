#include <algorithm>
#include <chrono>
#include <iostream>
#include <sstream>
#include <thread>
#include <csignal>
#include <unistd.h>
#include <ctime>
#include <span>
#include <stdbool.h>
#include <stdlib.h>

#include "typesdefine.hpp"
#include "executable.hpp"

// #include "tcprequest.hpp"
// #include "logcontextcapturer.hpp"
// #include "doipmessagerequest.hpp"
// #include "mcuupdaterequest.hpp"
// #include "hexfileparseintel.hpp"
// #include "fileUtility.hpp"

using namespace std;
using namespace chrono;
// using namespace bosch::bsw::swupdate::doip;

// namespace Executable
// {
// static void signalHandler(std::int32_t signal)
// {
//     static_cast<void>(signal);
//     Executable::stopMain = true;
// }
// }  // namespace Executable

void printCurrentTime(UInt8& year, UInt8& month, UInt8& day)
{
    time_t now = time(NULL);
    tm* tm_t = localtime(&now);
    std::stringstream ss;
    ss << tm_t->tm_year + 1900 << "-" << tm_t->tm_mon + 1 << "-" << tm_t->tm_mday
       << "_" << tm_t->tm_hour << ":" << tm_t->tm_min << ":" << tm_t->tm_sec << std::endl;
    std::cout << ss.str() << std::endl;

    if (tm_t->tm_year + 1900 > 2000) {
        year = (tm_t->tm_year + 1900) - 2000;
    }
    else {
        year = 0;
    }
    month = (tm_t->tm_mon + 1);
    day = tm_t->tm_mday;
}

// int main()
// {
//     cout << "DoipMessageRequest:  main() begin"<< endl;
//     MasterMcuUpdateRequest masterMcuDoipMessageRequest{};

//     cout << "DoipMessageRequest:  before connectUds " << endl;
//     // setp 1: routing activation request
//     masterMcuDoipMessageRequest.connectUds();
//     cout << endl;

//     std::thread recvThread(readUdsMsg, std::ref(masterMcuDoipMessageRequest));
//     recvThread.detach();

//     UInt32 sendBytes{0};
//     // step 2: diagnostic session control
//     UInt8 send1002Cmd[] = {0x10, 0x02};
//     sendBytes = masterMcuDoipMessageRequest.sendUds(send1002Cmd, 2);
//     UInt8 send1002CmdResponse[20] = {0};
//     masterMcuDoipMessageRequest.recvUds(send1002CmdResponse, 20);
//     cout << endl;

//     // step 3.1: security access authentication
//     setRecvMsgFlag(true);
//     UInt8 securityAccessAuthenticationCmd[] = { 0x27, 0x11 };
//     UInt8 securityAccessAuthenticationCmdResponse[20] = {0};
//     sendBytes = masterMcuDoipMessageRequest.sendUds(securityAccessAuthenticationCmd, 2);
//     printCurrentTime();

//     std::this_thread::sleep_for(std::chrono::seconds(DOIP_REQUEST_ACK_TIMEOUT));
//     // step 3.2: security access authentication
//     UInt8 securityAccessAuthenticationCmd_1[] = { 0x27, 0x12, 0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07,\
//                                                   0x08, 0x09, 0x10, 0x11, 0x12, 0x13, 0x14, 0x15, 0x16
//                                                 };
//     UInt8 securityAccessAuthenticationCmdResponse_1[20] = {0};
//     sendBytes = masterMcuDoipMessageRequest.sendUds(securityAccessAuthenticationCmd_1, 18);
//     printCurrentTime();

//     // Writing fingerprint data
//     std::this_thread::sleep_for(std::chrono::seconds(DOIP_REQUEST_ACK_TIMEOUT));
//     UInt8 fingerprintDataWrite[] = { 0x2E, 0xF1, 0x84, 0xFF, 0x12, 0x34, 0x4F, 0x54, 0x41, 0x46, 0x69,\
//                                      0x6e, 0x67, 0x65, 0x72, 0x50, 0x72, 0x69, 0x6e, 0x74, 0x35, 0x36
//                                    };
//     sendBytes = masterMcuDoipMessageRequest.sendUds(fingerprintDataWrite, 22);
//     printCurrentTime();

//     // Erasing the memory
//     std::this_thread::sleep_for(std::chrono::seconds(DOIP_REQUEST_ACK_TIMEOUT));
//     UInt8 ErasingMemoryCmd[] = { 0x31, 0x01, 0xff, 0x00, 0x44, 0x80, 0x0f, 0x00, 0x00, 0x00, 0xc6, 0x00, 0x00 };
//     sendBytes = masterMcuDoipMessageRequest.sendUds(ErasingMemoryCmd, 13);
//     printCurrentTime();

//     // Request downing the update package
//     std::this_thread::sleep_for(std::chrono::seconds(DOIP_REQUEST_ACK_TIMEOUT));
//     UInt8 RequestDownloadingCmd[] = { 0x34, 0x00, 0x44, 0x80, 0x0f, 0x00, 0x00, 0x00, 0xc6, 0x00, 0x00 };
//     sendBytes = masterMcuDoipMessageRequest.sendUds(RequestDownloadingCmd, 11);
//     printCurrentTime();

//     // request exit downloading
//     std::this_thread::sleep_for(std::chrono::seconds(DOIP_REQUEST_ACK_TIMEOUT));
//     UInt8 requestExitDowndlingCmd[] = {0x37};
//     sendBytes = masterMcuDoipMessageRequest.sendUds(requestExitDowndlingCmd, 1);
//     printCurrentTime();

//     std::this_thread::sleep_for(std::chrono::seconds(30));
//     setRecvMsgFlag(false);
//     cout << "DoipMessageRequest: main() end" << endl;
//     return 0;
// }

// using bosch::bsw::swupdate::hexparse::HexFileParser_Intel;
// using bosch::bsw::swupdate::hexparse::FileLoader;

// void doMcuUpdate(String path)
// {
//     if(access(path.c_str(), R_OK) == 0) {
//         printCurrentTime();
//         MasterMcuUpdateRequest::getInstance().sessionControl();
//         MasterMcuUpdateRequest::getInstance().getAckFromSessionControl();

//         printCurrentTime();
//         MasterMcuUpdateRequest::getInstance().securityAccess_2711();
//         MasterMcuUpdateRequest::getInstance().getAckFromSecurityAccess_2711();

//         printCurrentTime();
//         Vector<UInt8> secKey{ 0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08, 0x09, 0x0a, 0x0b, 0x0c, 0x0d, 0x0e, 0x0f, 0x00 };
//         MasterMcuUpdateRequest::getInstance().securityAccess_2712(secKey);
//         MasterMcuUpdateRequest::getInstance().getAckFromSecurityAccess_2712();

//         printCurrentTime();
//         MasterMcuUpdateRequest::getInstance().writeFingPrint(0x12, 0x34, 0x56, "OTA001");
//         MasterMcuUpdateRequest::getInstance().getAckFromWriteFingPrint();

//         printCurrentTime();
//         MasterMcuUpdateRequest::getInstance().eraseMemory(MCU_MEMORY_ADDRESS, MCU_MEMORY_SIZE);
//         MasterMcuUpdateRequest::getInstance().getAckFromEraseMemory();

//         printCurrentTime();
//         MasterMcuUpdateRequest::getInstance().requestDownload(MCU_MEMORY_ADDRESS, MCU_MEMORY_SIZE);
//         MasterMcuUpdateRequest::getInstance().getAckFromRequestDownload();

//         const size_t MCU_TRANSFER_DATA_LEN = 6144;
//         FileLoader fileLoader;
//         fileLoader.LoadFile(path.c_str());
//         HexFileParser_Intel parser(&fileLoader);

//         Vector<UInt8> vSendData;
//         vSendData.resize(MCU_TRANSFER_DATA_LEN);
//         char * pData = (char *)vSendData.data();
//         int readSize = parser.GetDataRecord(pData, MCU_TRANSFER_DATA_LEN);
//         while(readSize > 0 ) {
//             for(int i=0; i< 64; i++) {
//                 std::cout << int(vSendData[i]) << " ";
//             }
//             Span<UInt8> sendData{ vSendData };
//             if(!MasterMcuUpdateRequest::getInstance().requestTransferData(sendData)) {
//                 std::cout << " transfer data failed !!!!!!!" << std::endl;
//                 exit;
//             }

//             readSize = parser.GetDataRecord(pData, MCU_TRANSFER_DATA_LEN);
//         }

// int fd = open(mcuFirmwarePath.c_str(), O_RDONLY);
// std::cout << "fd: " << fd;
// if (fd == -1) {
//     std::cout << "can't open file: " << mcuFirmwarePath <<std::endl;
//     return -1;
// }
// const int payloadSize = 16354 -2;
// UInt8* buf = new UInt8[payloadSize + 1];
// int index = 0;
// while (true) {
//     memset(buf, 0x0, payloadSize + 1);
//     ssize_t n = read(fd, buf, payloadSize);
//     if (n != payloadSize) {
//         std::cout << "n: " << n << std::endl;
//         if (n == 0) {
//             std::cout << "read file done" << std::endl;
//             close(fd);
//             break;
//         }
//     }
//     Vector<UInt8> vec(buf, buf + n);
//     Span<UInt8> sendData{ vec };
//     if(!MasterMcuUpdateRequest::getInstance().requestTransferData(sendData)) {
//         std::cout << " transfer data failed !!!!!!!" << std::endl;
//         exit;
//     }
//     // MasterMcuUpdateRequest::getInstance().getAckFromRequestTransferData();
// }
// close(fd);

//     printCurrentTime();
//     MasterMcuUpdateRequest::getInstance().requestTransferExit();
//     MasterMcuUpdateRequest::getInstance().getAckFromRequestTransferExit();

//     printCurrentTime();
//     MasterMcuUpdateRequest::getInstance().securitySignVerify();
//     MasterMcuUpdateRequest::getInstance().getAckFromSecuritySignVerify();

//     printCurrentTime();
//     MasterMcuUpdateRequest::getInstance().programDependencyCheck();
//     MasterMcuUpdateRequest::getInstance().getAckFromProgramDependencyCheck();
// }
// }

int main()
{
    std::cout << "DoipMessageRequest:  main() begin" << endl;
    UInt8 year = 0;
    UInt8 month = 0;
    UInt8 day = 0;
    std::cout << "y-m-d: " << int(year) << " " << int(month) << " " << int(day) << endl;
    printCurrentTime(year, month, day);
    std::cout << "y-m-d: " << int(year) << " " << int(month) << " " << int(day) << endl;
    std::this_thread::sleep_for(std::chrono::milliseconds(1000));

    //printCurrentTime();
    // std::signal(SIGINT, &Executable::signalHandler);
    // std::signal(SIGTERM, &Executable::signalHandler);

    // const std::string masterMcuFirmwarePath("/cache/update/hhi2sgh/artefact_0/DASY_APL_GACA18Y.hex");
    // const std::string slaveMcuFirmwarePath("/cache/update/hhi2sgh/artefact_1/DASY_APL_GACA18Y_SLAVE.hex");
    // doMcuUpdate(masterMcuFirmwarePath);
    // std::this_thread::sleep_for(std::chrono::milliseconds(10000));

    // doMcuUpdate(slaveMcuFirmwarePath);
    // //Wait for someone to stop the executable via a SIGINT (ctrl+C)
    // while (Executable::stopMain.load() == false) {
    //     std::this_thread::sleep_for(std::chrono::milliseconds(500));
    // }

    //masterMcuUpdate.stopUpdateTcpRequest();
    std::cout << "Main: Stopped!";
    return 0;
}
