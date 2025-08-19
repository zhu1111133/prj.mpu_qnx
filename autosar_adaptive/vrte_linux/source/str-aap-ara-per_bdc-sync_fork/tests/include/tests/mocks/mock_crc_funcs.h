/// @copyright 2021 Robert Bosch GmbH. All rights reserved.

#ifndef MOCK_CRC_FUNCS_H
#define MOCK_CRC_FUNCS_H

#include "vrte_crc_lib/Crc.h"

#include <gmock/gmock.h>

class MockCrcFuncs
{
public:
    MOCK_METHOD(uint8, Crc_CalculateCRC8, (const uint8*, uint32, uint8, boolean));
    MOCK_METHOD(uint8, Crc_CalculateCRC8H2F, (const uint8*, uint32, uint8, boolean));
    MOCK_METHOD(uint16, Crc_CalculateCRC16, (const uint8*, uint32, uint16, boolean));
    MOCK_METHOD(uint32, Crc_CalculateCRC32, (const uint8*, uint32, uint32, boolean));
    MOCK_METHOD(uint32, Crc_CalculateCRC32P4, (const uint8*, uint32, uint32, boolean));
    MOCK_METHOD(uint64, Crc_CalculateCRC64, (const uint8*, uint32, uint64, boolean));
};

MockCrcFuncs* mockCrcFuncsPtr = nullptr;

uint8
Crc_CalculateCRC8(const uint8* Crc_DataPtr, uint32 Crc_Length, uint8 Crc_StartValue8, boolean Crc_IsFirstCall)
{
    return mockCrcFuncsPtr->Crc_CalculateCRC8(Crc_DataPtr, Crc_Length, Crc_StartValue8, Crc_IsFirstCall);
}

uint8
Crc_CalculateCRC8H2F(const uint8* Crc_DataPtr, uint32 Crc_Length, uint8 Crc_StartValue8, boolean Crc_IsFirstCall)
{
    return mockCrcFuncsPtr->Crc_CalculateCRC8H2F(Crc_DataPtr, Crc_Length, Crc_StartValue8, Crc_IsFirstCall);
}

uint16
Crc_CalculateCRC16(const uint8* Crc_DataPtr, uint32 Crc_Length, uint16 Crc_StartValue16, boolean Crc_IsFirstCall)
{
    return mockCrcFuncsPtr->Crc_CalculateCRC16(Crc_DataPtr, Crc_Length, Crc_StartValue16, Crc_IsFirstCall);
}

uint32
Crc_CalculateCRC32(const uint8* Crc_DataPtr, uint32 Crc_Length, uint32 Crc_StartValue32, boolean Crc_IsFirstCall)
{
    return mockCrcFuncsPtr->Crc_CalculateCRC32(Crc_DataPtr, Crc_Length, Crc_StartValue32, Crc_IsFirstCall);
}

uint32
Crc_CalculateCRC32P4(const uint8* Crc_DataPtr, uint32 Crc_Length, uint32 Crc_StartValue32, boolean Crc_IsFirstCall)
{
    return mockCrcFuncsPtr->Crc_CalculateCRC32P4(Crc_DataPtr, Crc_Length, Crc_StartValue32, Crc_IsFirstCall);
}

uint64
Crc_CalculateCRC64(const uint8* Crc_DataPtr, uint32 Crc_Length, uint64 Crc_StartValue64, boolean Crc_IsFirstCall)
{
    return mockCrcFuncsPtr->Crc_CalculateCRC64(Crc_DataPtr, Crc_Length, Crc_StartValue64, Crc_IsFirstCall);
}

#endif  // MOCK_CRC_FUNCS_H
