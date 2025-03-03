

/// ==============================================================================
/// C O P Y R I G H T
/// ------------------------------------------------------------------------------
/// Copyright (c) 2022 by Robert Bosch GmbH. All rights reserved.
///
/// The reproduction, distribution and utilization of this file as
/// well as the communication of its contents to others without express
/// authorization is prohibited. Offenders will be held liable for the
/// payment of damages. All rights reserved in the event of the grant
/// of a patent, utility model or design.
/// ==============================================================================

/// @file         examples/linux/test_streamsocket.cpp
/// @brief
/// @copyright    Robert Bosch GmbH 2022
/// @author       XQU7SGH
/// @version
/// @remarks
#include "Poco/Net/StreamSocket.h"

#include "Poco/Net/SocketAddress.h"
#include "Poco/Net/StreamSocket.h"
#include "Poco/Net/SocketStream.h"
#include "Poco/StreamCopier.h"
#include <iostream>
#include "logcontextcapturer.hpp"
#include "sourcelocation.hpp"
#include "consolechannel.hpp"
#include "oncetoken.hpp"
#include "threadhelper.hpp"
#include "logwrapper.hpp"
#include "filechannelbase.hpp"
#include "udsmessage.hpp"
#include "ridmessage.hpp"
#include "didmessage.hpp"

using namespace bosch::bsw::swupdate::log;
using namespace bosch::bsw::swupdate::utl;
int main(int argc, char** argv)
{
    const char* ipaddr = "127.0.0.1";            // the server address.
    Poco::Net::SocketAddress sa(ipaddr, 30000);  // the server port.
    Poco::Net::StreamSocket socket(sa);
    Poco::Net::SocketStream str(socket);

    LogChannel::Ptr logChannel = make_shared<ConsoleChannel>("aaa", LogLevel::LError);
    FileChannelBase::Ptr filechannel = make_shared<FileChannelBase>("filechannel", "./test.log");

    Logger::get()->add(logChannel);
    Logger::get()->add(filechannel);
    Logger::get()->setLevel(LogLevel::LDebug);

    std::string cmd_line;
    while (cin.good()) {
        InfoL << "1.create $38" << endl;
        InfoL << "2.create $36" << endl;
        InfoL << "3.create $37" << endl;
        InfoL << "4.create $31 01 DD03" << endl;
        InfoL << "5.create $22 F0F2" << endl;
        InfoL << "6.create $31 01 DD02" << endl;
        InfoL << "0.exit" << endl;

        Vector<UInt8> data_36;
        for (int i = 0; i < 1024; i++) {
            data_36.push_back(0x30);
        }

        DebugL << "> please input action number:" << endl;
        try {
            cout << "> ";
            getline(cin, cmd_line);
            if (cmd_line == "1") {
                bosch::bsw::otaclient::UDS_38_RequestingtoTransferFile uds38RequestingtoTransferFile{};
                uds38RequestingtoTransferFile.workmode = 0x03;
                UInt8 filepath[] = "/cache/update/update.zip";
                Span<UInt8> path{filepath};

                uds38RequestingtoTransferFile.filePathLen = path.size();
                TraceL << "filePathLen" << int(uds38RequestingtoTransferFile.filePathLen);

                uds38RequestingtoTransferFile.filePath = path;
                uds38RequestingtoTransferFile.dataForamt = 0x00;

                UInt8 len[] = {0x00, 0x00, 0x00, 0x01};
                uds38RequestingtoTransferFile.fileSizeParameterLen = 0x04;

                uds38RequestingtoTransferFile.uncompressedFileSize = Span<UInt8>{len};
                uds38RequestingtoTransferFile.compressedFileSize = Span<UInt8>{len};

                Vector<UInt8> vPayload = uds38RequestingtoTransferFile.serialzeMsg();

                std::stringstream ss;
                for (auto& item : vPayload) {
                    ss << std::hex << std::setw(2) << std::setfill('0') << int(item) << " ";
                }
                ErrorL << ss.str();
                socket.sendBytes(vPayload.data(), vPayload.size());
            }

            else if (cmd_line == "2") {
                static UInt32 counter = 0;
                for (UInt32 i = 0; i < 1024; i++) {
                    bosch::bsw::otaclient::UDS_36_TransmittingData uds36TransmittingData{};
                    uds36TransmittingData.blockSequenceCounter = counter++;
                    uds36TransmittingData.data = data_36;
                    Vector<UInt8> vPayload = uds36TransmittingData.serialzeMsg();

                    //                    std::stringstream ss;
                    //                    for (auto& item : vPayload) {
                    //                        ss << std::hex << std::setw(2) << std::setfill('0') << int(item) << " ";
                    //                    }
                    //                    ErrorL << ss.str();
                    socket.sendBytes(vPayload.data(), vPayload.size());
                }
            }

            else if (cmd_line == "3") {
                bosch::bsw::otaclient::UDS_37_RequestingtoExitDownloadingMode uds37RequestingtoExitDownloadingMode{};

                Vector<UInt8> vPayload = uds37RequestingtoExitDownloadingMode.serialzeMsg();

                std::stringstream ss;
                for (auto& item : vPayload) {
                    ss << std::hex << std::setw(2) << std::setfill('0') << int(item) << " ";
                }
                ErrorL << ss.str();
                socket.sendBytes(vPayload.data(), vPayload.size());
            }

            else if (cmd_line == "4") {
                bosch::bsw::otaclient::RID_DD03_VersionInstallationStart ridDd03VersionInstallationStart{};

                Vector<UInt8> vPayload = ridDd03VersionInstallationStart.serialzeMsg();

                std::stringstream ss;
                for (auto& item : vPayload) {
                    ss << std::hex << std::setw(2) << std::setfill('0') << int(item) << " ";
                }
                ErrorL << ss.str();
                socket.sendBytes(vPayload.data(), vPayload.size());
            }

            else if (cmd_line == "5") {
                bosch::bsw::otaclient::DID_F0F2_InstallationProgressandResultObtainingRead didF0F2InstallationProgressandResultObtainingRead{};

                Vector<UInt8> vPayload = didF0F2InstallationProgressandResultObtainingRead.serialzeMsg();

                std::stringstream ss;
                for (auto& item : vPayload) {
                    ss << std::hex << std::setw(2) << std::setfill('0') << int(item) << " ";
                }
                ErrorL << ss.str();
                socket.sendBytes(vPayload.data(), vPayload.size());
            }

            else if (cmd_line == "6") {
                bosch::bsw::otaclient::RID_DD02_SecuritySignatureVerifyStart ridDd02SecuritySignatureVerifyStart{};

                UInt8 sig[] = {0x33, 0x34, 0x35};
                ridDd02SecuritySignatureVerifyStart.securitySignatureValue = Span<UInt8>{sig};
                Vector<UInt8> vPayload = ridDd02SecuritySignatureVerifyStart.serialzeMsg();

                std::stringstream ss;
                for (auto& item : vPayload) {
                    ss << std::hex << std::setw(2) << std::setfill('0') << int(item) << " ";
                }
                ErrorL << ss.str();
                socket.sendBytes(vPayload.data(), vPayload.size());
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
    return 0;
}
