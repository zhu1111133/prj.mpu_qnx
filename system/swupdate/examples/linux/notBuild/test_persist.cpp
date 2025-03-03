

/// ==============================================================================
/// C O P Y R I G H T
/// ------------------------------------------------------------------------------
/// Copyright (c) 2023 by Robert Bosch GmbH. All rights reserved.
///
/// The reproduction, distribution and utilization of this file as
/// well as the communication of its contents to others withcout express
/// authorization is prohibited. Offenders will be held liable for the
/// payment of damages. All rights reserved in the event of the grant
/// of a patent, utility model or design.
/// ==============================================================================

/// @file         examples/linux/test_persist.cpp
/// @brief
/// @copyright    Robert Bosch GmbH 2023
/// @author       XQU7SGH
/// @version
/// @remarks

#include <iostream>
#include "jsonpersistence.hpp"
#include "logcontextcapturer.hpp"
#include "consolechannel.hpp"
#include "sourcelocation.hpp"

using namespace std;
using namespace bosch::bsw::swupdate::log;
using namespace bosch::bsw::swupdate::utl;
using namespace bosch::bsw::swupdate::per;

int main()
{
    LogChannel::Ptr logChannel = make_shared<ConsoleChannel>("aaa", LogLevel::LError);
    Logger::get()->add(logChannel);

    Persistence::Ptr persistence = std::make_shared<JsonPersistence>(String("dbOTAClient"));
    String strIn{"StringIn"};
    String keyStr{"str"};
    cout << "StoreValue: string: " << strIn << endl;
    persistence->StoreValue(keyStr, strIn);
    String strOut{""};
    strOut = persistence->GetValue(keyStr, strOut);
    cout << "GetValue: string: " << strOut << endl;

    UInt8 uInt8{0x12};
    String keyUint8{"uInt8"};
    cout << "StoreValue: uInit8: " << int(uInt8) << endl;
    persistence->StoreValue(keyUint8, uInt8);
    UInt8 uInt8Out{0};
    uInt8Out = persistence->GetValue(keyUint8, uInt8Out);
    cout << "GetValue: uInit8: " << int(uInt8Out) << endl;

    UInt16 uInt16{0x1234};
    String keyUint16{"uInt16"};
    cout << "StoreValue: uInit16: " << int(uInt16) << endl;
    persistence->StoreValue(keyUint16, uInt16);
    UInt16 uInt16Out{0};
    uInt16Out = persistence->GetValue(keyUint16, uInt16Out);
    cout << "GetValue: uInit16: " << int(uInt16Out) << endl;

    UInt32 uInt32{0x12345678};
    String keyUint32{"uInt32"};
    cout << "StoreValue: uInt32: " << uInt32 << endl;
    persistence->StoreValue(keyUint32, uInt32);
    UInt32 uInt32Out{0};
    uInt32Out = persistence->GetValue(keyUint32, uInt32Out);
    cout << "GetValue: uInt32: " << uInt32Out << endl;

    UInt64 uInt64{0x1234567890123456};
    String keyUint64{"uInt64"};
    cout << "StoreValue: uInt64: " << uInt64 << endl;
    persistence->StoreValue(keyUint64, uInt64);
    UInt64 uInt64Out{0};
    uInt64Out = persistence->GetValue(keyUint64, uInt64Out);
    cout << "GetValue: uInt64: " << uInt64Out << endl;

    Bool bIn{true};
    String keyBool{"Bool"};
    cout << "StoreValue: Bool: " << bIn << endl;
    persistence->StoreValue(keyBool, bIn);
    Bool bOut{false};
    bOut = persistence->GetValue(keyBool, bOut);
    if(bOut)
        cout << "GetValue: Bool True" << endl;
    else
        cout << "GetValue: Bool False" << endl;

    return 0;
}
