#include "s2s/s2s_translation.hpp"

#include "s2s/logger/s2s_log.hpp"
#include "s2s/s2s_utils.hpp"

#include <algorithm>

namespace com
{
namespace s2s
{
/**
 * @brief Perform a left shift with shiftCount bits to the array in LSB order with fill byte as input
 * @param array Vector storing the bytes to be shifted
 * @param shiftCount Number of bits to shift
 * @param fill Initial byte from where the first bits to be shifted come from
 * @return The remaining bits from the last byte from the array that was shifted
 */
static uint8_t leftShiftLittleEndianArray(std::vector<uint8_t>& array, uint8_t shiftCount, uint8_t fill);

/**
 * @brief Perform a left shift with shiftCount bits to the array in MSB order with fill byte as input
 * @param array Vector storing the bytes to be shifted
 * @param shiftCount Number of bits to shift
 * @param fill Initial byte from where the first bits to be shifted come from
 * @return The remaining bits from the last byte from the array that was shifted
 */
static uint8_t leftShiftBigEndianArray(std::vector<uint8_t>& array, uint8_t shiftCount, uint8_t fill);

/**
 * @brief Perform a right shift with shiftCount bits to the array in LSB order with fill byte as input
 * @param array Vector storing the bytes to be shifted
 * @param shiftCount Number of bits to shift
 * @param fill Initial byte from where the first bits to be shifted come from
 * @return The remaining bits from the last byte from the array that was shifted
 */
static uint8_t rightShiftLittleEndianArray(std::vector<uint8_t>& array, uint8_t shiftCount, uint8_t fill);

/**
 * @brief Perform a right shift with shiftCount bits to the array in MSB order with fill byte as input
 * @param array Vector storing the bytes to be shifted
 * @param shiftCount Number of bits to shift
 * @param fill Initial byte from where the first bits to be shifted come from
 * @return The remaining bits from the last byte from the array that was shifted
 */
static uint8_t rightShiftBigEndianArray(std::vector<uint8_t>& array, uint8_t shiftCount, uint8_t fill);

bool getISignalDataFromPdu(const uint8_t* chunkPayload,
                           std::vector<uint8_t>& ISignalData,
                           const ISignalConfig& signalConfig)
{
    bool ret           = true;
    uint8_t shiftCount = 0U; // count of the shift
    uint32_t lsbPos    = 0U; // position of the least significant byte of the signal data in the PDU in byte
    uint32_t iSignalDataSize
        = (signalConfig.length + 7U)
          / 8U; // size of the signal in byte. Becuase the length of the signal is in bit ,it need to convert. And
    // perhaps the length is not divisible by 8, the remainder need one byte.
    uint32_t updatePduSize = 0U; // size of the update pdu in byte

    Logger::GetInstance().LogDebug() << "PDU unpacking: " << signalConfig;

    // prepare the buffer for the signal
    ISignalData.resize(iSignalDataSize);

    // check the byte order of the signal in the pdu
    switch (signalConfig.packingByteOrder)
    {
    // the case of that the byte order of signal in pdu is big endian
    case mostSignificantByteFirst:
    {
        // Calculate the shift count.
        // It is the remainder difference between the start position and length.They are both divided by 8.
        // Because length is from 1, start position is from 0, it need to deal with the difference.
        // Plus 8 if negative.
        shiftCount = static_cast<uint8_t>(((signalConfig.startPosition % 8U) + 8U - (signalConfig.length % 8U) + 1U)
                                          % 8U);

        // Calculate the postion of the least significant byte.
        // The sum of length and shift count is the total length involved.
        // If you exclude the starting portion from the length, you have the remaining bytes.
        // The byte of start positon is the base byte position.
        // Because length is from 1, start position is from 0, it need to deal with the difference.
        lsbPos = (signalConfig.startPosition / 8U)
                 + ((signalConfig.length + shiftCount - signalConfig.startPosition % 8U - 1U) / 8U);

        // the case of that local memory byte order is big endian
        if (isBig())
        {
            for (uint32_t i = iSignalDataSize, j = lsbPos; i > 0U; j--)
            {
                i--;
                ISignalData[i] = chunkPayload[j];
            }
            // shift right
            if (shiftCount > 0U)
            {
                // calculate the size of the update pdu in byte
                updatePduSize = (signalConfig.length + shiftCount + 7U) / 8U;
                rightShiftBigEndianArray(ISignalData, shiftCount, chunkPayload[lsbPos - updatePduSize + 1U]);
            }
            // When the length is not divisible by 8, there is dirty data in the last byte, so it need to clear.
            if (signalConfig.length % 8U != 0U)
                ISignalData[0U] = static_cast<uint8_t>((~(0xFFu << (signalConfig.length % 8U))) & ISignalData[0U]);
        }
        // the case of that local memory byte order is little endian
        else
        {
            // copy from PduData to iSignalData
            for (size_t i = 0U, j = lsbPos; i < iSignalDataSize; i++, j--)
            {
                ISignalData[i] = chunkPayload[j];
            }
            // shift right
            if (shiftCount > 0U)
            {
                // calculate the size of the update pdu in byte
                updatePduSize = (signalConfig.length + shiftCount + 7U) / 8U;
                rightShiftLittleEndianArray(ISignalData, shiftCount, chunkPayload[lsbPos - updatePduSize + 1U]);
            }
            // When the length is not divisible by 8, there is dirty data in the last byte, so it need to clear.
            if (signalConfig.length % 8U != 0U)
                ISignalData[iSignalDataSize - 1U] = static_cast<uint8_t>((~(0xFFu << (signalConfig.length % 8U)))
                                                                         & ISignalData[iSignalDataSize - 1U]);
        }
    }

    break;
        // the case of that the byte order of signal in pdu is little endian or opaque
    case mostSignificantByteLast:
    case opaque:
    {
        // Calculate the shift count.
        // It is the remainder of the start position divided by 8.
        // for opaque shiftCount will always be zero
        shiftCount = static_cast<uint8_t>(signalConfig.startPosition % 8U);

        // Calculate the least significant byte.
        // It is the byte of the start position.
        lsbPos = signalConfig.startPosition / 8U;
        // the case of that local memory byte order is big endian
        if (isBig() && (signalConfig.iSignalType != ISignalTypeEnum::array))
        {
            // copy from PduData to iSignalData
            for (uint32_t i = iSignalDataSize, j = lsbPos; i > 0U; j++)
            {
                i--;
                ISignalData[i] = chunkPayload[j];
            }
            // shift right
            if (shiftCount > 0U)
            {
                // calculate the size of the update pdu in byte
                updatePduSize = (signalConfig.length + shiftCount + 7U) / 8U;
                rightShiftBigEndianArray(ISignalData, shiftCount, chunkPayload[lsbPos + updatePduSize - 1U]);
            }
            // When the length is not divisible by 8, there is dirty data in the last byte, so it need to clear.
            if (signalConfig.length % 8U != 0U)
                ISignalData[0U] = static_cast<uint8_t>((~(0xFFu << (signalConfig.length % 8U))) & ISignalData[0U]);
        }
        // the case of thant local memory byte order is little endian
        else
        {
            // copy from iPduData to iSignalData
            for (size_t i = 0U, j = lsbPos; i < iSignalDataSize; i++, j++)
            {
                ISignalData[i] = chunkPayload[j];
            }

            // shift right
            if (shiftCount > 0U)
            {
                // calculate the size of the update pdu in byte
                updatePduSize = (signalConfig.length + shiftCount + 7U) / 8U;
                rightShiftLittleEndianArray(ISignalData, shiftCount, chunkPayload[lsbPos + updatePduSize - 1U]);
            }
            // When the length is not divisible by 8, there is dirty data in the last byte, so it need to clear.
            if (signalConfig.length % 8U != 0U)
                ISignalData[iSignalDataSize - 1U] = static_cast<uint8_t>(~(0xFFu << (signalConfig.length % 8U)))
                                                    & ISignalData[iSignalDataSize - 1U];
        }
    }
    break;
    default:
        // endian is not  matching
        Logger::GetInstance().LogError() << "Unknown packing order " << signalConfig.packingByteOrder;
        ret = false;
        break;
    }
    return ret;
}

bool putISignalDataToPdu(uint8_t* chunkPayload, std::vector<uint8_t>& iSignalData, const ISignalConfig& signalConfig)
{
    bool ret               = true;
    uint8_t shiftRemain    = 0U; // the remain of shift
    uint32_t lsbPos        = 0U; // position of the least significant byte of the signal data in the PDU in byte
    uint8_t shiftCount     = 0U; // count of the shift
    uint32_t updatePduSize = 0U; // size of the update pdu in byte
    uint32_t iSignalDataSize
        = (signalConfig.length + 7U)
          / 8U; // size of the signal in byte. Becuase the length of the signal is in bit ,it need to convert. And
    // perhaps the length is not divisible by 8, the remainder need one byte.

    Logger::GetInstance().LogDebug() << "PDU packing: " << signalConfig;

    // shrink iSignalData to what is required for signal configuration; iSignalData is in machine byte order
    if (iSignalData.size() > iSignalDataSize)
    {
        if (isBig() && (signalConfig.iSignalType != ISignalTypeEnum::array))
        {
            iSignalData.erase(iSignalData.begin(), iSignalData.end() - static_cast<std::ptrdiff_t>(iSignalDataSize));
        }
        else
        {
            iSignalData.resize(iSignalDataSize);
        }
    }

    // reverse bytes if not the same as the machine (convert to machine byte order)
    if (((signalConfig.packingByteOrder != mostSignificantByteFirst) && isBig()
         && (signalConfig.iSignalType != ISignalTypeEnum::array))
        || ((signalConfig.packingByteOrder == mostSignificantByteFirst) && !isBig()))
    {
        std::reverse(iSignalData.begin(), iSignalData.end());
    }

    // check the byte order of the signal in the pdu
    switch (signalConfig.packingByteOrder)
    {
    // the case of that the byte order of signal in pdu is big endian
    case mostSignificantByteFirst:
        // calculate Dataposition
        shiftCount = static_cast<uint8_t>(((signalConfig.startPosition % 8U) + 8U - (signalConfig.length % 8U) + 1U)
                                          % 8U);
        lsbPos     = ((signalConfig.startPosition + (8U - (signalConfig.startPosition % 8U + 1U)) + signalConfig.length
                   + shiftCount)
                  / 8U)
                 - 1U;
        // bit shift processing according to packingByteOrder
        if (shiftCount > 0U)
        {
            shiftRemain = leftShiftBigEndianArray(iSignalData, shiftCount, chunkPayload[lsbPos]);
        }
        // calculate the size of the update pdu in byte
        updatePduSize = (signalConfig.length + shiftCount + 7U) / 8U;
        // merge the end byte
        if (updatePduSize > iSignalDataSize)
        {
            // merge remain data and save to pdu

            // get the position of the remaining data
            uint8_t remainDataRange = static_cast<uint8_t>((shiftCount + signalConfig.length) % 8U);

            // clear pdu range
            chunkPayload[lsbPos + 1U - updatePduSize] &= static_cast<uint8_t>(0xFFu << remainDataRange);

            // merge remain data in pdu
            chunkPayload[lsbPos + 1U - updatePduSize] |= static_cast<uint8_t>(shiftRemain
                                                                              & (0xFFu >> (8U - remainDataRange % 8U)));
        }
        else
        {
            uint8_t signalOfsset = static_cast<uint8_t>((8U - (shiftCount + signalConfig.length) % 8U) % 8U);

            // check to see if the signal and the pdu are byte-alligned ( signalOffset = 0U )
            if (signalOfsset > 0U)
            {
                // clear dirty data
                iSignalData[0U] &= static_cast<uint8_t>(0xFFu >> signalOfsset);

                // clear pdu range
                chunkPayload[lsbPos - updatePduSize + 1U] &= static_cast<uint8_t>(0xFFu << (8U - signalOfsset));

                // merge pdu data
                iSignalData[0U] |= static_cast<uint8_t>(~((0xFFu << shiftCount) & (0xFFu >> signalOfsset))
                                                        & chunkPayload[lsbPos - updatePduSize + 1U]);
            }
        }
        // save to chunkPayload
        for (uint32_t n = iSignalDataSize, j = lsbPos; n > 0U; j--)
        {
            n--;
            chunkPayload[j] = iSignalData[n];
        }

        break;

        // the case of that the byte order of signal in pdu is little endian
    case mostSignificantByteLast:
        // calculate DataPosition
        shiftCount = static_cast<uint8_t>(signalConfig.startPosition % 8U);
        lsbPos     = signalConfig.startPosition / 8U;
        // calculate the size of the update pdu in byte
        updatePduSize = (signalConfig.length + shiftCount + 7U) / 8U;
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
            uint8_t remainDataRange = static_cast<uint8_t>((shiftCount + signalConfig.length) % 8U);

            // clear pdu range
            chunkPayload[lsbPos + updatePduSize - 1U] &= static_cast<uint8_t>(0xFFu << remainDataRange);

            // merge remain data in pdu
            chunkPayload[lsbPos + updatePduSize - 1U] |= static_cast<uint8_t>(shiftRemain
                                                                              & (0xFFu >> (8U - remainDataRange % 8U)));
        }
        else
        {
            uint32_t signalOffset = (8U - (shiftCount + signalConfig.length) % 8U) % 8U;

            // check to see if the signal and the pdu are byte-alligned ( signalOffset = 0U )
            if (signalOffset > 0U)
            {
                // clear dirty data
                iSignalData[iSignalDataSize - 1U] &= static_cast<uint8_t>(0xFFu >> signalOffset);

                // clear pdu range
                chunkPayload[lsbPos + updatePduSize - 1U] &= static_cast<uint8_t>(0xFFu << (8U - signalOffset));

                // merge end pdu data
                iSignalData[iSignalDataSize - 1U] |= static_cast<uint8_t>(
                    ~((0xFFu << shiftCount) & (0xFFu >> ((8U - (shiftCount + signalConfig.length) % 8U) % 8U)))
                    & chunkPayload[lsbPos + updatePduSize - 1U]);
            }
        }
        // save to chunkPayload
        for (uint32_t n = 0U, j = lsbPos; n < iSignalDataSize; n++, j++)
        {
            chunkPayload[j] = iSignalData[n];
        }
        break;

        // the case of that the byte order of signal in pdu is opaque
    case opaque:
        // calculate DataPosition
        lsbPos = signalConfig.startPosition / 8U;
        // bit shift processing according to packingByteOrder, store in chunkPayload
        for (uint32_t n = 0U, j = lsbPos; n < iSignalDataSize; n++, j++)
        {
            chunkPayload[j] = iSignalData[n];
        }
        break;

    default:
        // endian is not  matching
        Logger::GetInstance().LogError() << "Unknown packing order " << signalConfig.packingByteOrder;
        ret = false;
        break;
    }
    return ret;
}

uint8_t leftShiftLittleEndianArray(std::vector<uint8_t>& array, uint8_t shiftCount, uint8_t fill)
{
    uint8_t bitsRightOld = (fill & static_cast<uint8_t>(0xFFu >> (8U - shiftCount)));
    uint8_t bitsRightNew = 0U;
    size_t size          = array.size();

    for (size_t i = 0U; i < size; i++)
    {
        bitsRightNew = static_cast<uint8_t>(array[i] >> (8U - shiftCount));
        array[i]     = static_cast<uint8_t>(array[i] << shiftCount) | bitsRightOld;
        bitsRightOld = bitsRightNew;
    }
    return bitsRightNew;
}

uint8_t leftShiftBigEndianArray(std::vector<uint8_t>& array, uint8_t shiftCount, uint8_t fill)
{
    uint8_t bitsRightOld = (fill & static_cast<uint8_t>(0xFFu >> (8U - shiftCount)));
    uint8_t bitsRightNew = 0U;

    for (size_t i = array.size(); i > 0U;)
    {
        i--;
        bitsRightNew = static_cast<uint8_t>(array[i] >> (8U - shiftCount));
        array[i]     = static_cast<uint8_t>(array[i] << shiftCount) | bitsRightOld;
        bitsRightOld = bitsRightNew;
    }
    return bitsRightNew;
}

uint8_t rightShiftLittleEndianArray(std::vector<uint8_t>& array, uint8_t shiftCount, uint8_t fill)
{
    uint8_t bitsLeftOld = static_cast<uint8_t>(fill << (8U - shiftCount));
    uint8_t bitsLeftNew = 0U;
    for (size_t i = array.size(); i > 0U;)
    {
        i--;
        bitsLeftNew = static_cast<uint8_t>(array[i] << (8U - shiftCount));
        array[i]    = static_cast<uint8_t>(array[i] >> shiftCount) | bitsLeftOld;
        bitsLeftOld = bitsLeftNew;
    }

    return bitsLeftNew;
}

uint8_t rightShiftBigEndianArray(std::vector<uint8_t>& array, uint8_t shiftCount, uint8_t fill)
{
    uint8_t bitsLeftOld = static_cast<uint8_t>(fill << (8U - shiftCount));
    uint8_t bitsLeftNew = 0U;
    size_t size         = array.size();
    for (uint32_t i = 0U; i < size; i++)
    {
        bitsLeftNew = static_cast<uint8_t>(array[i] << (8U - shiftCount));
        array[i]    = static_cast<uint8_t>(array[i] >> shiftCount) | bitsLeftOld;
        bitsLeftOld = bitsLeftNew;
    }
    return bitsLeftNew;
}

} // namespace s2s
} // namespace com
