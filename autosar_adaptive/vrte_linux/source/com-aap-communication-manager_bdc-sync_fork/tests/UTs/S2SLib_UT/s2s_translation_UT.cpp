// Unit under Test
#include "s2s/s2s_type_convert.hpp"

// Other includes
#include "s2s_translation.cpp"

#include "gtest/gtest.h"
#include <bitset>

namespace com
{
namespace s2s
{
#ifdef ENDIAN_OVERRIDE
bool isBigEndian = false;

bool isBig()
{
    return isBigEndian;
}
#endif

namespace testing
{
uint32_t SignalToIntAscending(std::vector<uint8_t>& signalData)
{
    uint32_t signalValue = signalData[0];
    for (size_t i = 1; i < signalData.size(); i++)
    {
        signalValue = (signalValue << 8) + signalData[i];
    }
    return signalValue;
}

uint32_t SignalToIntReverse(std::vector<uint8_t>& signalData)
{
    uint32_t signalSize  = static_cast<uint32_t>(signalData.size());
    uint32_t signalValue = signalData[signalSize - 1];
    for (int i = signalSize - 2; i >= 0; i--)
    {
        signalValue = (signalValue << 8) + signalData[i];
    }
    return signalValue;
}

// In getISignalDataFromPdu function, signal data obtained is written
// in buffer according to the local memory byte order
// If signal byte order differs from local memory byte order , conversion is needed
uint32_t SignalToInt(std::vector<uint8_t>& signalData, ByteOrderEnum byteOrder = mostSignificantByteLast)
{
    int signalValue;

    if (isBig())
    {
        // local memory and signal data byte order are both big endian
        if (byteOrder == mostSignificantByteFirst)
        {
            signalValue = SignalToIntAscending(signalData);
        }
        // local memory byte order is big endian, signal data byte order is little endian (signal byte order is LSB or opaque)
        else
        {
            signalValue = SignalToIntReverse(signalData);
        }
    }
    else
    {
        // local memory byte order is little endian , signal data byte order is big endian
        if (byteOrder == mostSignificantByteFirst)
        {
            signalValue = SignalToIntReverse(signalData);
        }
        // local memory byte order is little endian, signal data byte order is little endian (signal byte order is LSB or opaque)
        else
        {
            signalValue = SignalToIntAscending(signalData);
        }
    }

    return signalValue;
}

void printDataToBinaryFormat(std::vector<uint8_t>& pduData, std::string dataName = "Data")
{
    std::cout << dataName << " = ";
    for (size_t i = 0; i < pduData.size(); i++)
    {
        std::bitset<8> x(pduData[i]);
        std::cout << x << " ";
    }
    std::cout << std::endl;
}

void checkPDU(std::vector<uint8_t>& pduData1, std::vector<uint8_t>& pduData2)
{
    for (size_t i = 0; i < pduData1.size(); ++i)
    {
        EXPECT_EQ(pduData1[i], pduData2[i]) << "PDUs differ at index " << i;
    }
}

TEST(S2S_Translation, getISignalDataFromPdu_LittleEndian)
{
    EXPECT_FALSE(isBig());
    ISignalConfig config;
    config.startPosition    = 8;
    config.length           = 6;
    config.packingByteOrder = mostSignificantByteLast;
    config.iSignalType      = primitive;

    std::vector<uint8_t> iSignalInBuffer;
    std::vector<uint8_t> PduData = {0x1A, 0x6F, 0x9B, 0x75, 0x6F};

    /// PDU = 00011010 01101111 10011011 01110101 01101111

    printDataToBinaryFormat(PduData, "PDU");

    bool correct = getISignalDataFromPdu(PduData.data(), iSignalInBuffer, config);
    EXPECT_EQ(correct, true);

    printDataToBinaryFormat(iSignalInBuffer, "Signal1");

    // Expected = 0010 1111 (2) = 0x2F (16)
    EXPECT_EQ(SignalToInt(iSignalInBuffer), 0x2F);

    // 2 bytes signal
    config.length = 12;
    correct       = getISignalDataFromPdu(PduData.data(), iSignalInBuffer, config);
    EXPECT_EQ(correct, true);

    printDataToBinaryFormat(iSignalInBuffer, "Signal2");

    // Expected = 01101111 00001011 (2) = 0x6F0B (16)
    EXPECT_EQ(SignalToInt(iSignalInBuffer), 0x6F0B);

    // 3 bytes signal
    config.length = 19;
    correct       = getISignalDataFromPdu(PduData.data(), iSignalInBuffer, config);
    EXPECT_EQ(correct, true);

    printDataToBinaryFormat(iSignalInBuffer, "Signal3");

    // Expected = 01101111 10011011 00000101 (2) = 0x6F9B05 (16)
    EXPECT_EQ(SignalToInt(iSignalInBuffer), 0x6F9B05);

    // 4 bytes signal
    config.length = 26;
    correct       = getISignalDataFromPdu(PduData.data(), iSignalInBuffer, config);
    EXPECT_EQ(correct, true);

    printDataToBinaryFormat(iSignalInBuffer, "Signal4");

    // Expected = 11110110 10011011 0111 0101 00000011  (2) = 0x6F9B7503 (16)
    EXPECT_EQ(SignalToInt(iSignalInBuffer), 0x6F9B7503);
}

TEST(S2S_Translation, getISignalDataFromPdu_BigEndian1byte)
{
    EXPECT_FALSE(isBig());
    ISignalConfig config;
    config.startPosition    = 4;
    config.length           = 8;
    config.packingByteOrder = mostSignificantByteFirst;
    config.iSignalType      = primitive;

    std::vector<uint8_t> iSignalInBuffer;
    std::vector<uint8_t> PduData = {0x1A, 0x6F, 0x6B};

    /// PDU = 00011010 01101111 01101011

    printDataToBinaryFormat(PduData, "PDU");

    bool correct = getISignalDataFromPdu(PduData.data(), iSignalInBuffer, config);
    EXPECT_EQ(correct, true);

    printDataToBinaryFormat(iSignalInBuffer, "Signal1");

    // Expected = 11010011 (2) = 0xD3 (16)
    EXPECT_EQ(SignalToInt(iSignalInBuffer, mostSignificantByteFirst), 0xD3);

    config.length = 6;

    correct = getISignalDataFromPdu(PduData.data(), iSignalInBuffer, config);
    EXPECT_EQ(correct, true);

    printDataToBinaryFormat(iSignalInBuffer, "Signal2");

    // Expected = 00110100 (2) = 0x34 (16)
    EXPECT_EQ(SignalToInt(iSignalInBuffer, mostSignificantByteFirst), 0x34);
}

TEST(S2S_Translation, getISignalDataFromPdu_BigEndian2byte)
{
    EXPECT_FALSE(isBig());
    ISignalConfig config;
    config.startPosition    = 7;
    config.length           = 16;
    config.packingByteOrder = mostSignificantByteFirst;
    config.iSignalType      = primitive;

    std::vector<uint8_t> iSignalInBuffer;
    std::vector<uint8_t> PduData = {0x1A, 0x6F, 0x6B};

    /// PDU = 00011010 01101111 01101011

    printDataToBinaryFormat(PduData, "PDU");

    bool correct = getISignalDataFromPdu(PduData.data(), iSignalInBuffer, config);
    EXPECT_EQ(correct, true);

    printDataToBinaryFormat(iSignalInBuffer, "Signal1");

    // Expected = 00011010 01101111 (2) = 0x1A6F (16)
    EXPECT_EQ(SignalToInt(iSignalInBuffer, mostSignificantByteFirst), 0x1A6F);

    config.startPosition = 5;

    correct = getISignalDataFromPdu(PduData.data(), iSignalInBuffer, config);
    EXPECT_EQ(correct, true);

    printDataToBinaryFormat(iSignalInBuffer, "Signal2");

    // Expected = 01101001 10111101 (2) = 0x69BD (16)
    EXPECT_EQ(SignalToInt(iSignalInBuffer, mostSignificantByteFirst), 0x69BD);
}

TEST(S2S_Translation, getISignalDataFromPdu_BigEndian3byte)
{
    EXPECT_FALSE(isBig());
    ISignalConfig config;
    config.startPosition    = 4;
    config.length           = 20;
    config.packingByteOrder = mostSignificantByteFirst;
    config.iSignalType      = primitive;

    std::vector<uint8_t> iSignalInBuffer;
    std::vector<uint8_t> PduData = {0x1A, 0x6F, 0x9B, 0x75};

    /// PDU = 00011010 01101111 10011011 01110101

    printDataToBinaryFormat(PduData, "PDU");

    bool correct = getISignalDataFromPdu(PduData.data(), iSignalInBuffer, config);
    EXPECT_EQ(correct, true);

    printDataToBinaryFormat(iSignalInBuffer, "Signal1");

    // Expected = 00001101 00110111 11001101 (2) = 0x0D35CD (16)
    EXPECT_EQ(SignalToInt(iSignalInBuffer, mostSignificantByteFirst), 0x0D37CD);

    config.startPosition = 15;
    config.length        = 20;

    correct = getISignalDataFromPdu(PduData.data(), iSignalInBuffer, config);
    EXPECT_EQ(correct, true);

    printDataToBinaryFormat(iSignalInBuffer, "Signal2");

    // Expected = 00000110 11111001 10110111 = 0x06F9B7 (16)
    EXPECT_EQ(SignalToInt(iSignalInBuffer, mostSignificantByteFirst), 0x06F9B7);
}

TEST(S2S_Translation, getISignalDataFromPdu_Opaque)
{
    EXPECT_FALSE(isBig());
    ISignalConfig config;
    config.startPosition    = 8;
    config.length           = 8;
    config.packingByteOrder = opaque;
    config.iSignalType      = primitive;

    std::vector<uint8_t> iSignalInBuffer;
    std::vector<uint8_t> PduData = {0x1A, 0x6F, 0x9B, 0x75, 0x6F};

    /// PDU = 00011010 01101111 10011011 01110101 01101111

    printDataToBinaryFormat(PduData, "PDU");

    bool correct = getISignalDataFromPdu(PduData.data(), iSignalInBuffer, config);
    EXPECT_EQ(correct, true);

    printDataToBinaryFormat(iSignalInBuffer, "Signal1");

    // Expected = 0110 1111 (2) = 0x2F (16)
    EXPECT_EQ(SignalToInt(iSignalInBuffer), 0x6F);

    // 2 bytes signal
    config.length = 16;
    correct       = getISignalDataFromPdu(PduData.data(), iSignalInBuffer, config);
    EXPECT_EQ(correct, true);

    printDataToBinaryFormat(iSignalInBuffer, "Signal2");

    // Expected = 01101111 10011011 (2) = 0x6F0B (16)
    EXPECT_EQ(SignalToInt(iSignalInBuffer, opaque), 0x6F9B);

    // 3 bytes signal
    config.length = 24;
    correct       = getISignalDataFromPdu(PduData.data(), iSignalInBuffer, config);
    EXPECT_EQ(correct, true);

    printDataToBinaryFormat(iSignalInBuffer, "Signal3");

    // Expected = 01101111 10011011 01110101 (2) = 0x6F9B75 (16)
    EXPECT_EQ(SignalToInt(iSignalInBuffer, opaque), 0x6F9B75);

    // 4 bytes signal
    config.length = 32;
    correct       = getISignalDataFromPdu(PduData.data(), iSignalInBuffer, config);
    EXPECT_EQ(correct, true);

    printDataToBinaryFormat(iSignalInBuffer, "Signal4");

    // Expected = 11110110 10011011 01110101 01101111  (2) = 0x6F9B756F (16)
    EXPECT_EQ(SignalToInt(iSignalInBuffer, opaque), 0x6F9B756F);
}

TEST(S2S_Translation, getISignalDataFromPdu_BigEndian4byte)
{
    EXPECT_FALSE(isBig());
    ISignalConfig config;
    config.startPosition    = 4;
    config.length           = 28;
    config.packingByteOrder = mostSignificantByteFirst;
    config.iSignalType      = primitive;

    std::vector<uint8_t> iSignalInBuffer;
    std::vector<uint8_t> PduData = {0x1A, 0x6F, 0x9B, 0x75, 0x6F};

    /// PDU = 00011010 01101111 10011011 01110101 01101111

    printDataToBinaryFormat(PduData, "PDU");

    bool correct = getISignalDataFromPdu(PduData.data(), iSignalInBuffer, config);
    EXPECT_EQ(correct, true);

    printDataToBinaryFormat(iSignalInBuffer, "Signal1");

    // Expected = 00001101 00110111 11001101 10111010 (2) = 0x0D37CDBA (16)
    EXPECT_EQ(SignalToInt(iSignalInBuffer, mostSignificantByteFirst), 0x0D37CDBA);
}

TEST(S2S_Translation, setgetISignalDataFromPdu_BigEndianExample)
{
    EXPECT_FALSE(isBig());
    ISignalConfig signal1 = {"Sig1", 7, 1, ByteOrderEnum::mostSignificantByteFirst, ISignalTypeEnum::primitive};
    ISignalConfig signal2 = {"Sig2", 6, 15, ByteOrderEnum::mostSignificantByteFirst, ISignalTypeEnum::primitive};
    ISignalConfig signal3 = {"Sig3", 23, 1, ByteOrderEnum::mostSignificantByteFirst, ISignalTypeEnum::primitive};
    ISignalConfig signal4 = {"Sig2", 22, 15, ByteOrderEnum::mostSignificantByteFirst, ISignalTypeEnum::primitive};

    // PDU payload
    std::vector<uint8_t> payload;
    payload.resize(4);

    std::vector<uint8_t> iSignalData1;
    iSignalData1.push_back(0x00);

    bool correct = putISignalDataToPdu(payload.data(), iSignalData1, signal1);
    EXPECT_TRUE(correct);

    std::vector<uint8_t> iSignalData2;
    iSignalData2.push_back(0x6F);
    iSignalData2.push_back(0x1A);

    correct = putISignalDataToPdu(payload.data(), iSignalData2, signal2);
    EXPECT_TRUE(correct);

    std::vector<uint8_t> iSignalData3;
    iSignalData3.push_back(0x01);

    correct = putISignalDataToPdu(payload.data(), iSignalData3, signal3);
    EXPECT_TRUE(correct);

    std::vector<uint8_t> iSignalData4;
    iSignalData4.push_back(0x70);
    iSignalData4.push_back(0x1A);

    correct = putISignalDataToPdu(payload.data(), iSignalData4, signal4);
    EXPECT_TRUE(correct);

    printDataToBinaryFormat(payload, "PDU");

    std::vector<uint8_t> iSignalInBuffer;
    correct = getISignalDataFromPdu(payload.data(), iSignalInBuffer, signal1);
    EXPECT_EQ(correct, true);

    EXPECT_EQ(SignalToInt(iSignalInBuffer, mostSignificantByteFirst), 0);

    correct = getISignalDataFromPdu(payload.data(), iSignalInBuffer, signal2);
    EXPECT_EQ(correct, true);

    EXPECT_EQ(SignalToInt(iSignalInBuffer, mostSignificantByteFirst), 0x1A6F);

    correct = getISignalDataFromPdu(payload.data(), iSignalInBuffer, signal3);
    EXPECT_EQ(correct, true);

    EXPECT_EQ(SignalToInt(iSignalInBuffer, mostSignificantByteFirst), 0x01);

    correct = getISignalDataFromPdu(payload.data(), iSignalInBuffer, signal4);
    EXPECT_EQ(correct, true);

    EXPECT_EQ(SignalToInt(iSignalInBuffer, mostSignificantByteFirst), 0x1A70);
}

TEST(S2S_Translation, getISignalDataFromPdu_Mixed)
{
    EXPECT_FALSE(isBig());
    ISignalConfig signal1 = {"Sig1", 2, 8, ByteOrderEnum::mostSignificantByteFirst, ISignalTypeEnum::primitive}; // MSB
    ISignalConfig signal2 = {"Sig2", 3, 8, ByteOrderEnum::mostSignificantByteLast, ISignalTypeEnum::primitive};  // LSB
    ISignalConfig signal3 = {"Sig3", 16, 8, ByteOrderEnum::opaque, ISignalTypeEnum::primitive}; // opqaue

    std::vector<uint8_t> iSignalInBuffer;
    std::vector<uint8_t> PduData = {0xFA, 0xD7, 0xD7};

    /// PDU = 11111010 11010111 11010111

    printDataToBinaryFormat(PduData, "PDU");

    // expected = 0101 1010 (2) = 0x5A (16)
    getISignalDataFromPdu(PduData.data(), iSignalInBuffer, signal1);
    EXPECT_EQ(SignalToInt(iSignalInBuffer), 0x5A);

    // expected = 1111 1111 (2) = 0xFF (16)
    getISignalDataFromPdu(PduData.data(), iSignalInBuffer, signal2);
    EXPECT_EQ(SignalToInt(iSignalInBuffer), 0xFF);

    // expected = 0xD7
    getISignalDataFromPdu(PduData.data(), iSignalInBuffer, signal3);
    EXPECT_EQ(SignalToInt(iSignalInBuffer), 0xD7);
}

TEST(S2S_Translation, getISignalDataFromPdu_Mixed2Bytes)
{
    EXPECT_FALSE(isBig());
    ISignalConfig signal1 = {"Sig1", 4, 13, ByteOrderEnum::mostSignificantByteFirst, ISignalTypeEnum::primitive}; // MSB
    ISignalConfig signal2 = {"Sig2", 18, 12, ByteOrderEnum::mostSignificantByteLast, ISignalTypeEnum::primitive}; // LSB
    ISignalConfig signal3 = {"Sig3", 32, 16, ByteOrderEnum::opaque, ISignalTypeEnum::primitive}; // opaque

    std::vector<uint8_t> iSignalInBuffer;
    std::vector<uint8_t> PduData = {0x9A, 0x6F, 0x9B, 0x75, 0x6F, 0xFA};

    /// PDU = 10011010 01101111 10011011 01110101 01101111 11111010

    printDataToBinaryFormat(PduData, "PDU");

    // expected = 00011010 01101111 (2) = 0x1A6F (16)
    getISignalDataFromPdu(PduData.data(), iSignalInBuffer, signal1);
    EXPECT_EQ(convert<uint16_t>(iSignalInBuffer, 13), 0x1A6F);

    // expected = 01100110 00001101 (2) = 0x660D (16)
    getISignalDataFromPdu(PduData.data(), iSignalInBuffer, signal2);
    EXPECT_EQ(convert<uint16_t>(iSignalInBuffer, 12), 0x0D66);

    // expected = 01101111 11111010 (2) = 0x6FFA (16)
    getISignalDataFromPdu(PduData.data(), iSignalInBuffer, signal3);
    EXPECT_EQ(convert<uint16_t>(iSignalInBuffer, 16), 0xFA6F);
}

TEST(S2S_Translation, getISignalDataFromPdu_putMixed)
{
    EXPECT_FALSE(isBig());
    ISignalConfig signal1 = {"Sig1", 2, 8, ByteOrderEnum::mostSignificantByteFirst, ISignalTypeEnum::primitive}; // MSB
    ISignalConfig signal2 = {"Sig2", 3, 8, ByteOrderEnum::mostSignificantByteLast, ISignalTypeEnum::primitive};  // LSB

    std::vector<uint8_t> iSignalData1 = {0x5A}; // 0101 1010
    std::vector<uint8_t> iSignalData2 = {0xFF}; // 0000 1111

    // PDU payload
    std::vector<uint8_t> payload;
    payload.resize(2);

    bool correct = putISignalDataToPdu(payload.data(), iSignalData1, signal1);
    EXPECT_TRUE(correct);
    correct = putISignalDataToPdu(payload.data(), iSignalData2, signal2);
    EXPECT_TRUE(correct);

    std::vector<uint8_t> iSignalInBuffer;
    correct = getISignalDataFromPdu(payload.data(), iSignalInBuffer, signal1);
    EXPECT_EQ(correct, true);
    EXPECT_EQ(SignalToInt(iSignalInBuffer), 0x5A);

    correct = getISignalDataFromPdu(payload.data(), iSignalInBuffer, signal2);
    EXPECT_EQ(correct, true);
    EXPECT_EQ(SignalToInt(iSignalInBuffer), 0xFF);
}

TEST(S2S_Translation, getISignalDataFromPdu_putMixedMultipleBytes)
{
    EXPECT_FALSE(isBig());
    ISignalConfig signal1 = {"Sig1", 2, 16, ByteOrderEnum::mostSignificantByteFirst, ISignalTypeEnum::primitive};
    ISignalConfig signal2 = {"Sig2", 26, 16, ByteOrderEnum::mostSignificantByteLast, ISignalTypeEnum::primitive};
    ISignalConfig signal3 = {"Sig2", 43, 24, ByteOrderEnum::mostSignificantByteLast, ISignalTypeEnum::primitive};
    ISignalConfig signal4 = {"Sig2", 71, 4, ByteOrderEnum::mostSignificantByteFirst, ISignalTypeEnum::primitive};
    ISignalConfig signal5 = {"Sig2", 77, 32, ByteOrderEnum::mostSignificantByteFirst, ISignalTypeEnum::primitive};
    ISignalConfig signal6 = {"Sig2", 114, 32, ByteOrderEnum::mostSignificantByteLast, ISignalTypeEnum::primitive};
    ISignalConfig signal7 = {"Sig2", 152, 32, ByteOrderEnum::opaque, ISignalTypeEnum::primitive};

    std::vector<uint8_t> iSignalData1 = {0x7D, 0x5A};
    std::vector<uint8_t> iSignalData2 = {0xDE, 0xF9};
    std::vector<uint8_t> iSignalData3 = {0xBE, 0xD3, 0xAA};
    std::vector<uint8_t> iSignalData4 = {0x0F};
    std::vector<uint8_t> iSignalData5 = {0xBE, 0xD3, 0xAA, 0x7D};
    std::vector<uint8_t> iSignalData6 = {0xD3, 0xBF, 0x7A, 0x5E};
    std::vector<uint8_t> iSignalData7 = {0xBE, 0xD3, 0xAA, 0x7D};

    // PDU payload
    std::vector<uint8_t> payload;
    payload.resize(23);

    bool correct = putISignalDataToPdu(payload.data(), iSignalData1, signal1);
    EXPECT_TRUE(correct);
    correct = putISignalDataToPdu(payload.data(), iSignalData2, signal2);
    EXPECT_TRUE(correct);
    correct = putISignalDataToPdu(payload.data(), iSignalData3, signal3);
    EXPECT_TRUE(correct);
    correct = putISignalDataToPdu(payload.data(), iSignalData4, signal4);
    EXPECT_TRUE(correct);
    correct = putISignalDataToPdu(payload.data(), iSignalData5, signal5);
    EXPECT_TRUE(correct);
    correct = putISignalDataToPdu(payload.data(), iSignalData6, signal6);
    EXPECT_TRUE(correct);
    correct = putISignalDataToPdu(payload.data(), iSignalData7, signal7);
    EXPECT_TRUE(correct);

    std::vector<uint8_t> iSignalInBuffer;
    correct = getISignalDataFromPdu(payload.data(), iSignalInBuffer, signal1);
    EXPECT_EQ(correct, true);
    EXPECT_EQ(convert<uint16_t>(iSignalInBuffer, 16), 0x5A7D);

    correct = getISignalDataFromPdu(payload.data(), iSignalInBuffer, signal2);
    EXPECT_EQ(correct, true);
    EXPECT_EQ(convert<uint16_t>(iSignalInBuffer, 16), 0xF9DE);

    correct = getISignalDataFromPdu(payload.data(), iSignalInBuffer, signal3);
    EXPECT_EQ(correct, true);
    EXPECT_EQ(convert<uint32_t>(iSignalInBuffer, 24), 0xAAD3BE);

    correct = getISignalDataFromPdu(payload.data(), iSignalInBuffer, signal4);
    EXPECT_EQ(correct, true);
    EXPECT_EQ(convert<uint8_t>(iSignalInBuffer, 4), 0x0F);

    correct = getISignalDataFromPdu(payload.data(), iSignalInBuffer, signal5);
    EXPECT_EQ(correct, true);
    EXPECT_EQ(convert<uint32_t>(iSignalInBuffer, 32), 0x7DAAD3BE);

    correct = getISignalDataFromPdu(payload.data(), iSignalInBuffer, signal6);
    EXPECT_EQ(correct, true);
    EXPECT_EQ(convert<uint32_t>(iSignalInBuffer, 32), 0x5E7ABFD3);

    correct = getISignalDataFromPdu(payload.data(), iSignalInBuffer, signal7);
    EXPECT_EQ(correct, true);
    EXPECT_EQ(convert<uint32_t>(iSignalInBuffer, 32), 0x7DAAD3BE);
}

TEST(S2S_Translation, getISignalDataFromPdu_putMixedMultipleBytes_bitPattern)
{
    EXPECT_FALSE(isBig());
    ISignalConfig signal1 = {"Sig1", 2, 16, ByteOrderEnum::mostSignificantByteFirst, ISignalTypeEnum::primitive};
    ISignalConfig signal2 = {"Sig2", 26, 16, ByteOrderEnum::mostSignificantByteLast, ISignalTypeEnum::primitive};
    ISignalConfig signal3 = {"Sig2", 43, 24, ByteOrderEnum::mostSignificantByteLast, ISignalTypeEnum::primitive};
    ISignalConfig signal4 = {"Sig2", 71, 4, ByteOrderEnum::mostSignificantByteFirst, ISignalTypeEnum::primitive};
    ISignalConfig signal5 = {"Sig2", 77, 32, ByteOrderEnum::mostSignificantByteFirst, ISignalTypeEnum::primitive};
    ISignalConfig signal6 = {"Sig2", 114, 32, ByteOrderEnum::mostSignificantByteLast, ISignalTypeEnum::primitive};
    ISignalConfig signal7 = {"Sig2", 152, 32, ByteOrderEnum::opaque, ISignalTypeEnum::primitive};

    std::vector<uint8_t> iSignalData1 = {0x7D, 0x5A};
    std::vector<uint8_t> iSignalData2 = {0xDE, 0xF9};
    std::vector<uint8_t> iSignalData3 = {0xBE, 0xD3, 0xAA};
    std::vector<uint8_t> iSignalData4 = {0x0F};
    std::vector<uint8_t> iSignalData5 = {0xBE, 0xD3, 0xAA, 0x7D};
    std::vector<uint8_t> iSignalData6 = {0xD3, 0xBF, 0x7A, 0x5E};
    std::vector<uint8_t> iSignalData7 = {0xBE, 0xD3, 0xAA, 0x7D};

    // PDU payload
    std::vector<uint8_t> payload;
    payload.resize(23);
    // set PDU bit pattern to 0xAA
    memset(payload.data(), 0xAA, payload.size());

    bool correct = putISignalDataToPdu(payload.data(), iSignalData1, signal1);
    EXPECT_TRUE(correct);
    correct = putISignalDataToPdu(payload.data(), iSignalData2, signal2);
    EXPECT_TRUE(correct);
    correct = putISignalDataToPdu(payload.data(), iSignalData3, signal3);
    EXPECT_TRUE(correct);
    correct = putISignalDataToPdu(payload.data(), iSignalData4, signal4);
    EXPECT_TRUE(correct);
    correct = putISignalDataToPdu(payload.data(), iSignalData5, signal5);
    EXPECT_TRUE(correct);
    correct = putISignalDataToPdu(payload.data(), iSignalData6, signal6);
    EXPECT_TRUE(correct);
    correct = putISignalDataToPdu(payload.data(), iSignalData7, signal7);
    EXPECT_TRUE(correct);

    std::vector<uint8_t> iSignalInBuffer;
    correct = getISignalDataFromPdu(payload.data(), iSignalInBuffer, signal1);
    EXPECT_EQ(correct, true);
    EXPECT_EQ(convert<uint16_t>(iSignalInBuffer, 16), 0x5A7D);

    correct = getISignalDataFromPdu(payload.data(), iSignalInBuffer, signal2);
    EXPECT_EQ(correct, true);
    EXPECT_EQ(convert<uint16_t>(iSignalInBuffer, 16), 0xF9DE);

    correct = getISignalDataFromPdu(payload.data(), iSignalInBuffer, signal3);
    EXPECT_EQ(correct, true);
    EXPECT_EQ(convert<uint32_t>(iSignalInBuffer, 24), 0xAAD3BE);

    correct = getISignalDataFromPdu(payload.data(), iSignalInBuffer, signal4);
    EXPECT_EQ(correct, true);
    EXPECT_EQ(convert<uint8_t>(iSignalInBuffer, 4), 0x0F);

    correct = getISignalDataFromPdu(payload.data(), iSignalInBuffer, signal5);
    EXPECT_EQ(correct, true);
    EXPECT_EQ(convert<uint32_t>(iSignalInBuffer, 32), 0x7DAAD3BE);

    correct = getISignalDataFromPdu(payload.data(), iSignalInBuffer, signal6);
    EXPECT_EQ(correct, true);
    EXPECT_EQ(convert<uint32_t>(iSignalInBuffer, 32), 0x5E7ABFD3);

    correct = getISignalDataFromPdu(payload.data(), iSignalInBuffer, signal7);
    EXPECT_EQ(correct, true);
    EXPECT_EQ(convert<uint32_t>(iSignalInBuffer, 32), 0x7DAAD3BE);
}

TEST(S2S_Translation, Pack_MixedEndian)
{
    EXPECT_FALSE(isBig());
    std::vector<uint8_t> payload = {0, 0}; // PDU payload

    ISignalConfig signal1 = {"Sig1", 2, 8, ByteOrderEnum::mostSignificantByteFirst, ISignalTypeEnum::primitive}; // MSB
    std::vector<uint8_t> iSignalData1 = {0x5A}; // 0101 1010

    ISignalConfig signal2 = {"Sig2", 3, 8, ByteOrderEnum::mostSignificantByteLast, ISignalTypeEnum::primitive}; // LSB
    std::vector<uint8_t> iSignalData2 = {0xFF}; // 0000 1111

    EXPECT_TRUE(putISignalDataToPdu(payload.data(), iSignalData1, signal1));
    printDataToBinaryFormat(payload, "PDU after " + signal1.iSignalName);
    std::vector<uint8_t> expectedPdu{0x02, 0xD0}; // 0000 0010 | 1101 0000
    checkPDU(payload, expectedPdu);

    EXPECT_TRUE(putISignalDataToPdu(payload.data(), iSignalData2, signal2));
    printDataToBinaryFormat(payload, "PDU after " + signal2.iSignalName);
    expectedPdu = {0xFA, 0xD7}; // 1111 1010 | 1101 0111
    checkPDU(payload, expectedPdu);

    iSignalData1[0] = 0x5A; // 0101 1010
    EXPECT_TRUE(putISignalDataToPdu(payload.data(), iSignalData1, signal1));
    printDataToBinaryFormat(payload, "PDU after " + signal1.iSignalName);

    expectedPdu = {0xFA, 0xD7}; // 1111 1010 | 1101 0111
    checkPDU(payload, expectedPdu);
}

TEST(S2S_Translation, Pack_PackUnpack_MSB)
{
    EXPECT_FALSE(isBig());
    std::vector<uint8_t> payload = {0x00, 0x0F}; // PDU payload

    ISignalConfig signalConfig               = {"Signal",
                                  4,
                                  8,
                                  ByteOrderEnum::mostSignificantByteFirst,
                                  ISignalTypeEnum::primitive}; // MSB
    std::vector<uint8_t> iSignalDataSend     = {0xD3};                       // 1101 0011
    std::vector<uint8_t> iSignalDataExpected = iSignalDataSend;
    std::vector<uint8_t> iSignalDataRecv     = {0};
    printDataToBinaryFormat(iSignalDataSend, "Signal sent");

    EXPECT_TRUE(putISignalDataToPdu(payload.data(), iSignalDataSend, signalConfig));
    printDataToBinaryFormat(payload, "PDU after " + signalConfig.iSignalName);
    std::vector<uint8_t> expectedPdu{0x1A, 0x6F}; // 0001 1010 | 0110 1111
    checkPDU(payload, expectedPdu);

    EXPECT_TRUE(getISignalDataFromPdu(payload.data(), iSignalDataRecv, signalConfig));
    printDataToBinaryFormat(iSignalDataRecv, "Signal recv");
    EXPECT_EQ(iSignalDataExpected, iSignalDataRecv);
}

TEST(S2S_Translation, Pack_PackUnpack_LSB)
{
    EXPECT_FALSE(isBig());
    std::vector<uint8_t> payload = {0x0F, 0x00}; // PDU payload

    ISignalConfig signalConfig               = {"Signal",
                                  5,
                                  8,
                                  ByteOrderEnum::mostSignificantByteLast,
                                  ISignalTypeEnum::primitive}; // LSB
    std::vector<uint8_t> iSignalDataSend     = {0xD3};                       // 1101 0011
    std::vector<uint8_t> iSignalDataExpected = iSignalDataSend;
    std::vector<uint8_t> iSignalDataRecv     = {0};
    printDataToBinaryFormat(iSignalDataSend, "Signal sent");

    EXPECT_TRUE(putISignalDataToPdu(payload.data(), iSignalDataSend, signalConfig));
    printDataToBinaryFormat(payload, "PDU after " + signalConfig.iSignalName);
    std::vector<uint8_t> expectedPdu{0x6F, 0x1A}; // 0110 1111 | 0001 1010
    checkPDU(payload, expectedPdu);

    EXPECT_TRUE(getISignalDataFromPdu(payload.data(), iSignalDataRecv, signalConfig));
    printDataToBinaryFormat(iSignalDataRecv, "Signal recv");
    EXPECT_EQ(iSignalDataExpected, iSignalDataRecv);
}

TEST(S2S_Translation, Pack_MixedEndian2)
{
    EXPECT_FALSE(isBig());
    std::vector<uint8_t> payload = {0}; // PDU payload

    ISignalConfig signal1 = {"Sig1", 7, 3, ByteOrderEnum::mostSignificantByteFirst, ISignalTypeEnum::primitive}; // MSB
    std::vector<uint8_t> iSignalData1 = {0x05}; // 0000 0101

    ISignalConfig signal2 = {"Sig2", 2, 1, ByteOrderEnum::mostSignificantByteLast, ISignalTypeEnum::primitive}; // LSB
    std::vector<uint8_t> iSignalData2 = {0x01}; // 0000 0001

    printDataToBinaryFormat(payload, "PDU after init");

    EXPECT_TRUE(putISignalDataToPdu(payload.data(), iSignalData2, signal2));
    printDataToBinaryFormat(payload, "PDU after " + signal2.iSignalName);
    std::vector<uint8_t> expectedPdu{0x04}; // 0000 0100
    checkPDU(payload, expectedPdu);

    EXPECT_TRUE(putISignalDataToPdu(payload.data(), iSignalData1, signal1));
    printDataToBinaryFormat(payload, "PDU after " + signal1.iSignalName);
    expectedPdu = {0xA4}; // 1010 0100
    checkPDU(payload, expectedPdu);
}

TEST(S2S_Translation, Pack_mostSignificantByteFirst_2bits)
{
    EXPECT_FALSE(isBig());
    std::vector<uint8_t> payload = {0, 0}; // PDU payload

    ISignalConfig signal1 = {"Sig1", 7, 2, ByteOrderEnum::mostSignificantByteFirst, ISignalTypeEnum::primitive}; // MSB
    std::vector<uint8_t> iSignalData1 = {0x01}; // 0000 0001

    ISignalConfig signal2 = {"Sig2", 1, 2, ByteOrderEnum::mostSignificantByteFirst, ISignalTypeEnum::primitive}; // MSB
    std::vector<uint8_t> iSignalData2 = {0x02}; // 0000 0010

    ISignalConfig signal3 = {"Sig3", 15, 2, ByteOrderEnum::mostSignificantByteFirst, ISignalTypeEnum::primitive}; // MSB
    std::vector<uint8_t> iSignalData3 = {0x02}; // 0000 0010

    ISignalConfig signal4 = {"Sig4", 9, 2, ByteOrderEnum::mostSignificantByteFirst, ISignalTypeEnum::primitive}; // MSB
    std::vector<uint8_t> iSignalData4 = {0x01}; // 0000 0001

    EXPECT_TRUE(putISignalDataToPdu(payload.data(), iSignalData1, signal1));
    printDataToBinaryFormat(payload, "PDU after " + signal1.iSignalName);
    std::vector<uint8_t> expectedPdu{0x40, 0x00};
    checkPDU(payload, expectedPdu);

    EXPECT_TRUE(putISignalDataToPdu(payload.data(), iSignalData2, signal2));
    printDataToBinaryFormat(payload, "PDU after " + signal2.iSignalName);
    expectedPdu = {0x42, 0x00};
    checkPDU(payload, expectedPdu);

    EXPECT_TRUE(putISignalDataToPdu(payload.data(), iSignalData3, signal3));
    printDataToBinaryFormat(payload, "PDU after " + signal3.iSignalName);
    expectedPdu = {0x42, 0x80};
    checkPDU(payload, expectedPdu);

    EXPECT_TRUE(putISignalDataToPdu(payload.data(), iSignalData4, signal4));
    printDataToBinaryFormat(payload, "PDU after " + signal4.iSignalName);
    expectedPdu = {0x42, 0x81};
    checkPDU(payload, expectedPdu);
}

TEST(S2S_Translation, Pack_mostSignificantByteLast_2bits)
{
    EXPECT_FALSE(isBig());
    ISignalConfig signal1 = {"Sig1", 6, 2, ByteOrderEnum::mostSignificantByteLast, ISignalTypeEnum::primitive};
    ISignalConfig signal2 = {"Sig2", 0, 2, ByteOrderEnum::mostSignificantByteLast, ISignalTypeEnum::primitive};
    ISignalConfig signal3 = {"Sig3", 14, 2, ByteOrderEnum::mostSignificantByteLast, ISignalTypeEnum::primitive};
    ISignalConfig signal4 = {"Sig4", 8, 2, ByteOrderEnum::mostSignificantByteLast, ISignalTypeEnum::primitive};

    // PDU payload
    std::vector<uint8_t> payload = {0, 0};

    std::vector<uint8_t> iSignalData1 = {0x01};
    std::vector<uint8_t> iSignalData2 = {0x02};
    std::vector<uint8_t> iSignalData3 = {0x02};
    std::vector<uint8_t> iSignalData4 = {0x01};

    EXPECT_TRUE(putISignalDataToPdu(payload.data(), iSignalData1, signal1));
    printDataToBinaryFormat(payload, "PDU after " + signal1.iSignalName);

    EXPECT_TRUE(putISignalDataToPdu(payload.data(), iSignalData2, signal2));
    printDataToBinaryFormat(payload, "PDU after " + signal2.iSignalName);

    EXPECT_TRUE(putISignalDataToPdu(payload.data(), iSignalData3, signal3));
    printDataToBinaryFormat(payload, "PDU after " + signal3.iSignalName);

    EXPECT_TRUE(putISignalDataToPdu(payload.data(), iSignalData4, signal4));
    printDataToBinaryFormat(payload, "PDU after " + signal4.iSignalName);

    std::vector<uint8_t> expectedPdu = {0x42, 0x81};
    checkPDU(payload, expectedPdu);
}

TEST(S2S_Translation, Pack_opaque_1byte)
{
    EXPECT_FALSE(isBig());
    ISignalConfig signal1 = {"Sig1", 8, 8, ByteOrderEnum::opaque, ISignalTypeEnum::primitive};

    // PDU payload
    std::vector<uint8_t> payload = {0, 0};

    std::vector<uint8_t> iSignalData1 = {0xFF};

    EXPECT_TRUE(putISignalDataToPdu(payload.data(), iSignalData1, signal1));
    printDataToBinaryFormat(payload, "PDU after " + signal1.iSignalName);

    std::vector<uint8_t> expectedPdu{0x00, 0xFF};
    checkPDU(payload, expectedPdu);
}

TEST(S2S_Translation, Pack_opaque_2byte)
{
    EXPECT_FALSE(isBig());
    ISignalConfig signal1 = {"Sig1", 0, 16, ByteOrderEnum::opaque, ISignalTypeEnum::primitive};

    // PDU payload
    std::vector<uint8_t> payload = {0, 0};

    std::vector<uint8_t> iSignalData1 = {0x21, 0x43}; // 0x4321 in little endian representation

    EXPECT_TRUE(putISignalDataToPdu(payload.data(), iSignalData1, signal1));
    printDataToBinaryFormat(payload, "PDU after " + signal1.iSignalName);

    std::vector<uint8_t> expectedPdu{0x21, 0x43};
    checkPDU(payload, expectedPdu);
}

TEST(S2S_Translation, Pack_mostSignificantByteFirst)
{
    EXPECT_FALSE(isBig());
    ISignalConfig signal1 = {"Sig1", 7, 1, ByteOrderEnum::mostSignificantByteFirst, ISignalTypeEnum::primitive};
    ISignalConfig signal2 = {"Sig2", 6, 15, ByteOrderEnum::mostSignificantByteFirst, ISignalTypeEnum::primitive};

    // PDU payload
    std::vector<uint8_t> payload = {0, 0};

    std::vector<uint8_t> iSignalData1 = {0x00};

    EXPECT_TRUE(putISignalDataToPdu(payload.data(), iSignalData1, signal1));
    printDataToBinaryFormat(payload, "PDU after " + signal1.iSignalName);
    std::vector<uint8_t> expectedPdu{0x00, 0x00};
    checkPDU(payload, expectedPdu);

    std::vector<uint8_t> iSignalData2 = {0x6F, 0x1A};

    EXPECT_TRUE(putISignalDataToPdu(payload.data(), iSignalData2, signal2));
    printDataToBinaryFormat(payload, "PDU after " + signal2.iSignalName);
    expectedPdu = {0x1A, 0x6F};
    checkPDU(payload, expectedPdu);
}

TEST(S2S_Translation, Pack_mostSignificantByteFirst2ByteSignal)
{
    EXPECT_FALSE(isBig());
    ISignalConfig signal1 = {"Sig1", 7, 12, ByteOrderEnum::mostSignificantByteFirst, ISignalTypeEnum::primitive};

    // PDU payload
    std::vector<uint8_t> payload = {0, 0, 0, 0};

    std::vector<uint8_t> iSignalData1 = {0x21, 0x03}; // 0x0321 in little endian representation
    printDataToBinaryFormat(iSignalData1, signal1.iSignalName);

    EXPECT_TRUE(putISignalDataToPdu(payload.data(), iSignalData1, signal1));
    printDataToBinaryFormat(payload, "PDU after " + signal1.iSignalName);
    std::vector<uint8_t> expectedPdu{0x32, 0x10, 0x00, 0x00};
    checkPDU(payload, expectedPdu);
}

TEST(S2S_Translation, Pack_mostSignificantByteFirst3ByteSignal)
{
    EXPECT_FALSE(isBig());
    ISignalConfig signal1 = {"Sig1", 7, 20, ByteOrderEnum::mostSignificantByteFirst, ISignalTypeEnum::primitive};

    // PDU payload
    std::vector<uint8_t> payload = {0, 0, 0, 0};

    std::vector<uint8_t> iSignalData1 = {0x21, 0x43, 0x05}; // 0x054321 in little endian representation
    printDataToBinaryFormat(iSignalData1, signal1.iSignalName);

    EXPECT_TRUE(putISignalDataToPdu(payload.data(), iSignalData1, signal1));
    printDataToBinaryFormat(payload, "PDU after " + signal1.iSignalName);
    std::vector<uint8_t> expectedPdu{0x54, 0x32, 0x10, 0x00};
    checkPDU(payload, expectedPdu);
}

TEST(S2S_Translation, Pack_mostSignificantByteFirst4ByteSignal)
{
    EXPECT_FALSE(isBig());
    ISignalConfig signal1 = {"Sig1", 7, 28, ByteOrderEnum::mostSignificantByteFirst, ISignalTypeEnum::primitive};

    // PDU payload
    std::vector<uint8_t> payload = {0, 0, 0, 0};

    std::vector<uint8_t> iSignalData1 = {0x21, 0x43, 0x65, 0x07}; // 0x07654321 in little endian representation
    printDataToBinaryFormat(iSignalData1, signal1.iSignalName);

    EXPECT_TRUE(putISignalDataToPdu(payload.data(), iSignalData1, signal1));
    printDataToBinaryFormat(payload, "PDU after " + signal1.iSignalName);
    std::vector<uint8_t> expectedPdu{0x76, 0x54, 0x32, 0x10};
    checkPDU(payload, expectedPdu);
}

TEST(S2S_Translation, Pack_mostSignificantByteLast)
{
    EXPECT_FALSE(isBig());
    ISignalConfig signal1 = {"Sig1", 0, 1, ByteOrderEnum::mostSignificantByteLast, ISignalTypeEnum::primitive};
    ISignalConfig signal2 = {"Sig2", 1, 15, ByteOrderEnum::mostSignificantByteLast, ISignalTypeEnum::primitive};

    // PDU payload
    std::vector<uint8_t> payload = {0, 0};

    std::vector<uint8_t> iSignalData1 = {0x00};

    EXPECT_TRUE(putISignalDataToPdu(payload.data(), iSignalData1, signal1));
    printDataToBinaryFormat(payload, "PDU after " + signal1.iSignalName);
    std::vector<uint8_t> expectedPdu{0, 0};
    checkPDU(payload, expectedPdu);

    std::vector<uint8_t> iSignalData2 = {0x1A, 0x6F};

    EXPECT_TRUE(putISignalDataToPdu(payload.data(), iSignalData2, signal2));
    printDataToBinaryFormat(payload, "PDU after " + signal2.iSignalName);
    expectedPdu = {0x34, 0xDE};
    checkPDU(payload, expectedPdu);
}

TEST(S2S_Translation, Pack_mostSignificantByteLast2ByteSignal)
{
    EXPECT_FALSE(isBig());
    ISignalConfig signal1 = {"Sig1", 0, 12, ByteOrderEnum::mostSignificantByteLast, ISignalTypeEnum::primitive};

    // PDU payload
    std::vector<uint8_t> payload = {0, 0, 0, 0};

    std::vector<uint8_t> iSignalData1 = {0x21, 0x03}; // 0x0321 in little endian representation
    printDataToBinaryFormat(iSignalData1, signal1.iSignalName);

    EXPECT_TRUE(putISignalDataToPdu(payload.data(), iSignalData1, signal1));
    printDataToBinaryFormat(payload, "PDU after " + signal1.iSignalName);
    std::vector<uint8_t> expectedPdu{0x21, 0x03, 0x00, 0x00};
    checkPDU(payload, expectedPdu);
}

TEST(S2S_Translation, Pack_opaque_3byte)
{
    EXPECT_FALSE(isBig());
    ISignalConfig signal1 = {"Sig1", 8, 24, ByteOrderEnum::opaque, ISignalTypeEnum::primitive};

    // PDU payload
    std::vector<uint8_t> payload = {0, 0, 0, 0};

    std::vector<uint8_t> iSignalData1 = {0x21, 0x43, 0x65}; // 0x654321 in little endian representation

    EXPECT_TRUE(putISignalDataToPdu(payload.data(), iSignalData1, signal1));
    printDataToBinaryFormat(payload, "PDU after " + signal1.iSignalName);

    std::vector<uint8_t> expectedPdu{0x00, 0x21, 0x43, 0x65};
    checkPDU(payload, expectedPdu);
}

TEST(S2S_Translation, Pack_mostSignificantByteLast3ByteSignal)
{
    EXPECT_FALSE(isBig());
    ISignalConfig signal1 = {"Sig1", 0, 20, ByteOrderEnum::mostSignificantByteLast, ISignalTypeEnum::primitive};

    // PDU payload
    std::vector<uint8_t> payload = {0, 0, 0, 0};

    std::vector<uint8_t> iSignalData1 = {0x21, 0x43, 0x05}; // 0x054321 in little endian representation
    printDataToBinaryFormat(iSignalData1, signal1.iSignalName);

    EXPECT_TRUE(putISignalDataToPdu(payload.data(), iSignalData1, signal1));
    printDataToBinaryFormat(payload, "PDU after " + signal1.iSignalName);
    std::vector<uint8_t> expectedPdu{0x21, 0x43, 0x05, 0x00};
    checkPDU(payload, expectedPdu);
}

TEST(S2S_Translation, Pack_mostSignificantByteLast4ByteSignal)
{
    EXPECT_FALSE(isBig());
    ISignalConfig signal1 = {"Sig1", 0, 28, ByteOrderEnum::mostSignificantByteLast, ISignalTypeEnum::primitive};

    // PDU payload
    std::vector<uint8_t> payload = {0, 0, 0, 0};

    std::vector<uint8_t> iSignalData1 = {0x21, 0x43, 0x65, 0x07}; // 0x07654321 in little endian representation
    printDataToBinaryFormat(iSignalData1, signal1.iSignalName);

    EXPECT_TRUE(putISignalDataToPdu(payload.data(), iSignalData1, signal1));
    printDataToBinaryFormat(payload, "PDU after " + signal1.iSignalName);
    std::vector<uint8_t> expectedPdu{0x21, 0x43, 0x65, 0x07};
    checkPDU(payload, expectedPdu);
}

TEST(S2S_Translation, Pack_manySignals_mostSignificantByteFirst)
{
    EXPECT_FALSE(isBig());
    ISignalConfig signal1 = {"Sig1", 7, 1, ByteOrderEnum::mostSignificantByteFirst, ISignalTypeEnum::primitive};
    ISignalConfig signal2 = {"Sig2", 6, 15, ByteOrderEnum::mostSignificantByteFirst, ISignalTypeEnum::primitive};
    ISignalConfig signal3 = {"Sig3", 23, 1, ByteOrderEnum::mostSignificantByteFirst, ISignalTypeEnum::primitive};
    ISignalConfig signal4 = {"Sig4", 22, 15, ByteOrderEnum::mostSignificantByteFirst, ISignalTypeEnum::primitive};
    ISignalConfig signal5 = {"Sig5", 39, 1, ByteOrderEnum::mostSignificantByteFirst, ISignalTypeEnum::primitive};
    ISignalConfig signal6 = {"Sig6", 38, 15, ByteOrderEnum::mostSignificantByteFirst, ISignalTypeEnum::primitive};
    ISignalConfig signal7 = {"Sig7", 55, 1, ByteOrderEnum::mostSignificantByteFirst, ISignalTypeEnum::primitive};
    ISignalConfig signal8 = {"Sig8", 54, 15, ByteOrderEnum::mostSignificantByteFirst, ISignalTypeEnum::primitive};

    // PDU payload
    std::vector<uint8_t> payload = {0, 0, 0, 0, 0, 0, 0, 0};

    std::vector<uint8_t> iSignalData1 = {0};
    std::vector<uint8_t> iSignalData2 = {0x6F, 0x1A};
    std::vector<uint8_t> iSignalData3 = {1};
    std::vector<uint8_t> iSignalData4 = {0x70, 0x1A};
    std::vector<uint8_t> iSignalData5 = {0};
    std::vector<uint8_t> iSignalData6 = {0x71, 0x1A};
    std::vector<uint8_t> iSignalData7 = {1};
    std::vector<uint8_t> iSignalData8 = {0x72, 0x1A};

    EXPECT_TRUE(putISignalDataToPdu(payload.data(), iSignalData1, signal1));
    printDataToBinaryFormat(payload, "PDU after " + signal1.iSignalName);
    std::vector<uint8_t> expectedPdu{0, 0, 0, 0, 0, 0, 0, 0};
    checkPDU(payload, expectedPdu);

    EXPECT_TRUE(putISignalDataToPdu(payload.data(), iSignalData2, signal2));
    printDataToBinaryFormat(payload, "PDU after " + signal2.iSignalName);
    expectedPdu = {0x1A, 0x6F, 0, 0, 0, 0, 0, 0};
    checkPDU(payload, expectedPdu);

    EXPECT_TRUE(putISignalDataToPdu(payload.data(), iSignalData3, signal3));
    printDataToBinaryFormat(payload, "PDU after " + signal3.iSignalName);
    expectedPdu = {0x1A, 0x6F, 0x80, 0, 0, 0, 0, 0};
    checkPDU(payload, expectedPdu);

    EXPECT_TRUE(putISignalDataToPdu(payload.data(), iSignalData4, signal4));
    printDataToBinaryFormat(payload, "PDU after " + signal4.iSignalName);
    expectedPdu = {0x1A, 0x6F, 0x9A, 0x70, 0, 0, 0, 0};
    checkPDU(payload, expectedPdu);

    EXPECT_TRUE(putISignalDataToPdu(payload.data(), iSignalData5, signal5));
    printDataToBinaryFormat(payload, "PDU after " + signal5.iSignalName);

    EXPECT_TRUE(putISignalDataToPdu(payload.data(), iSignalData6, signal6));
    printDataToBinaryFormat(payload, "PDU after " + signal6.iSignalName);

    EXPECT_TRUE(putISignalDataToPdu(payload.data(), iSignalData7, signal7));
    printDataToBinaryFormat(payload, "PDU after " + signal7.iSignalName);

    EXPECT_TRUE(putISignalDataToPdu(payload.data(), iSignalData8, signal8));
    printDataToBinaryFormat(payload, "PDU after " + signal8.iSignalName);

    expectedPdu = {0x1A, 0x6F, 0x9A, 0x70, 0x1A, 0x71, 0x9A, 0x72};
    checkPDU(payload, expectedPdu);
}

TEST(S2S_Translation, Pack_signalSizeLargerMSB)
{
    EXPECT_FALSE(isBig());
    ISignalConfig signal1 = {"Sig1", 7, 1, ByteOrderEnum::mostSignificantByteFirst, ISignalTypeEnum::primitive};

    // PDU payload
    std::vector<uint8_t> payload = {0, 0};

    std::vector<uint8_t> iSignalData1 = {0x01, 0x00}; // 0x0001 in little endian representation

    EXPECT_TRUE(putISignalDataToPdu(payload.data(), iSignalData1, signal1));
    printDataToBinaryFormat(payload, "PDU after " + signal1.iSignalName);
    std::vector<uint8_t> expectedPdu{0x80, 0x00};
    checkPDU(payload, expectedPdu);
}

TEST(S2S_Translation, Pack_signalSizeLargerLSB)
{
    EXPECT_FALSE(isBig());
    ISignalConfig signal1 = {"Sig1", 0, 1, ByteOrderEnum::mostSignificantByteLast, ISignalTypeEnum::primitive};

    // PDU payload
    std::vector<uint8_t> payload = {0, 0};

    std::vector<uint8_t> iSignalData1 = {0x01, 0x00}; // 0x0001 in little endian representation

    EXPECT_TRUE(putISignalDataToPdu(payload.data(), iSignalData1, signal1));
    printDataToBinaryFormat(payload, "PDU after " + signal1.iSignalName);
    std::vector<uint8_t> expectedPdu{0x01, 0x00};
    checkPDU(payload, expectedPdu);
}

TEST(S2S_Translation, Pack_signalSizeLargerOpaque)
{
    EXPECT_FALSE(isBig());
    ISignalConfig signal1 = {"Sig1", 0, 8, ByteOrderEnum::opaque, ISignalTypeEnum::primitive};

    // PDU payload
    std::vector<uint8_t> payload = {0, 0};

    std::vector<uint8_t> iSignalData1 = {0x01, 0x00}; // 0x0001 in little endian representation

    EXPECT_TRUE(putISignalDataToPdu(payload.data(), iSignalData1, signal1));
    printDataToBinaryFormat(payload, "PDU after " + signal1.iSignalName);
    std::vector<uint8_t> expectedPdu{0x01, 0x00};
    checkPDU(payload, expectedPdu);
}

TEST(S2S_Translation, pack_unpack_Array_Opaque)
{
    EXPECT_FALSE(isBig());

    ISignalConfig signalConfig               = {"Sig1", 0, 80, ByteOrderEnum::opaque, ISignalTypeEnum::array};
    std::vector<uint8_t> iSignalDataSend     = {0xBE, 0xD3, 0xAA, 0x7D, 0xD3, 0xBF, 0x7A, 0x5E, 0x23, 0x34};
    std::vector<uint8_t> iSignalDataExpected = iSignalDataSend;
    std::vector<uint8_t> iSignalDataRecv     = {0};
    std::vector<uint8_t> expectedPdu         = iSignalDataSend;

    // PDU payload
    std::vector<uint8_t> payload;
    payload.resize(11);

    bool correct = putISignalDataToPdu(payload.data(), iSignalDataSend, signalConfig);
    EXPECT_TRUE(correct);

    printDataToBinaryFormat(payload, "PDU");

    checkPDU(expectedPdu, iSignalDataSend);

    EXPECT_TRUE(getISignalDataFromPdu(payload.data(), iSignalDataRecv, signalConfig));
    printDataToBinaryFormat(iSignalDataRecv, "Signal recv");
    EXPECT_EQ(iSignalDataSend, iSignalDataRecv);
}

TEST(S2S_Translation, pack_Array_Opaque_SizeLarger)
{
    EXPECT_FALSE(isBig());
    ISignalConfig signalConfig               = {"Sig1", 0, 24, ByteOrderEnum::opaque, ISignalTypeEnum::array};
    std::vector<uint8_t> iSignalDataSend     = {0xBE, 0xD3, 0xAA, 0, 0};
    std::vector<uint8_t> iSignalDataExpected = {0xBE, 0xD3, 0xAA};
    std::vector<uint8_t> iSignalDataRecv     = {0};
    std::vector<uint8_t> expectedPdu         = iSignalDataSend;

    // PDU payload
    std::vector<uint8_t> payload;
    payload.resize(5);
    bool correct = putISignalDataToPdu(payload.data(), iSignalDataSend, signalConfig);
    EXPECT_TRUE(correct);

    checkPDU(payload, iSignalDataSend);

    EXPECT_TRUE(getISignalDataFromPdu(payload.data(), iSignalDataRecv, signalConfig));
    EXPECT_EQ(iSignalDataExpected, iSignalDataRecv);
}

TEST(S2S_Translation, Pack_testBitPattern)
{
    EXPECT_FALSE(isBig());
    ISignalConfig signal1 = {"Sig1", 3, 6, ByteOrderEnum::mostSignificantByteFirst, ISignalTypeEnum::primitive};
    ISignalConfig signal2 = {"Sig2", 10, 6, ByteOrderEnum::mostSignificantByteFirst, ISignalTypeEnum::primitive};
    ISignalConfig signal3 = {"Sig3", 16, 3, ByteOrderEnum::mostSignificantByteLast, ISignalTypeEnum::primitive};
    std::vector<uint8_t> iSignalDataRecv1 = {0};
    std::vector<uint8_t> iSignalDataRecv2 = {0};
    std::vector<uint8_t> iSignalDataRecv3 = {0};

    // Expected PDU = 10101010 10101101 01001111
    std::vector<uint8_t> expectedPdu = {0xAA, 0xAD, 0x4F};

    // PDU payload
    std::vector<uint8_t> payload      = {0xAA, 0xAA, 0xAA};
    std::vector<uint8_t> iSignalData1 = {0x2A};
    std::vector<uint8_t> iSignalData2 = {0x2A};
    std::vector<uint8_t> iSignalData3 = {0x07};

    std::vector<uint8_t> iSignalDataExpected1 = iSignalData1;
    std::vector<uint8_t> iSignalDataExpected2 = iSignalData2;
    std::vector<uint8_t> iSignalDataExpected3 = iSignalData3;

    EXPECT_TRUE(putISignalDataToPdu(payload.data(), iSignalData1, signal1));
    EXPECT_TRUE(putISignalDataToPdu(payload.data(), iSignalData2, signal2));
    EXPECT_TRUE(putISignalDataToPdu(payload.data(), iSignalData3, signal3));

    checkPDU(payload, expectedPdu);

    EXPECT_TRUE(getISignalDataFromPdu(payload.data(), iSignalDataRecv1, signal1));
    EXPECT_TRUE(getISignalDataFromPdu(payload.data(), iSignalDataRecv2, signal2));
    EXPECT_TRUE(getISignalDataFromPdu(payload.data(), iSignalDataRecv3, signal3));

    EXPECT_EQ(iSignalDataExpected1, iSignalDataRecv1);
    EXPECT_EQ(iSignalDataExpected2, iSignalDataRecv2);
    EXPECT_EQ(iSignalDataExpected3, iSignalDataRecv3);
}
//----------------------------------------------Big Endian Machine----------------

TEST(S2S_Translation, ChangeToBigEndianMachine)
{
    isBigEndian = true;
}

TEST(S2S_Translation, Pack_PackUnpack_MSB_BigEndianMachine)
{
    EXPECT_TRUE(isBig());
    std::vector<uint8_t> payload = {0x00, 0x0F}; // PDU payload

    ISignalConfig signalConfig               = {"Signal",
                                  4,
                                  8,
                                  ByteOrderEnum::mostSignificantByteFirst,
                                  ISignalTypeEnum::primitive}; // MSB
    std::vector<uint8_t> iSignalDataSend     = {0xD3};                       // 1101 0011
    std::vector<uint8_t> iSignalDataExpected = iSignalDataSend;
    std::vector<uint8_t> iSignalDataRecv     = {0};
    printDataToBinaryFormat(iSignalDataSend, "Signal sent");

    EXPECT_TRUE(putISignalDataToPdu(payload.data(), iSignalDataSend, signalConfig));
    printDataToBinaryFormat(payload, "PDU after " + signalConfig.iSignalName);
    std::vector<uint8_t> expectedPdu{0x1A, 0x6F}; // 0001 1010 | 0110 1111
    checkPDU(payload, expectedPdu);

    EXPECT_TRUE(getISignalDataFromPdu(payload.data(), iSignalDataRecv, signalConfig));
    printDataToBinaryFormat(iSignalDataRecv, "Signal recv");
    EXPECT_EQ(iSignalDataExpected, iSignalDataRecv);
}

TEST(S2S_Translation, Pack_PackUnpack_LSB_BigEndianMachine)
{
    EXPECT_TRUE(isBig());
    std::vector<uint8_t> payload = {0x0F, 0x00}; // PDU payload

    ISignalConfig signalConfig               = {"Signal",
                                  5,
                                  8,
                                  ByteOrderEnum::mostSignificantByteLast,
                                  ISignalTypeEnum::primitive}; // LSB
    std::vector<uint8_t> iSignalDataSend     = {0xD3};                       // 1101 0011
    std::vector<uint8_t> iSignalDataExpected = iSignalDataSend;
    std::vector<uint8_t> iSignalDataRecv     = {0};
    printDataToBinaryFormat(iSignalDataSend, "Signal sent");

    EXPECT_TRUE(putISignalDataToPdu(payload.data(), iSignalDataSend, signalConfig));
    printDataToBinaryFormat(payload, "PDU after " + signalConfig.iSignalName);
    std::vector<uint8_t> expectedPdu{0x6F, 0x1A}; // 0110 1111 | 0001 1010
    checkPDU(payload, expectedPdu);

    EXPECT_TRUE(getISignalDataFromPdu(payload.data(), iSignalDataRecv, signalConfig));
    printDataToBinaryFormat(iSignalDataRecv, "Signal recv");
    EXPECT_EQ(iSignalDataExpected, iSignalDataRecv);
}

TEST(S2S_Translation, Pack_PackUnpack_Opaque_BigEndianMachine)
{
    EXPECT_TRUE(isBig());
    std::vector<uint8_t> payload = {0x0F, 0x00}; // PDU payload

    ISignalConfig signalConfig = {"Signal", 8, 8, ByteOrderEnum::opaque, ISignalTypeEnum::primitive}; // Opaque
    std::vector<uint8_t> iSignalDataSend     = {0xD3};                                                // 1101 0011
    std::vector<uint8_t> iSignalDataExpected = iSignalDataSend;
    std::vector<uint8_t> iSignalDataRecv     = {0};
    printDataToBinaryFormat(iSignalDataSend, "Signal sent");

    EXPECT_TRUE(putISignalDataToPdu(payload.data(), iSignalDataSend, signalConfig));
    printDataToBinaryFormat(payload, "PDU after " + signalConfig.iSignalName);
    std::vector<uint8_t> expectedPdu{0x0F, 0xD3}; // 0000 1111 | 1101 0011
    checkPDU(payload, expectedPdu);

    EXPECT_TRUE(getISignalDataFromPdu(payload.data(), iSignalDataRecv, signalConfig));
    printDataToBinaryFormat(iSignalDataRecv, "Signal recv");
    EXPECT_EQ(iSignalDataExpected, iSignalDataRecv);
}

TEST(S2S_Translation, Pack_opaque_1byte_BigEndianMachine)
{
    EXPECT_TRUE(isBig());
    ISignalConfig signal1 = {"Sig1", 8, 8, ByteOrderEnum::opaque, ISignalTypeEnum::primitive};

    // PDU payload
    std::vector<uint8_t> payload = {0, 0};

    std::vector<uint8_t> iSignalData1 = {0xFF};

    EXPECT_TRUE(putISignalDataToPdu(payload.data(), iSignalData1, signal1));
    printDataToBinaryFormat(payload, "PDU after " + signal1.iSignalName);

    std::vector<uint8_t> expectedPdu{0x00, 0xFF};
    checkPDU(payload, expectedPdu);
}

TEST(S2S_Translation, Pack_opaque_2byte_BigEndianMachine)
{
    EXPECT_TRUE(isBig());
    ISignalConfig signal1 = {"Sig1", 0, 16, ByteOrderEnum::opaque, ISignalTypeEnum::primitive};

    // PDU payload
    std::vector<uint8_t> payload = {0, 0};

    std::vector<uint8_t> iSignalData1 = {0x43, 0x21}; // 0x4321 in big endian representation

    EXPECT_TRUE(putISignalDataToPdu(payload.data(), iSignalData1, signal1));
    printDataToBinaryFormat(payload, "PDU after " + signal1.iSignalName);

    std::vector<uint8_t> expectedPdu{0x21, 0x43};
    checkPDU(payload, expectedPdu);
}

TEST(S2S_Translation, Pack_opaque_3byte_BigEndianMachine)
{
    EXPECT_TRUE(isBig());
    ISignalConfig signal1 = {"Sig1", 8, 24, ByteOrderEnum::opaque, ISignalTypeEnum::primitive};

    // PDU payload
    std::vector<uint8_t> payload = {0, 0, 0, 0};

    std::vector<uint8_t> iSignalData1 = {0x65, 0x43, 0x21}; // 0x654321 in big endian representation

    EXPECT_TRUE(putISignalDataToPdu(payload.data(), iSignalData1, signal1));
    printDataToBinaryFormat(payload, "PDU after " + signal1.iSignalName);

    std::vector<uint8_t> expectedPdu{0x00, 0x21, 0x43, 0x65};
    checkPDU(payload, expectedPdu);
}

TEST(S2S_Translation, Pack_mostSignificantByteFirst_BigEndianMachine)
{
    EXPECT_TRUE(isBig());
    ISignalConfig signal1 = {"Sig1", 7, 1, ByteOrderEnum::mostSignificantByteFirst, ISignalTypeEnum::primitive};
    ISignalConfig signal2 = {"Sig2", 6, 15, ByteOrderEnum::mostSignificantByteFirst, ISignalTypeEnum::primitive};

    // PDU payload
    std::vector<uint8_t> payload = {0, 0};

    std::vector<uint8_t> iSignalData1 = {0x00};

    EXPECT_TRUE(putISignalDataToPdu(payload.data(), iSignalData1, signal1));
    printDataToBinaryFormat(payload, "PDU after " + signal1.iSignalName);
    std::vector<uint8_t> expectedPdu{0x00, 0x00};
    checkPDU(payload, expectedPdu);

    std::vector<uint8_t> iSignalData2 = {0x1A, 0x6F}; // 0x1A6F in big endian representation

    EXPECT_TRUE(putISignalDataToPdu(payload.data(), iSignalData2, signal2));
    printDataToBinaryFormat(payload, "PDU after " + signal2.iSignalName);
    expectedPdu = {0x1A, 0x6F};
    checkPDU(payload, expectedPdu);
}

TEST(S2S_Translation, Pack_mostSignificantByteFirst2ByteSignal_BigEndianMachine)
{
    EXPECT_TRUE(isBig());
    ISignalConfig signal1 = {"Sig1", 7, 12, ByteOrderEnum::mostSignificantByteFirst, ISignalTypeEnum::primitive};

    // PDU payload
    std::vector<uint8_t> payload = {0, 0, 0, 0};

    std::vector<uint8_t> iSignalData1 = {0x03, 0x21}; // 0x0321 in big endian representation
    printDataToBinaryFormat(iSignalData1, signal1.iSignalName);

    EXPECT_TRUE(putISignalDataToPdu(payload.data(), iSignalData1, signal1));
    printDataToBinaryFormat(payload, "PDU after " + signal1.iSignalName);
    std::vector<uint8_t> expectedPdu{0x32, 0x10, 0x00, 0x00};
    checkPDU(payload, expectedPdu);
}

TEST(S2S_Translation, Pack_mostSignificantByteFirst3ByteSignal_BigEndianMachine)
{
    EXPECT_TRUE(isBig());
    ISignalConfig signal1 = {"Sig1", 7, 20, ByteOrderEnum::mostSignificantByteFirst, ISignalTypeEnum::primitive};

    // PDU payload
    std::vector<uint8_t> payload = {0, 0, 0, 0};

    std::vector<uint8_t> iSignalData1 = {0x05, 0x43, 0x21}; // 0x054321 in big endian representation
    printDataToBinaryFormat(iSignalData1, signal1.iSignalName);

    EXPECT_TRUE(putISignalDataToPdu(payload.data(), iSignalData1, signal1));
    printDataToBinaryFormat(payload, "PDU after " + signal1.iSignalName);
    std::vector<uint8_t> expectedPdu{0x54, 0x32, 0x10, 0x00};
    checkPDU(payload, expectedPdu);
}

TEST(S2S_Translation, Pack_mostSignificantByteFirst4ByteSignal_BigEndianMachine)
{
    EXPECT_TRUE(isBig());
    ISignalConfig signal1 = {"Sig1", 7, 28, ByteOrderEnum::mostSignificantByteFirst, ISignalTypeEnum::primitive};

    // PDU payload
    std::vector<uint8_t> payload = {0, 0, 0, 0};

    std::vector<uint8_t> iSignalData1 = {0x07, 0x65, 0x43, 0x21}; // 0x07654321 in big endian representation
    printDataToBinaryFormat(iSignalData1, signal1.iSignalName);

    EXPECT_TRUE(putISignalDataToPdu(payload.data(), iSignalData1, signal1));
    printDataToBinaryFormat(payload, "PDU after " + signal1.iSignalName);
    std::vector<uint8_t> expectedPdu{0x76, 0x54, 0x32, 0x10};
    checkPDU(payload, expectedPdu);
}

TEST(S2S_Translation, Pack_mostSignificantByteLast_BigEndianMachine)
{
    EXPECT_TRUE(isBig());
    ISignalConfig signal1 = {"Sig1", 0, 1, ByteOrderEnum::mostSignificantByteLast, ISignalTypeEnum::primitive};
    ISignalConfig signal2 = {"Sig2", 1, 15, ByteOrderEnum::mostSignificantByteLast, ISignalTypeEnum::primitive};

    // PDU payload
    std::vector<uint8_t> payload = {0, 0};

    std::vector<uint8_t> iSignalData1 = {0x00};

    EXPECT_TRUE(putISignalDataToPdu(payload.data(), iSignalData1, signal1));
    printDataToBinaryFormat(payload, "PDU after " + signal1.iSignalName);
    std::vector<uint8_t> expectedPdu{0, 0};
    checkPDU(payload, expectedPdu);

    std::vector<uint8_t> iSignalData2 = {0x6F, 0x1A}; // 0x6F1A in big endian representation

    EXPECT_TRUE(putISignalDataToPdu(payload.data(), iSignalData2, signal2));
    printDataToBinaryFormat(payload, "PDU after " + signal2.iSignalName);
    expectedPdu = {0x34, 0xDE};
    checkPDU(payload, expectedPdu);
}

TEST(S2S_Translation, Pack_mostSignificantByteLast2ByteSignal_BigEndianMachine)
{
    EXPECT_TRUE(isBig());
    ISignalConfig signal1 = {"Sig1", 0, 12, ByteOrderEnum::mostSignificantByteLast, ISignalTypeEnum::primitive};

    // PDU payload
    std::vector<uint8_t> payload = {0, 0, 0, 0};

    std::vector<uint8_t> iSignalData1 = {0x03, 0x21}; // 0x0321 in big endian representation
    printDataToBinaryFormat(iSignalData1, signal1.iSignalName);

    EXPECT_TRUE(putISignalDataToPdu(payload.data(), iSignalData1, signal1));
    printDataToBinaryFormat(payload, "PDU after " + signal1.iSignalName);
    std::vector<uint8_t> expectedPdu{0x21, 0x03, 0x00, 0x00};
    checkPDU(payload, expectedPdu);
}

TEST(S2S_Translation, Pack_mostSignificantByteLast3ByteSignal_BigEndianMachine)
{
    EXPECT_TRUE(isBig());
    ISignalConfig signal1 = {"Sig1", 0, 20, ByteOrderEnum::mostSignificantByteLast, ISignalTypeEnum::primitive};

    // PDU payload
    std::vector<uint8_t> payload = {0, 0, 0, 0};

    std::vector<uint8_t> iSignalData1 = {0x05, 0x43, 0x21}; // 0x054321 in big endian representation
    printDataToBinaryFormat(iSignalData1, signal1.iSignalName);

    EXPECT_TRUE(putISignalDataToPdu(payload.data(), iSignalData1, signal1));
    printDataToBinaryFormat(payload, "PDU after " + signal1.iSignalName);
    std::vector<uint8_t> expectedPdu{0x21, 0x43, 0x05, 0x00};
    checkPDU(payload, expectedPdu);
}

TEST(S2S_Translation, Pack_mostSignificantByteLast4ByteSignal_BigEndianMachine)
{
    EXPECT_TRUE(isBig());
    ISignalConfig signal1 = {"Sig1", 0, 28, ByteOrderEnum::mostSignificantByteLast, ISignalTypeEnum::primitive};

    // PDU payload
    std::vector<uint8_t> payload = {0, 0, 0, 0};

    std::vector<uint8_t> iSignalData1 = {0x07, 0x65, 0x43, 0x21}; // 0x07654321 in big endian representation
    printDataToBinaryFormat(iSignalData1, signal1.iSignalName);

    EXPECT_TRUE(putISignalDataToPdu(payload.data(), iSignalData1, signal1));
    printDataToBinaryFormat(payload, "PDU after " + signal1.iSignalName);
    std::vector<uint8_t> expectedPdu{0x21, 0x43, 0x65, 0x07};
    checkPDU(payload, expectedPdu);
}

TEST(S2S_Translation, Pack_signalSizeLargerMSB_BigEndianMachine)
{
    EXPECT_TRUE(isBig());
    ISignalConfig signal1 = {"Sig1", 7, 1, ByteOrderEnum::mostSignificantByteFirst, ISignalTypeEnum::primitive};

    // PDU payload
    std::vector<uint8_t> payload = {0, 0};

    std::vector<uint8_t> iSignalData1 = {0x00, 0x01}; // 0x0001 in big endian representation

    EXPECT_TRUE(putISignalDataToPdu(payload.data(), iSignalData1, signal1));
    printDataToBinaryFormat(payload, "PDU after " + signal1.iSignalName);
    std::vector<uint8_t> expectedPdu{0x80, 0x00};
    checkPDU(payload, expectedPdu);
}

TEST(S2S_Translation, Pack_signalSizeLargerLSB_BigEndianMachine)
{
    EXPECT_TRUE(isBig());
    ISignalConfig signal1 = {"Sig1", 0, 1, ByteOrderEnum::mostSignificantByteLast, ISignalTypeEnum::primitive};

    // PDU payload
    std::vector<uint8_t> payload = {0, 0};

    std::vector<uint8_t> iSignalData1 = {0x00, 0x01}; // 0x0001 in big endian representation

    EXPECT_TRUE(putISignalDataToPdu(payload.data(), iSignalData1, signal1));
    printDataToBinaryFormat(payload, "PDU after " + signal1.iSignalName);
    std::vector<uint8_t> expectedPdu{0x01, 0x00};
    checkPDU(payload, expectedPdu);
}

TEST(S2S_Translation, Pack_signalSizeLargerOpaque_BigEndianMachine)
{
    EXPECT_TRUE(isBig());
    ISignalConfig signal1 = {"Sig1", 0, 8, ByteOrderEnum::opaque, ISignalTypeEnum::primitive};

    // PDU payload
    std::vector<uint8_t> payload = {0, 0};

    std::vector<uint8_t> iSignalData1 = {0x00, 0x01}; // 0x0001 in big endian representation

    EXPECT_TRUE(putISignalDataToPdu(payload.data(), iSignalData1, signal1));
    printDataToBinaryFormat(payload, "PDU after " + signal1.iSignalName);
    std::vector<uint8_t> expectedPdu{0x01, 0x00};
    checkPDU(payload, expectedPdu);
}

TEST(S2S_Translation, getISignalDataFromPdu_LittleEndian_BigEndianMachine)
{
    EXPECT_TRUE(isBig());
    ISignalConfig config;
    config.startPosition    = 8;
    config.length           = 6;
    config.packingByteOrder = mostSignificantByteLast;
    config.iSignalType      = primitive;

    std::vector<uint8_t> iSignalInBuffer;
    std::vector<uint8_t> PduData = {0x1A, 0x6F, 0x9B, 0x75, 0x6F};

    /// PDU = 00011010 01101111 10011011 01110101 01101111

    printDataToBinaryFormat(PduData, "PDU");

    bool correct = getISignalDataFromPdu(PduData.data(), iSignalInBuffer, config);
    EXPECT_EQ(correct, true);

    printDataToBinaryFormat(iSignalInBuffer, "Signal1");

    // Expected = 0010 1111 (2) = 0x2F (16)
    EXPECT_EQ(SignalToInt(iSignalInBuffer), 0x2F);

    // 2 bytes signal
    config.length = 12;
    correct       = getISignalDataFromPdu(PduData.data(), iSignalInBuffer, config);
    EXPECT_EQ(correct, true);

    printDataToBinaryFormat(iSignalInBuffer, "Signal2");

    // Expected = 01101111 00001011 (2) = 0x6F0B (16)
    EXPECT_EQ(SignalToInt(iSignalInBuffer), 0x6F0B);

    // 3 bytes signal
    config.length = 19;
    correct       = getISignalDataFromPdu(PduData.data(), iSignalInBuffer, config);
    EXPECT_EQ(correct, true);

    printDataToBinaryFormat(iSignalInBuffer, "Signal3");

    // Expected = 01101111 10011011 00000101 (2) = 0x6F9B05 (16)
    EXPECT_EQ(SignalToInt(iSignalInBuffer), 0x6F9B05);

    // 4 bytes signal
    config.length = 26;
    correct       = getISignalDataFromPdu(PduData.data(), iSignalInBuffer, config);
    EXPECT_EQ(correct, true);

    printDataToBinaryFormat(iSignalInBuffer, "Signal4");

    // Expected = 11110110 10011011 0111 0101 00000011  (2) = 0x6F9B7503 (16)
    EXPECT_EQ(SignalToInt(iSignalInBuffer), 0x6F9B7503);
}

TEST(S2S_Translation, getISignalDataFromPdu_BigEndian1byte_BigEndianMachine)
{
    EXPECT_TRUE(isBig());
    ISignalConfig config;
    config.startPosition    = 4;
    config.length           = 8;
    config.packingByteOrder = mostSignificantByteFirst;
    config.iSignalType      = primitive;

    std::vector<uint8_t> iSignalInBuffer;
    std::vector<uint8_t> PduData = {0x1A, 0x6F, 0x6B};

    /// PDU = 00011010 01101111 01101011

    printDataToBinaryFormat(PduData, "PDU");

    bool correct = getISignalDataFromPdu(PduData.data(), iSignalInBuffer, config);
    EXPECT_EQ(correct, true);

    printDataToBinaryFormat(iSignalInBuffer, "Signal1");

    // Expected = 11010011 (2) = 0xD3 (16)
    EXPECT_EQ(SignalToInt(iSignalInBuffer, mostSignificantByteFirst), 0xD3);

    config.length = 6;

    correct = getISignalDataFromPdu(PduData.data(), iSignalInBuffer, config);
    EXPECT_EQ(correct, true);

    printDataToBinaryFormat(iSignalInBuffer, "Signal2");

    // Expected = 00110100 (2) = 0x34 (16)
    EXPECT_EQ(SignalToInt(iSignalInBuffer, mostSignificantByteFirst), 0x34);
}

TEST(S2S_Translation, getISignalDataFromPdu_BigEndian2byte_BigEndianMachine)
{
    EXPECT_TRUE(isBig());
    ISignalConfig config;
    config.startPosition    = 7;
    config.length           = 16;
    config.packingByteOrder = mostSignificantByteFirst;
    config.iSignalType      = primitive;

    std::vector<uint8_t> iSignalInBuffer;
    std::vector<uint8_t> PduData = {0x1A, 0x6F, 0x6B};

    /// PDU = 00011010 01101111 01101011

    printDataToBinaryFormat(PduData, "PDU");

    bool correct = getISignalDataFromPdu(PduData.data(), iSignalInBuffer, config);
    EXPECT_EQ(correct, true);

    printDataToBinaryFormat(iSignalInBuffer, "Signal1");

    // Expected = 00011010 01101111 (2) = 0x1A6F (16)
    EXPECT_EQ(SignalToInt(iSignalInBuffer, mostSignificantByteFirst), 0x1A6F);

    config.startPosition = 5;

    correct = getISignalDataFromPdu(PduData.data(), iSignalInBuffer, config);
    EXPECT_EQ(correct, true);

    printDataToBinaryFormat(iSignalInBuffer, "Signal2");

    // Expected = 01101001 10111101 (2) = 0x69BD (16)
    EXPECT_EQ(SignalToInt(iSignalInBuffer, mostSignificantByteFirst), 0x69BD);
}

TEST(S2S_Translation, getISignalDataFromPdu_BigEndian3byte_BigEndianMachine)
{
    EXPECT_TRUE(isBig());
    ISignalConfig config;
    config.startPosition    = 4;
    config.length           = 20;
    config.packingByteOrder = mostSignificantByteFirst;
    config.iSignalType      = primitive;

    std::vector<uint8_t> iSignalInBuffer;
    std::vector<uint8_t> PduData = {0x1A, 0x6F, 0x9B, 0x75};

    /// PDU = 00011010 01101111 10011011 01110101

    printDataToBinaryFormat(PduData, "PDU");

    bool correct = getISignalDataFromPdu(PduData.data(), iSignalInBuffer, config);
    EXPECT_EQ(correct, true);

    printDataToBinaryFormat(iSignalInBuffer, "Signal1");

    // Expected = 00001101 00110111 11001101 (2) = 0x0D35CD (16)
    EXPECT_EQ(SignalToInt(iSignalInBuffer, mostSignificantByteFirst), 0x0D37CD);

    config.startPosition = 15;
    config.length        = 20;

    correct = getISignalDataFromPdu(PduData.data(), iSignalInBuffer, config);
    EXPECT_EQ(correct, true);

    printDataToBinaryFormat(iSignalInBuffer, "Signal2");

    // Expected = 00000110 11111001 10110111 = 0x06F9B7 (16)
    EXPECT_EQ(SignalToInt(iSignalInBuffer, mostSignificantByteFirst), 0x06F9B7);
}

TEST(S2S_Translation, getISignalDataFromPdu_Opaque_BigEndianMachine)
{
    EXPECT_TRUE(isBig());
    ISignalConfig config;
    config.startPosition    = 8;
    config.length           = 8;
    config.packingByteOrder = opaque;
    config.iSignalType      = primitive;

    std::vector<uint8_t> iSignalInBuffer;
    std::vector<uint8_t> PduData = {0x1A, 0x6F, 0x9B, 0x75, 0x6F};

    /// PDU = 00011010 01101111 10011011 01110101 01101111

    printDataToBinaryFormat(PduData, "PDU");

    bool correct = getISignalDataFromPdu(PduData.data(), iSignalInBuffer, config);
    EXPECT_EQ(correct, true);

    printDataToBinaryFormat(iSignalInBuffer, "Signal1");

    // Expected = 0110 1111 (2) = 0x2F (16)
    EXPECT_EQ(SignalToInt(iSignalInBuffer), 0x6F);

    // 2 bytes signal
    config.length = 16;
    correct       = getISignalDataFromPdu(PduData.data(), iSignalInBuffer, config);
    EXPECT_EQ(correct, true);

    printDataToBinaryFormat(iSignalInBuffer, "Signal2");

    // Expected = 01101111 10011011 (2) = 0x6F0B (16)
    EXPECT_EQ(SignalToInt(iSignalInBuffer, opaque), 0x6F9B);

    // 3 bytes signal
    config.length = 24;
    correct       = getISignalDataFromPdu(PduData.data(), iSignalInBuffer, config);
    EXPECT_EQ(correct, true);

    printDataToBinaryFormat(iSignalInBuffer, "Signal3");

    // Expected = 01101111 10011011 01110101 (2) = 0x6F9B75 (16)
    EXPECT_EQ(SignalToInt(iSignalInBuffer, opaque), 0x6F9B75);

    // 4 bytes signal
    config.length = 32;
    correct       = getISignalDataFromPdu(PduData.data(), iSignalInBuffer, config);
    EXPECT_EQ(correct, true);

    printDataToBinaryFormat(iSignalInBuffer, "Signal4");

    // Expected = 11110110 10011011 01110101 01101111  (2) = 0x6F9B756F (16)
    EXPECT_EQ(SignalToInt(iSignalInBuffer, opaque), 0x6F9B756F);
}

TEST(S2S_Translation, getISignalDataFromPdu_BigEndian4byte_BigEndianMachine)
{
    EXPECT_TRUE(isBig());
    ISignalConfig config;
    config.startPosition    = 4;
    config.length           = 28;
    config.packingByteOrder = mostSignificantByteFirst;
    config.iSignalType      = primitive;

    std::vector<uint8_t> iSignalInBuffer;
    std::vector<uint8_t> PduData = {0x1A, 0x6F, 0x9B, 0x75, 0x6F};

    /// PDU = 00011010 01101111 10011011 01110101 01101111

    printDataToBinaryFormat(PduData, "PDU");

    bool correct = getISignalDataFromPdu(PduData.data(), iSignalInBuffer, config);
    EXPECT_EQ(correct, true);

    printDataToBinaryFormat(iSignalInBuffer, "Signal1");

    // Expected = 00001101 00110111 11001101 10111010 (2) = 0x0D37CDBA (16)
    EXPECT_EQ(SignalToInt(iSignalInBuffer, mostSignificantByteFirst), 0x0D37CDBA);
}

TEST(S2S_Translation, setgetISignalDataFromPdu_BigEndianExample_BigEndianMachine)
{
    EXPECT_TRUE(isBig());
    ISignalConfig signal1 = {"Sig1", 7, 1, ByteOrderEnum::mostSignificantByteFirst, ISignalTypeEnum::primitive};
    ISignalConfig signal2 = {"Sig2", 6, 15, ByteOrderEnum::mostSignificantByteFirst, ISignalTypeEnum::primitive};
    ISignalConfig signal3 = {"Sig3", 23, 1, ByteOrderEnum::mostSignificantByteFirst, ISignalTypeEnum::primitive};
    ISignalConfig signal4 = {"Sig2", 22, 15, ByteOrderEnum::mostSignificantByteFirst, ISignalTypeEnum::primitive};

    // PDU payload
    std::vector<uint8_t> payload;
    payload.resize(4);

    std::vector<uint8_t> iSignalData1;
    iSignalData1.push_back(0x00);

    bool correct = putISignalDataToPdu(payload.data(), iSignalData1, signal1);
    EXPECT_TRUE(correct);

    std::vector<uint8_t> iSignalData2;
    iSignalData2.push_back(0x1A);
    iSignalData2.push_back(0x6F);

    correct = putISignalDataToPdu(payload.data(), iSignalData2, signal2);
    EXPECT_TRUE(correct);

    std::vector<uint8_t> iSignalData3;
    iSignalData3.push_back(0x01);

    correct = putISignalDataToPdu(payload.data(), iSignalData3, signal3);
    EXPECT_TRUE(correct);

    std::vector<uint8_t> iSignalData4;
    iSignalData4.push_back(0x1A);
    iSignalData4.push_back(0x70);

    correct = putISignalDataToPdu(payload.data(), iSignalData4, signal4);
    EXPECT_TRUE(correct);

    printDataToBinaryFormat(payload, "PDU");

    std::vector<uint8_t> iSignalInBuffer;
    correct = getISignalDataFromPdu(payload.data(), iSignalInBuffer, signal1);
    EXPECT_EQ(correct, true);

    EXPECT_EQ(SignalToInt(iSignalInBuffer, mostSignificantByteFirst), 0);

    correct = getISignalDataFromPdu(payload.data(), iSignalInBuffer, signal2);
    EXPECT_EQ(correct, true);

    EXPECT_EQ(SignalToInt(iSignalInBuffer, mostSignificantByteFirst), 0x1A6F);

    correct = getISignalDataFromPdu(payload.data(), iSignalInBuffer, signal3);
    EXPECT_EQ(correct, true);

    EXPECT_EQ(SignalToInt(iSignalInBuffer, mostSignificantByteFirst), 0x01);

    correct = getISignalDataFromPdu(payload.data(), iSignalInBuffer, signal4);
    EXPECT_EQ(correct, true);

    EXPECT_EQ(SignalToInt(iSignalInBuffer, mostSignificantByteFirst), 0x1A70);
}

TEST(S2S_Translation, getISignalDataFromPdu_Mixed_BigEndianMachine)
{
    EXPECT_TRUE(isBig());
    ISignalConfig signal1 = {"Sig1", 2, 8, ByteOrderEnum::mostSignificantByteFirst, ISignalTypeEnum::primitive}; // MSB
    ISignalConfig signal2 = {"Sig2", 3, 8, ByteOrderEnum::mostSignificantByteLast, ISignalTypeEnum::primitive};  // LSB
    ISignalConfig signal3 = {"Sig3", 16, 8, ByteOrderEnum::opaque, ISignalTypeEnum::primitive}; // opqaue

    std::vector<uint8_t> iSignalInBuffer;
    std::vector<uint8_t> PduData = {0xFA, 0xD7, 0xD7};

    /// PDU = 11111010 11010111 11010111

    printDataToBinaryFormat(PduData, "PDU");

    // expected = 0101 1010 (2) = 0x5A (16)
    getISignalDataFromPdu(PduData.data(), iSignalInBuffer, signal1);
    EXPECT_EQ(SignalToInt(iSignalInBuffer), 0x5A);

    // expected = 1111 1111 (2) = 0xFF (16)
    getISignalDataFromPdu(PduData.data(), iSignalInBuffer, signal2);
    EXPECT_EQ(SignalToInt(iSignalInBuffer), 0xFF);

    // expected = 0xD7
    getISignalDataFromPdu(PduData.data(), iSignalInBuffer, signal3);
    EXPECT_EQ(SignalToInt(iSignalInBuffer), 0xD7);
}

TEST(S2S_Translation, getISignalDataFromPdu_Mixed2Bytes_BigEndianMachine)
{
    EXPECT_TRUE(isBig());
    ISignalConfig signal1 = {"Sig1", 4, 13, ByteOrderEnum::mostSignificantByteFirst, ISignalTypeEnum::primitive}; // MSB
    ISignalConfig signal2 = {"Sig2", 18, 12, ByteOrderEnum::mostSignificantByteLast, ISignalTypeEnum::primitive}; // LSB
    ISignalConfig signal3 = {"Sig3", 32, 16, ByteOrderEnum::opaque, ISignalTypeEnum::primitive}; // opaque

    std::vector<uint8_t> iSignalInBuffer;
    std::vector<uint8_t> PduData = {0x9A, 0x6F, 0x9B, 0x75, 0x6F, 0xFA};

    /// PDU = 10011010 01101111 10011011 01110101 01101111 11111010

    printDataToBinaryFormat(PduData, "PDU");

    // expected = 00011010 01101111 (2) = 0x1A6F (16)
    getISignalDataFromPdu(PduData.data(), iSignalInBuffer, signal1);
    EXPECT_EQ(SignalToInt(iSignalInBuffer, mostSignificantByteFirst), 0x1A6F);

    // expected = 01100110 00001101 (2) = 0x660D (16)
    getISignalDataFromPdu(PduData.data(), iSignalInBuffer, signal2);
    EXPECT_EQ(SignalToInt(iSignalInBuffer), 0x660D);

    // expected = 01101111 11111010 (2) = 0x6FFA (16)
    getISignalDataFromPdu(PduData.data(), iSignalInBuffer, signal3);
    EXPECT_EQ(SignalToInt(iSignalInBuffer, opaque), 0x6FFA);
}

TEST(S2S_Translation, getISignalDataFromPdu_putMixed_BigEndianMachine)
{
    EXPECT_TRUE(isBig());
    ISignalConfig signal1 = {"Sig1", 2, 8, ByteOrderEnum::mostSignificantByteFirst, ISignalTypeEnum::primitive}; // MSB
    ISignalConfig signal2 = {"Sig2", 3, 8, ByteOrderEnum::mostSignificantByteLast, ISignalTypeEnum::primitive};  // LSB

    std::vector<uint8_t> iSignalData1 = {0x5A}; // 0101 1010
    std::vector<uint8_t> iSignalData2 = {0xFF}; // 0000 1111

    // PDU payload
    std::vector<uint8_t> payload;
    payload.resize(2);

    bool correct = putISignalDataToPdu(payload.data(), iSignalData1, signal1);
    EXPECT_TRUE(correct);
    correct = putISignalDataToPdu(payload.data(), iSignalData2, signal2);
    EXPECT_TRUE(correct);

    std::vector<uint8_t> iSignalInBuffer;
    correct = getISignalDataFromPdu(payload.data(), iSignalInBuffer, signal1);
    EXPECT_EQ(correct, true);
    EXPECT_EQ(SignalToInt(iSignalInBuffer), 0x5A);

    correct = getISignalDataFromPdu(payload.data(), iSignalInBuffer, signal2);
    EXPECT_EQ(correct, true);
    EXPECT_EQ(SignalToInt(iSignalInBuffer), 0xFF);
}

TEST(S2S_Translation, getISignalDataFromPdu_putMixedMultipleBytes_BigEndianMachine)
{
    EXPECT_TRUE(isBig());
    ISignalConfig signal1 = {"Sig1", 2, 16, ByteOrderEnum::mostSignificantByteFirst, ISignalTypeEnum::primitive};
    ISignalConfig signal2 = {"Sig2", 26, 16, ByteOrderEnum::mostSignificantByteLast, ISignalTypeEnum::primitive};
    ISignalConfig signal3 = {"Sig2", 43, 24, ByteOrderEnum::mostSignificantByteLast, ISignalTypeEnum::primitive};
    ISignalConfig signal4 = {"Sig2", 71, 4, ByteOrderEnum::mostSignificantByteFirst, ISignalTypeEnum::primitive};
    ISignalConfig signal5 = {"Sig2", 77, 32, ByteOrderEnum::mostSignificantByteFirst, ISignalTypeEnum::primitive};
    ISignalConfig signal6 = {"Sig2", 114, 32, ByteOrderEnum::mostSignificantByteLast, ISignalTypeEnum::primitive};
    ISignalConfig signal7 = {"Sig2", 152, 32, ByteOrderEnum::opaque, ISignalTypeEnum::primitive};

    std::vector<uint8_t> iSignalData1 = {0x7D, 0x5A};
    std::vector<uint8_t> iSignalData2 = {0xDE, 0xF9};
    std::vector<uint8_t> iSignalData3 = {0xBE, 0xD3, 0xAA};
    std::vector<uint8_t> iSignalData4 = {0x0F};
    std::vector<uint8_t> iSignalData5 = {0xBE, 0xD3, 0xAA, 0x7D};
    std::vector<uint8_t> iSignalData6 = {0xD3, 0xBF, 0x7A, 0x5E};
    std::vector<uint8_t> iSignalData7 = {0xBE, 0xD3, 0xAA, 0x7D};

    // PDU payload
    std::vector<uint8_t> payload;
    payload.resize(23);

    bool correct = putISignalDataToPdu(payload.data(), iSignalData1, signal1);
    EXPECT_TRUE(correct);
    correct = putISignalDataToPdu(payload.data(), iSignalData2, signal2);
    EXPECT_TRUE(correct);
    correct = putISignalDataToPdu(payload.data(), iSignalData3, signal3);
    EXPECT_TRUE(correct);
    correct = putISignalDataToPdu(payload.data(), iSignalData4, signal4);
    EXPECT_TRUE(correct);
    correct = putISignalDataToPdu(payload.data(), iSignalData5, signal5);
    EXPECT_TRUE(correct);
    correct = putISignalDataToPdu(payload.data(), iSignalData6, signal6);
    EXPECT_TRUE(correct);
    correct = putISignalDataToPdu(payload.data(), iSignalData7, signal7);
    EXPECT_TRUE(correct);

    std::vector<uint8_t> iSignalInBuffer;
    correct = getISignalDataFromPdu(payload.data(), iSignalInBuffer, signal1);
    EXPECT_EQ(correct, true);
    EXPECT_EQ(SignalToInt(iSignalInBuffer, mostSignificantByteFirst), 0x7D5A);

    correct = getISignalDataFromPdu(payload.data(), iSignalInBuffer, signal2);
    EXPECT_EQ(correct, true);
    EXPECT_EQ(SignalToInt(iSignalInBuffer, mostSignificantByteLast), 0xF9DE);

    correct = getISignalDataFromPdu(payload.data(), iSignalInBuffer, signal3);
    EXPECT_EQ(correct, true);
    EXPECT_EQ(SignalToInt(iSignalInBuffer), 0xAAD3BE);

    correct = getISignalDataFromPdu(payload.data(), iSignalInBuffer, signal4);
    EXPECT_EQ(correct, true);
    EXPECT_EQ(SignalToInt(iSignalInBuffer), 0x0F);

    correct = getISignalDataFromPdu(payload.data(), iSignalInBuffer, signal5);
    EXPECT_EQ(correct, true);
    EXPECT_EQ(SignalToInt(iSignalInBuffer, mostSignificantByteFirst), 0xBED3AA7D);

    correct = getISignalDataFromPdu(payload.data(), iSignalInBuffer, signal6);
    EXPECT_EQ(correct, true);
    EXPECT_EQ(SignalToInt(iSignalInBuffer, mostSignificantByteLast), 0x5E7ABFD3);

    correct = getISignalDataFromPdu(payload.data(), iSignalInBuffer, signal7);
    EXPECT_EQ(correct, true);
    EXPECT_EQ(SignalToInt(iSignalInBuffer, opaque), 0x7DAAD3BE);
}

TEST(S2S_Translation, pack_unpack_Array_Opaque_BigEndianMachine)
{
    EXPECT_TRUE(isBig());

    ISignalConfig signalConfig               = {"Sig1", 0, 80, ByteOrderEnum::opaque, ISignalTypeEnum::array};
    std::vector<uint8_t> iSignalDataSend     = {0xBE, 0xD3, 0xAA, 0x7D, 0xD3, 0xBF, 0x7A, 0x5E, 0x23, 0x34};
    std::vector<uint8_t> iSignalDataExpected = iSignalDataSend;
    std::vector<uint8_t> iSignalDataRecv     = {0};
    std::vector<uint8_t> expectedPdu         = iSignalDataExpected;
    // PDU payload
    std::vector<uint8_t> payload;
    payload.resize(10);

    bool correct = putISignalDataToPdu(payload.data(), iSignalDataSend, signalConfig);
    EXPECT_TRUE(correct);

    printDataToBinaryFormat(payload, "PDU");
    checkPDU(payload, expectedPdu);

    EXPECT_TRUE(getISignalDataFromPdu(payload.data(), iSignalDataRecv, signalConfig));
    printDataToBinaryFormat(iSignalDataRecv, "Signal recv");
    EXPECT_EQ(iSignalDataExpected, iSignalDataRecv);
}

TEST(S2S_Translation, pack_Array_Opaque_SizeLarger_BigEndianMachine)
{
    EXPECT_TRUE(isBig());
    ISignalConfig signalConfig               = {"Sig1", 0, 24, ByteOrderEnum::opaque, ISignalTypeEnum::array};
    std::vector<uint8_t> iSignalDataSend     = {0xBE, 0xD3, 0xAA, 0, 0};
    std::vector<uint8_t> iSignalDataExpected = {0xBE, 0xD3, 0xAA};
    std::vector<uint8_t> iSignalDataRecv     = {0};
    std::vector<uint8_t> expectedPdu         = iSignalDataSend;

    // PDU payload
    std::vector<uint8_t> payload;
    payload.resize(5);
    bool correct = putISignalDataToPdu(payload.data(), iSignalDataSend, signalConfig);
    EXPECT_TRUE(correct);

    checkPDU(payload, expectedPdu);

    EXPECT_TRUE(getISignalDataFromPdu(payload.data(), iSignalDataRecv, signalConfig));
    EXPECT_EQ(iSignalDataExpected, iSignalDataRecv);
}

TEST(S2S_Translation, getISignalDataFromPdu_putMixedMultipleBytes_bitPattern_BigEndianMachine)
{
    EXPECT_TRUE(isBig());
    ISignalConfig signal1 = {"Sig1", 2, 16, ByteOrderEnum::mostSignificantByteFirst, ISignalTypeEnum::primitive};
    ISignalConfig signal2 = {"Sig2", 26, 16, ByteOrderEnum::mostSignificantByteLast, ISignalTypeEnum::primitive};
    ISignalConfig signal3 = {"Sig2", 43, 24, ByteOrderEnum::mostSignificantByteLast, ISignalTypeEnum::primitive};
    ISignalConfig signal4 = {"Sig2", 71, 4, ByteOrderEnum::mostSignificantByteFirst, ISignalTypeEnum::primitive};
    ISignalConfig signal5 = {"Sig2", 77, 32, ByteOrderEnum::mostSignificantByteFirst, ISignalTypeEnum::primitive};
    ISignalConfig signal6 = {"Sig2", 114, 32, ByteOrderEnum::mostSignificantByteLast, ISignalTypeEnum::primitive};
    ISignalConfig signal7 = {"Sig2", 152, 32, ByteOrderEnum::opaque, ISignalTypeEnum::primitive};

    std::vector<uint8_t> iSignalData1 = {0x7D, 0x5A};
    std::vector<uint8_t> iSignalData2 = {0xDE, 0xF9};
    std::vector<uint8_t> iSignalData3 = {0xBE, 0xD3, 0xAA};
    std::vector<uint8_t> iSignalData4 = {0x0F};
    std::vector<uint8_t> iSignalData5 = {0xBE, 0xD3, 0xAA, 0x7D};
    std::vector<uint8_t> iSignalData6 = {0xD3, 0xBF, 0x7A, 0x5E};
    std::vector<uint8_t> iSignalData7 = {0xBE, 0xD3, 0xAA, 0x7D};

    // PDU payload
    std::vector<uint8_t> payload;
    payload.resize(23);
    // set PDU bit pattern to 0xFF
    memset(payload.data(), 0xFF, payload.size());

    bool correct = putISignalDataToPdu(payload.data(), iSignalData1, signal1);
    EXPECT_TRUE(correct);
    correct = putISignalDataToPdu(payload.data(), iSignalData2, signal2);
    EXPECT_TRUE(correct);
    correct = putISignalDataToPdu(payload.data(), iSignalData3, signal3);
    EXPECT_TRUE(correct);
    correct = putISignalDataToPdu(payload.data(), iSignalData4, signal4);
    EXPECT_TRUE(correct);
    correct = putISignalDataToPdu(payload.data(), iSignalData5, signal5);
    EXPECT_TRUE(correct);
    correct = putISignalDataToPdu(payload.data(), iSignalData6, signal6);
    EXPECT_TRUE(correct);
    correct = putISignalDataToPdu(payload.data(), iSignalData7, signal7);
    EXPECT_TRUE(correct);

    std::vector<uint8_t> iSignalInBuffer;
    correct = getISignalDataFromPdu(payload.data(), iSignalInBuffer, signal1);
    EXPECT_EQ(correct, true);
    EXPECT_EQ(SignalToInt(iSignalInBuffer, mostSignificantByteFirst), 0x7D5A);

    correct = getISignalDataFromPdu(payload.data(), iSignalInBuffer, signal2);
    EXPECT_EQ(correct, true);
    EXPECT_EQ(SignalToInt(iSignalInBuffer, mostSignificantByteLast), 0xF9DE);

    correct = getISignalDataFromPdu(payload.data(), iSignalInBuffer, signal3);
    EXPECT_EQ(correct, true);
    EXPECT_EQ(SignalToInt(iSignalInBuffer), 0xAAD3BE);

    correct = getISignalDataFromPdu(payload.data(), iSignalInBuffer, signal4);
    EXPECT_EQ(correct, true);
    EXPECT_EQ(SignalToInt(iSignalInBuffer), 0x0F);

    correct = getISignalDataFromPdu(payload.data(), iSignalInBuffer, signal5);
    EXPECT_EQ(correct, true);
    EXPECT_EQ(SignalToInt(iSignalInBuffer, mostSignificantByteFirst), 0xBED3AA7D);

    correct = getISignalDataFromPdu(payload.data(), iSignalInBuffer, signal6);
    EXPECT_EQ(correct, true);
    EXPECT_EQ(SignalToInt(iSignalInBuffer, mostSignificantByteLast), 0x5E7ABFD3);

    correct = getISignalDataFromPdu(payload.data(), iSignalInBuffer, signal7);
    EXPECT_EQ(correct, true);
    EXPECT_EQ(SignalToInt(iSignalInBuffer, opaque), 0x7DAAD3BE);
}

TEST(S2S_Translation, Pack_testBitPattern_BigEndianMachine)
{
    EXPECT_TRUE(isBig());
    ISignalConfig signal1 = {"Sig1", 3, 6, ByteOrderEnum::mostSignificantByteFirst, ISignalTypeEnum::primitive};
    ISignalConfig signal2 = {"Sig2", 10, 6, ByteOrderEnum::mostSignificantByteFirst, ISignalTypeEnum::primitive};
    ISignalConfig signal3 = {"Sig3", 16, 3, ByteOrderEnum::mostSignificantByteLast, ISignalTypeEnum::primitive};
    std::vector<uint8_t> iSignalDataRecv1 = {0};
    std::vector<uint8_t> iSignalDataRecv2 = {0};
    std::vector<uint8_t> iSignalDataRecv3 = {0};

    // Expected PDU = 10101010 10101101 01001111
    std::vector<uint8_t> expectedPdu = {0xAA, 0xAD, 0x4F};

    // PDU payload
    std::vector<uint8_t> payload      = {0xAA, 0xAA, 0xAA};
    std::vector<uint8_t> iSignalData1 = {0x2A};
    std::vector<uint8_t> iSignalData2 = {0x2A};
    std::vector<uint8_t> iSignalData3 = {0x07};

    std::vector<uint8_t> iSignalDataExpected1 = iSignalData1;
    std::vector<uint8_t> iSignalDataExpected2 = iSignalData2;
    std::vector<uint8_t> iSignalDataExpected3 = iSignalData3;

    EXPECT_TRUE(putISignalDataToPdu(payload.data(), iSignalData1, signal1));
    EXPECT_TRUE(putISignalDataToPdu(payload.data(), iSignalData2, signal2));
    EXPECT_TRUE(putISignalDataToPdu(payload.data(), iSignalData3, signal3));

    checkPDU(payload, expectedPdu);

    EXPECT_TRUE(getISignalDataFromPdu(payload.data(), iSignalDataRecv1, signal1));
    EXPECT_TRUE(getISignalDataFromPdu(payload.data(), iSignalDataRecv2, signal2));
    EXPECT_TRUE(getISignalDataFromPdu(payload.data(), iSignalDataRecv3, signal3));

    EXPECT_EQ(iSignalDataExpected1, iSignalDataRecv1);
    EXPECT_EQ(iSignalDataExpected2, iSignalDataRecv2);
    EXPECT_EQ(iSignalDataExpected3, iSignalDataRecv3);
}
} // namespace testing
} // namespace s2s
} // namespace com
