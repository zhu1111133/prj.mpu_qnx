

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

/// @file         examples/adapter-autosar/test_Serialzers.cpp
/// @brief
/// @copyright    Robert Bosch GmbH 2023
/// @author       XQU7SGH
/// @version
/// @remarks

#include "serialzers.hpp"
#include <iostream>
#include <iomanip>

using namespace bosch::bsw::swupdate::utl;
using namespace std;

class TestDeserialzers : public Deserialzers
{
protected:
    bool parseMsg(const Span<UInt8>& buffer) override
    {
        bool bRet = Deserialzers::parseMsg(buffer);
        bRet &= getValue(m_16data);
        bRet &= getValue(m_8data);
        bRet &= getValue(m_len);
        bRet &= getValue(m_data, m_len);
        return bRet;
    }

public:
    UInt16 m_16data;
    UInt8 m_8data;
    UInt32 m_len;
    Span<UInt8> m_data;
};

class TestSerialzers : public Serialzers
{
public:
    Vector<UInt8> serialzeMsg() override
    {
        setValue(m_16data);
        setValue(m_8data);
        setValue(m_len);
        setValue(m_data);
        return Serialzers::serialzeMsg();
    }

public:
    UInt16 m_16data;
    UInt8 m_8data;
    UInt32 m_len;
    Span<UInt8> m_data;
};

int main()
{
    UInt8 a[] = {0x00, 0x01, 0x33, 0x00, 0x00, 0x00, 0x04, 0x01, 0x02, 0x03, 0x04};
    TestDeserialzers t;
    auto s = Span<UInt8>{a};
    bool bRet = t.deserialzeMsg(s);

    cout << bRet << endl;
    cout << "16:" << t.m_16data << endl;
    cout << "8:" << int(t.m_8data) << endl;
    cout << "len:" << t.m_len << endl;

    for (auto& i : t.m_data) {
        cout << int(i) << " ";
    }
    auto ss = TestSerialzers();

    ss.m_16data = t.m_16data;
    ss.m_8data = t.m_8data;
    ss.m_len = t.m_len;
    ss.m_data = t.m_data;

    cout << "--------------" << endl;
    for (auto& i : ss.serialzeMsg()) {
        cout << std::hex << std::setw(2) << int(i) << " ";
    }
    return 0;
}
