//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// @copyright (c) 2021-2024 Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

#include "s2s/s2s_translation.hpp"

#include "s2s/s2s_utils.hpp"
#include "utils/Logger.hpp"
#include "utils/array_ref.hpp"

#include <algorithm>

namespace com
{
namespace s2s
{
/**
 * @brief Function that retrieves signal content from PDU(Byte order of the signal is BigEndian)
 * @param chunkPayload PDU content
 * @param ISignalData Buffer where the signal content will be placed
 * @param signalConfig Signal Information that should be used on the PDU content
 * @return void
 */
static void getISignalDataMostSignificantByteFirst(const uint8_t* chunkPayload,
                                                   com::utils::array_ref<uint8_t> ISignalData,
                                                   const ISignalConfig& signalConfig);

/**
 * @brief Function that retrieves signal content from PDU(Byte order of the signal is LittleEndian)
 * @param chunkPayload PDU content
 * @param ISignalData Buffer where the signal content will be placed
 * @param signalConfig Signal Information that should be used on the PDU content
 * @return void
 */
static void getISignalDataMostSignificantByteLast(const uint8_t* chunkPayload,
                                                  com::utils::array_ref<uint8_t> ISignalData,
                                                  const ISignalConfig& signalConfig);

/**
 * @brief Function that inserts signal content into PDU. The content will be inserted into PDU based on the endianness
 * of the machine.
 * @param chunkPayload PDU content
 * @param iSignalData Signal data that will be inserted
 * @param signalConfig Signal Information used to insert to signal content
 * @return TRUE if signal content was inserted with success
 */
static bool putISignalData(uint8_t* chunkPayload,
                           com::utils::array_ref<uint8_t> iSignalData,
                           const ISignalConfig& signalConfig);

/**
 * @brief Perform a left shift with shiftCount bits to the array in LSB order with fill byte as input
 * @param array Reference to the bytes to be shifted
 * @param shiftCount Number of bits to shift
 * @param fill Initial byte from where the first bits to be shifted come from
 * @return The remaining bits from the last byte from the array that was shifted
 */
static uint8_t leftShiftLittleEndianArray(com::utils::array_ref<uint8_t> array, uint8_t shiftCount, uint8_t fill);

/**
 * @brief Perform a left shift with shiftCount bits to the array in MSB order with fill byte as input
 * @param array Reference to the bytes to be shifted
 * @param shiftCount Number of bits to shift
 * @param fill Initial byte from where the first bits to be shifted come from
 * @return The remaining bits from the last byte from the array that was shifted
 */
static uint8_t leftShiftBigEndianArray(com::utils::array_ref<uint8_t> array, uint8_t shiftCount, uint8_t fill);

/**
 * @brief Perform a right shift with shiftCount bits to the array in LSB order with fill byte as input
 * @param array Reference to the bytes to be shifted
 * @param shiftCount Number of bits to shift
 * @param fill Initial byte from where the first bits to be shifted come from
 */
static void rightShiftLittleEndianArray(com::utils::array_ref<uint8_t> array, uint8_t shiftCount, uint8_t fill);

/**
 * @brief Perform a right shift with shiftCount bits to the array in MSB order with fill byte as input
 * @param array Reference to the bytes to be shifted
 * @param shiftCount Number of bits to shift
 * @param fill Initial byte from where the first bits to be shifted come from
 */
static void rightShiftBigEndianArray(com::utils::array_ref<uint8_t> array, uint8_t shiftCount, uint8_t fill);

size_t getByteSignalSize(const ISignalConfig& signalConfig)
{
    // Size of the signal in byte. Because the length of the signal is in bit, it needs to be converted.
    // And perhaps the length is not divisible by 8, the remainder needs one byte.
    return (static_cast<std::size_t>(signalConfig.length) + 7U) / 8U;
}

bool getISignalDataFromPdu(const uint8_t* chunkPayload,
                           std::vector<uint8_t>& ISignalData,
                           const ISignalConfig& signalConfig)
{
    bool ret{true};

    utils::Logger::GetInstance().LogDebug() << "PDU unpacking: " << signalConfig;

    // check the byte order of the signal in the pdu
    switch (signalConfig.packingByteOrder)
    {
    // the case of that the byte order of signal in pdu is big endian
    case COMCLIENTFlatBuffer::ByteOrderEnum::MostSignificantByteFirst:
    {
        getISignalDataMostSignificantByteFirst(chunkPayload, {ISignalData.data(), ISignalData.size()}, signalConfig);
    }

    break;
        // the case of that the byte order of signal in pdu is little endian or opaque
    case COMCLIENTFlatBuffer::ByteOrderEnum::MostSignificantByteLast:
    case COMCLIENTFlatBuffer::ByteOrderEnum::Opaque:
    {
        getISignalDataMostSignificantByteLast(chunkPayload, {ISignalData.data(), ISignalData.size()}, signalConfig);
    }
    break;
    default:
        // endian is not  matching
        utils::Logger::GetInstance().LogError()
            << "Unknown packing order " << static_cast<int>(signalConfig.packingByteOrder);
        ret = false;
        break;
    }
    return ret;
}

static void getISignalDataMostSignificantByteFirst(const uint8_t chunkPayload[],
                                                   com::utils::array_ref<uint8_t> ISignalData,
                                                   const ISignalConfig& signalConfig)
{
    size_t iSignalDataSize{getByteSignalSize(signalConfig)};

    // Calculate the shift count.
    // It is the remainder difference between the start position and length.They are both divided by 8.
    // Because length is from 1, start position is from 0, it need to deal with the difference.
    // Plus 8 if negative.
    uint8_t shiftCount = static_cast<uint8_t>(((signalConfig.startPosition % 8U) + 8U - (signalConfig.length % 8U) + 1U)
                                              % 8U);

    uint32_t threshold{signalConfig.startPosition % 8U + 1U};
    if ((signalConfig.length > (UINT32_MAX - static_cast<uint32_t>(shiftCount)))
        || ((signalConfig.length + shiftCount) < threshold))
    {
        utils::Logger::GetInstance().LogError()
            << "Variable will be overflow. [signalConfig.length:" << signalConfig.length
            << "], [shiftCount:" << static_cast<uint32_t>(shiftCount)
            << "], [signalConfig.startPosition:" << signalConfig.startPosition << "]";
        return;
    }

    // Calculate the postion of the least significant byte.
    // The sum of length and shift count is the total length involved.
    // If you exclude the starting portion from the length, you have the remaining bytes.
    // The byte of start positon is the base byte position.
    // Because length is from 1, start position is from 0, it need to deal with the difference.
    uint32_t lsbPos = (signalConfig.startPosition / 8U)
                      + ((signalConfig.length + shiftCount - signalConfig.startPosition % 8U - 1U) / 8U);

    // the case of that local memory byte order is big endian
    if (isBig())
    {
        // clang-format off
        // coverity[autosar_cpp14_a4_7_1_violation] This decrement does not overflow because lsb position is bigger than signal data size.
        for (size_t i = iSignalDataSize, j = lsbPos; i > 0U; j--)
        // clang-format on
        {
            i--;
            ISignalData[i] = chunkPayload[j];
        }
        // shift right
        if (shiftCount > 0U)
        {
            // calculate the size of the update pdu in byte
            uint32_t updatePduSize{(signalConfig.length + shiftCount + 7U) / 8U};
            // clang-format off
            // coverity[autosar_cpp14_a4_7_1_violation] This decrement does not overflow because lsb position is bigger than updated pdu size.
            rightShiftBigEndianArray(ISignalData, shiftCount, chunkPayload[lsbPos - updatePduSize + 1U]);
            // clang-format on
        }
        // When the length is not divisible by 8, there is dirty data in the last byte, so it need to clear.
        if (signalConfig.length % 8U != 0U)
            ISignalData[0U] = static_cast<uint8_t>((~(0xFFu << (signalConfig.length % 8U))) & ISignalData[0U]);
    }
    // the case of that local memory byte order is little endian
    else
    {
        // copy from PduData to iSignalData
        // clang-format off
        // coverity[autosar_cpp14_a4_7_1_violation] This decrement does not overflow because lsb position is bigger than signal data size.
        for (size_t i = 0U, j = lsbPos; i < iSignalDataSize; i++, j--)
        // clang-format on
        {
            ISignalData[i] = chunkPayload[j];
        }
        // shift right
        if (shiftCount > 0U)
        {
            // calculate the size of the update pdu in byte
            uint32_t updatePduSize{(signalConfig.length + shiftCount + 7U) / 8U};
            // clang-format off
            // coverity[autosar_cpp14_a4_7_1_violation] This decrement does not overflow because lsb position is bigger than updated pdu size.
            rightShiftLittleEndianArray(ISignalData, shiftCount, chunkPayload[lsbPos - updatePduSize + 1U]);
            // clang-format on
        }
        // When the length is not divisible by 8, there is dirty data in the last byte, so it need to clear.
        if (signalConfig.length % 8U != 0U)
            ISignalData[iSignalDataSize - 1U] = static_cast<uint8_t>((~(0xFFu << (signalConfig.length % 8U)))
                                                                     & ISignalData[iSignalDataSize - 1U]);
    }
}

static void getISignalDataMostSignificantByteLast(const uint8_t chunkPayload[],
                                                  com::utils::array_ref<uint8_t> iSignalData,
                                                  const ISignalConfig& signalConfig)
{
    size_t iSignalDataSize{getByteSignalSize(signalConfig)};

    // Calculate the shift count.
    // It is the remainder of the start position divided by 8.
    // for opaque shiftCount will always be zero
    uint8_t shiftCount{static_cast<uint8_t>(signalConfig.startPosition % 8U)};

    // Calculate the least significant byte.
    // It is the byte of the start position.
    uint32_t lsbPos{signalConfig.startPosition / 8U};
    // the case of that local memory byte order is big endian
    if (isBig() && (signalConfig.iSignalType != COMCLIENTFlatBuffer::ISignalTypeEnum::Array))
    {
        // copy from PduData to iSignalData
        // coverity[autosar_cpp14_a4_7_1_violation] This increment does not overflow because both values are divided.
        for (size_t i = iSignalDataSize, j = lsbPos; i > 0U; j++)
        {
            i--;
            iSignalData[i] = chunkPayload[j];
        }
        // shift right
        if (shiftCount > 0U)
        {
            // calculate the size of the update pdu in byte
            uint32_t updatePduSize{
                static_cast<std::uint32_t>((static_cast<std::size_t>(signalConfig.length) + shiftCount + 7U) / 8U)};
            // coverity[autosar_cpp14_a4_7_1_violation] This increment does not overflow because both values are divided.
            rightShiftBigEndianArray(iSignalData, shiftCount, chunkPayload[lsbPos + updatePduSize - 1U]);
        }
        // When the length is not divisible by 8, there is dirty data in the last byte, so it need to clear.
        if (signalConfig.length % 8U != 0U)
            iSignalData[0U] = static_cast<uint8_t>((~(0xFFu << (signalConfig.length % 8U))) & iSignalData[0U]);
    }
    // the case of thant local memory byte order is little endian
    else
    {
        // copy from iPduData to iSignalData
        // coverity[autosar_cpp14_a4_7_1_violation] This increment does not overflow because both values are divided.
        for (size_t i = 0U, j = lsbPos; i < iSignalDataSize; i++, j++)
        {
            iSignalData[i] = chunkPayload[j];
        }

        // shift right
        if (shiftCount > 0U)
        {
            // calculate the size of the update pdu in byte
            uint32_t updatePduSize{
                static_cast<std::uint32_t>((static_cast<std::size_t>(signalConfig.length) + shiftCount + 7U) / 8U)};
            // coverity[autosar_cpp14_a4_7_1_violation] This increment does not overflow because both values are divided.
            rightShiftLittleEndianArray(iSignalData, shiftCount, chunkPayload[lsbPos + updatePduSize - 1U]);
        }
        // When the length is not divisible by 8, there is dirty data in the last byte, so it need to clear.
        if (signalConfig.length % 8U != 0U)
            iSignalData[iSignalDataSize - 1U] = static_cast<uint8_t>(~(0xFFu << (signalConfig.length % 8U)))
                                                & iSignalData[iSignalDataSize - 1U];
    }
}

bool putISignalDataToPdu(uint8_t* chunkPayload, std::vector<uint8_t>& iSignalData, const ISignalConfig& signalConfig)
{
    bool ret{true};

    size_t iSignalDataSize{getByteSignalSize(signalConfig)};

    utils::Logger::GetInstance().LogDebug() << "PDU packing: " << signalConfig;

    com::utils::array_ref<uint8_t> signalDataRef{iSignalData.data(), iSignalData.size()};

    // shrink iSignalData to what is required for signal configuration; iSignalData is in machine byte order
    if (signalDataRef.size() > iSignalDataSize)
    {
        if (isBig() && (signalConfig.iSignalType != COMCLIENTFlatBuffer::ISignalTypeEnum::Array))
        {
            com::utils::array_ref<uint8_t> newSignalDataRef{&signalDataRef[signalDataRef.size() - iSignalDataSize],
                                                            iSignalDataSize};
            signalDataRef = newSignalDataRef;
        }
        else
        {
            com::utils::array_ref<uint8_t> newSignalDataRef{signalDataRef.begin(), iSignalDataSize};
            signalDataRef = newSignalDataRef;
        }
    }

    // reverse bytes if not the same as the machine (convert to machine byte order)
    if (((signalConfig.packingByteOrder != COMCLIENTFlatBuffer::ByteOrderEnum::MostSignificantByteFirst) && isBig()
         && (signalConfig.iSignalType != COMCLIENTFlatBuffer::ISignalTypeEnum::Array))
        || ((signalConfig.packingByteOrder == COMCLIENTFlatBuffer::ByteOrderEnum::MostSignificantByteFirst) && !isBig()))
    {
        std::reverse(signalDataRef.begin(), signalDataRef.end());
    }

    ret = putISignalData(chunkPayload, signalDataRef, signalConfig);

    return ret;
}

static bool putISignalData(uint8_t chunkPayload[],
                           com::utils::array_ref<uint8_t> iSignalData,
                           const ISignalConfig& signalConfig)
{
    bool ret{true};
    uint8_t shiftRemain{0U}; // the remain of shift
    uint32_t lsbPos{0U}; // position of the least significant byte of the signal data in the PDU in byte
    size_t iSignalDataSize{getByteSignalSize(signalConfig)};

    // check the byte order of the signal in the pdu
    switch (signalConfig.packingByteOrder)
    {
    // the case of that the byte order of signal in pdu is big endian
    case COMCLIENTFlatBuffer::ByteOrderEnum::MostSignificantByteFirst:
    {
        // calculate Dataposition
        uint8_t shiftCount{
            static_cast<uint8_t>(((signalConfig.startPosition % 8U) + 8U - (signalConfig.length % 8U) + 1U) % 8U)};

        uint32_t tmpPos{
            static_cast<std::uint32_t>((static_cast<std::size_t>(signalConfig.startPosition)
                                        + (8U - (static_cast<std::size_t>(signalConfig.startPosition) % 8U + 1U))
                                        + static_cast<std::size_t>(signalConfig.length) + shiftCount)
                                       / 8U)};
        uint32_t threshold{0U};
        if (tmpPos == threshold)
        {
            utils::Logger::GetInstance().LogError()
                << "Variable will be overflow. [signalConfig.length:" << signalConfig.length
                << "], [signalConfig.startPosition:" << signalConfig.startPosition << "], [shiftCount:" << shiftCount
                << "]";
            ret = false;
            break;
        }

        lsbPos = tmpPos - 1U;
        // bit shift processing according to packingByteOrder
        if (shiftCount > 0U)
        {
            shiftRemain = leftShiftBigEndianArray(iSignalData, shiftCount, chunkPayload[lsbPos]);
        }
        // calculate the size of the update pdu in byte
        uint32_t updatePduSize{
            static_cast<std::uint32_t>((static_cast<std::size_t>(signalConfig.length) + shiftCount + 7U) / 8U)};
        // merge the end byte
        if (updatePduSize > iSignalDataSize)
        {
            // merge remain data and save to pdu

            // get the position of the remaining data
            uint8_t remainDataRange = static_cast<uint8_t>((shiftCount + static_cast<std::size_t>(signalConfig.length))
                                                           % 8U);

            // clear pdu range
            // clang-format off
            // coverity[autosar_cpp14_a4_7_1_violation] This decrement does not overflow because lsb position is bigger than updated pdu size.
            chunkPayload[lsbPos + 1U - updatePduSize] &= static_cast<uint8_t>(0xFFu << remainDataRange);
            // clang-format on

            // merge remain data in pdu
            // clang-format off
            // coverity[autosar_cpp14_a4_7_1_violation] This decrement does not overflow because lsb position is bigger than updated pdu size.
            chunkPayload[lsbPos + 1U - updatePduSize] |= static_cast<uint8_t>(shiftRemain
                                                                              & (0xFFu >> (8U - remainDataRange % 8U)));
            // clang-format on
        }
        else
        {
            uint8_t signalOfsset = static_cast<uint8_t>(
                (8U - (shiftCount + static_cast<std::size_t>(signalConfig.length)) % 8U) % 8U);

            // check to see if the signal and the pdu are byte-alligned ( signalOffset = 0U )
            if (signalOfsset > 0U)
            {
                // clear dirty data
                iSignalData[0U] &= static_cast<uint8_t>(0xFFu >> signalOfsset);

                // clear pdu range
                // clang-format off
                // coverity[autosar_cpp14_a4_7_1_violation] This decrement does not overflow because lsb position is bigger than updated pdu size.
                chunkPayload[lsbPos - updatePduSize + 1U] &= static_cast<uint8_t>(0xFFu << (8U - signalOfsset));
                // clang-format on

                // merge pdu data
                // clang-format off
                iSignalData[0U] |= static_cast<uint8_t>(
                    ~((0xFFu << shiftCount) & (0xFFu >> signalOfsset))
                    // coverity[autosar_cpp14_a4_7_1_violation] This decrement does not overflow because lsb position is bigger than updated pdu size.
                    & chunkPayload[lsbPos - updatePduSize + 1U]);
                // clang-format on
            }
        }
        // save to chunkPayload
        // clang-format off
        // coverity[autosar_cpp14_a4_7_1_violation] This decrement does not overflow because lsb position is bigger than signal data size.
        for (size_t n = iSignalDataSize, j = lsbPos; n > 0U; j--)
        // clang-format on
        {
            n--;
            chunkPayload[j] = iSignalData[n];
        }

        break;
    }
        // the case of that the byte order of signal in pdu is little endian
    case COMCLIENTFlatBuffer::ByteOrderEnum::MostSignificantByteLast:
    {
        // calculate DataPosition
        uint8_t shiftCount{static_cast<uint8_t>(signalConfig.startPosition % 8U)};
        lsbPos = signalConfig.startPosition / 8U;

        // calculate the size of the update pdu in byte
        uint32_t updatePduSize{
            static_cast<std::uint32_t>((static_cast<std::size_t>(signalConfig.length) + shiftCount + 7U) / 8U)};
        // bit shift processing according to packingByteOrder
        if (shiftCount > 0U)
        {
            shiftRemain = leftShiftLittleEndianArray(iSignalData, shiftCount, chunkPayload[lsbPos]);
        }

        // merge the end byte
        if (updatePduSize > iSignalDataSize)
        {
            // merge remain data and save to pdu

            // get the position of the remaining data
            uint8_t remainDataRange = static_cast<uint8_t>((shiftCount + static_cast<std::size_t>(signalConfig.length))
                                                           % 8U);

            // clear pdu range
            chunkPayload[lsbPos + updatePduSize - 1U] &= static_cast<uint8_t>(0xFFu << remainDataRange);

            // merge remain data in pdu
            chunkPayload[lsbPos + updatePduSize - 1U] |= static_cast<uint8_t>(shiftRemain
                                                                              & (0xFFu >> (8U - remainDataRange % 8U)));
        }
        else
        {
            uint32_t signalOffset = static_cast<std::uint32_t>(
                (8U - (shiftCount + static_cast<std::size_t>(signalConfig.length)) % 8U) % 8U);

            // check to see if the signal and the pdu are byte-alligned ( signalOffset = 0U )
            if (signalOffset > 0U)
            {
                // clear dirty data
                iSignalData[iSignalDataSize - 1U] &= static_cast<uint8_t>(0xFFu >> signalOffset);

                // clear pdu range
                // coverity[autosar_cpp14_a4_7_1_violation] This increment does not overflow because both values are divided.
                chunkPayload[lsbPos + updatePduSize - 1U] &= static_cast<uint8_t>(0xFFu << (8U - signalOffset));

                // merge end pdu data
                // clang-format off
                iSignalData[iSignalDataSize - 1U] |= static_cast<uint8_t>(
                    ~((0xFFu << shiftCount) & (0xFFu >> ((8U - (shiftCount + static_cast<std::size_t>(signalConfig.length)) % 8U) % 8U)))
                    // coverity[autosar_cpp14_a4_7_1_violation] This increment does not overflow because both values are divided.
                    & chunkPayload[lsbPos + updatePduSize - 1U]);
                // clang-format on
            }
        }
        // save to chunkPayload
        // coverity[autosar_cpp14_a4_7_1_violation] This increment does not overflow because both values are divided.
        for (size_t n = 0U, j = lsbPos; n < iSignalDataSize; n++, j++)
        {
            chunkPayload[j] = iSignalData[n];
        }
        break;
    }
        // the case of that the byte order of signal in pdu is opaque
    case COMCLIENTFlatBuffer::ByteOrderEnum::Opaque:
    {
        // calculate DataPosition
        lsbPos = signalConfig.startPosition / 8U;
        // bit shift processing according to packingByteOrder, store in chunkPayload
        // coverity[autosar_cpp14_a4_7_1_violation] This increment does not overflow because both values are divided.
        for (size_t n = 0U, j = lsbPos; n < iSignalDataSize; n++, j++)
        {
            chunkPayload[j] = iSignalData[n];
        }
        break;
    }
    default:
    {
        // endian is not  matching
        utils::Logger::GetInstance().LogError()
            << "Unknown packing order " << static_cast<int>(signalConfig.packingByteOrder);
        ret = false;
        break;
    }
    }
    return ret;
}

uint8_t leftShiftLittleEndianArray(com::utils::array_ref<uint8_t> array, uint8_t shiftCount, uint8_t fill)
{
    uint32_t threshold{8U};
    if (shiftCount > threshold)
    {
        utils::Logger::GetInstance().LogError()
            << "Variable will be overflow. [shiftCount:" << static_cast<uint32_t>(shiftCount) << "]";
        return 0U;
    }
    uint8_t bitsRightOld = (fill & static_cast<uint8_t>(0xFFu >> (8U - shiftCount)));
    uint8_t bitsRightNew{0U};
    size_t size{array.size()};

    for (size_t i = 0U; i < size; i++)
    {
        bitsRightNew = static_cast<uint8_t>(array[i] >> (8U - shiftCount));
        array[i]     = static_cast<uint8_t>(array[i] << shiftCount) | bitsRightOld;
        bitsRightOld = bitsRightNew;
    }
    return bitsRightNew;
}

uint8_t leftShiftBigEndianArray(com::utils::array_ref<uint8_t> array, uint8_t shiftCount, uint8_t fill)
{
    uint32_t threshold{8U};
    if (shiftCount > threshold)
    {
        utils::Logger::GetInstance().LogError()
            << "Variable will be overflow. [shiftCount:" << static_cast<uint32_t>(shiftCount) << "]";
        return 0U;
    }
    uint8_t bitsRightOld = (fill & static_cast<uint8_t>(0xFFu >> (8U - shiftCount)));
    uint8_t bitsRightNew{0U};

    for (size_t i = array.size(); i > 0U;)
    {
        i--;
        bitsRightNew = static_cast<uint8_t>(array[i] >> (8U - shiftCount));
        array[i]     = static_cast<uint8_t>(array[i] << shiftCount) | bitsRightOld;
        bitsRightOld = bitsRightNew;
    }
    return bitsRightNew;
}

void rightShiftLittleEndianArray(com::utils::array_ref<uint8_t> array, uint8_t shiftCount, uint8_t fill)
{
    uint32_t threshold{8U};
    if (shiftCount > threshold)
    {
        utils::Logger::GetInstance().LogError()
            << "Variable will be overflow. [shiftCount:" << static_cast<uint32_t>(shiftCount) << "]";
        return;
    }
    uint8_t bitsLeftOld{static_cast<uint8_t>(fill << (8U - shiftCount))};
    for (size_t i = array.size(); i > 0U;)
    {
        i--;
        uint8_t bitsLeftNew{static_cast<uint8_t>(array[i] << (8U - shiftCount))};
        array[i]    = static_cast<uint8_t>(array[i] >> shiftCount) | bitsLeftOld;
        bitsLeftOld = bitsLeftNew;
    }
}

void rightShiftBigEndianArray(com::utils::array_ref<uint8_t> array, uint8_t shiftCount, uint8_t fill)
{
    uint32_t threshold{8U};
    if (shiftCount > threshold)
    {
        utils::Logger::GetInstance().LogError()
            << "Variable will be overflow. [shiftCount:" << static_cast<uint32_t>(shiftCount) << "]";
        return;
    }
    uint8_t bitsLeftOld{static_cast<uint8_t>(fill << (8U - shiftCount))};
    size_t size{array.size()};
    for (size_t i = 0U; i < size; i++)
    {
        uint8_t bitsLeftNew{static_cast<uint8_t>(array[i] << (8U - shiftCount))};
        array[i]    = static_cast<uint8_t>(array[i] >> shiftCount) | bitsLeftOld;
        bitsLeftOld = bitsLeftNew;
    }
}

} // namespace s2s
} // namespace com
