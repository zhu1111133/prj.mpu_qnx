#include "DiagUtilities.h"
//#include <cstring>
#include <iomanip>
#include <sstream>
#include <vector>
#include <stdint.h>
/*PRQA S 2976 EOF #RB_DEVIATION_PJ-W3_qacpp_2976*/
namespace Diag
{

static constexpr char ASCII_SP = ' ';
static constexpr char ASCII_DEL = '~';
static constexpr uint32_t HEX_STR_LEN = 2;
static constexpr uint8_t BIT_0 = 1;
static constexpr uint8_t BIT_1 = BIT_0 << 1;
static constexpr uint8_t BIT_2 = BIT_1 << 1;
static constexpr uint8_t BIT_3 = BIT_2 << 1;
static constexpr uint8_t BIT_4 = BIT_3 << 1;
static constexpr uint8_t BIT_5 = BIT_4 << 1;
static constexpr uint8_t BIT_6 = BIT_5 << 1;
static constexpr uint8_t BIT_7 = BIT_6 << 1;
static constexpr uint8_t U8_MAX = 0xff;
static constexpr uint8_t U8_MIN = 0x00;
static constexpr uint32_t U32_BYTE_0 = 1;
static constexpr uint32_t U32_BYTE_1 = U32_BYTE_0 << 8;
static constexpr uint32_t U32_BYTE_2 = U32_BYTE_1 << 8;
static constexpr uint32_t U32_BYTE_3 = U32_BYTE_2 << 8;
static constexpr uint64_t U64_BYTE_0 = 1;
static constexpr uint64_t U64_BYTE_1 = U64_BYTE_0 << 8;
static constexpr uint64_t U64_BYTE_2 = U64_BYTE_1 << 8;
static constexpr uint64_t U64_BYTE_3 = U64_BYTE_2 << 8;
static constexpr uint64_t U64_BYTE_4 = U64_BYTE_3 << 8;
static constexpr uint64_t U64_BYTE_5 = U64_BYTE_4 << 8;
static constexpr uint64_t U64_BYTE_6 = U64_BYTE_5 << 8;
static constexpr uint64_t U64_BYTE_7 = U64_BYTE_6 << 8;

}   // end of namespace Diag

/**
*****************************************************************************************************************
* @brief       <b> check if string valid or not </b>
*
* @param[in]    const char*   : ptr
* @return       bool          : true/false
*
* @pre <pre-condition N/A>
* @post <post-condition N/A>
* @bug <N/A>
*****************************************************************************************************************
**/
bool Diag::isValidString(const char* ptr)
{
    if ((*ptr < ASCII_SP) || (*ptr > ASCII_DEL))
    {
        return false;
    }

    while ('\0' != *ptr)
    {
        ptr++;
        if ((*ptr < ASCII_SP) || (*ptr > ASCII_DEL))
        {
            return false;
        }
    }

    return true;
}

/**
*****************************************************************************************************************
* @brief       <b> check if string valid or not </b>
*
* @param[in]    const char*   : ptr
* @param[in]    const size_t  : size
* @return       bool          : true/false
*
* @pre <pre-condition N/A>
* @post <post-condition N/A>
* @bug <N/A>
*****************************************************************************************************************
**/
bool Diag::isValidString(const char* ptr, const size_t size)
{
    if ((*ptr == '\0') || (size == 0))
    {
        return false;
    }

    size_t index = 0;
    bool nought_flag = false;

    while (index < size)
    {
        if (*(ptr + index) == '\0') //PRQA S 3705 #RB_DEVIATION_PJ-W3_qacpp_3705
        {
            nought_flag = true;
        }
        else if ((*(ptr + index) < ASCII_SP) || (*(ptr + index) > ASCII_DEL)) //PRQA S 3705 #RB_DEVIATION_PJ-W3_qacpp_3705
        {
            return false;
        }
        else
        {
            if (nought_flag)
            {
                return false;
            }
        }

        index++;
    }

    return true;
}

/**
*****************************************************************************************************************
* @brief       <b> char array to hex string format </b>
*
* @param[in]   char const* f_pData            : source data to convert
* @param[in]   size_t f_DataLength            : source data size
* @param[in]   bool f_AddHexPrefix            : whether 0x is required or not
* @param[in]   size_t const maxLength         : max size to convert
*
* @return      Converted string
*
* @pre <pre-condition N/A>
* @post <post-condition N/A>
* @bug <N/A>
*****************************************************************************************************************
**/
std::string Diag::bin2hexstr(char const* f_pData, size_t f_DataLength, bool f_AddHexPrefix, size_t const maxLength)
{
    std::stringstream returnValue;

    if (f_AddHexPrefix)
    {
        returnValue << "0x";
    }

    returnValue << std::hex;
    for (size_t currentIndex{0U}; (currentIndex < f_DataLength) && (currentIndex < maxLength); ++currentIndex)
    {
        returnValue << " " << std::setw(HEX_STR_LEN) << std::setfill('0') << static_cast<int32_t>(f_pData[currentIndex]);
    }

    return returnValue.str();
}

/**
 * @brief byte vector to hex string
 *
 * Example:
 * {0x12, 0xab, 0x05} -> "12ab05"
 * {0x12, 0xab, 0x05} -> "0x12ab05" (hasPrefix == true)
 *
 * @param f_Data byte vector
 * @param f_AddHexPrefix Whether or not 0x prefix shall be used
 * @return resulting string
 */
std::string Diag::bin2hexstr(const std::vector<uint8_t>& f_Data, bool f_AddHexPrefix)
{
    std::stringstream returnValue;

    if (f_AddHexPrefix)
    {
        returnValue << "0x";
    }

    returnValue << std::hex;
    for (size_t currentIndex{0U}; currentIndex < f_Data.size(); ++currentIndex) //PRQA S 4687 #RB_DEVIATION_PJ-W3_qacpp_4687
    {
        returnValue << std::setw(HEX_STR_LEN) << std::setfill('0') << static_cast<int32_t>(f_Data[currentIndex]);
    }

    return returnValue.str();
}

/**
*****************************************************************************************************************
* @brief       <b> hexNibbleToBin </b>
* @details     convert ASCII character to uint8_t format
*
* @param[in]   char f_Character           : ASCII data ['0' ~ '9', 'A' ~ 'F']
* @param[out]  eDiaResult& f_ReturnValue  : flag to
*
*****************************************************************************************************************
**/
// static inline uint8_t Diag::hexNibbleToBin(char f_Character, bool& f_ReturnValue)
// {
//     static const int8_t VALUE_OF_CHAR_A = 10;
//     f_ReturnValue = true;
//     if ((f_Character >= '0') && (f_Character <= '9'))
//     {
//         return static_cast<uint8_t>(f_Character - '0');
//     }
//     else if ((f_Character >= 'a') && (f_Character <= 'f'))
//     {
//         return static_cast<uint8_t>(f_Character - 'a' + VALUE_OF_CHAR_A);   /*PRQA S 3137 ++*/
//     }
//     else if ((f_Character >= 'A') && (f_Character <= 'F'))
//     {
//         return static_cast<uint8_t>(f_Character - 'A' + VALUE_OF_CHAR_A);   /*PRQA S 3137 ++*/
//     }
//     else
//     {
//         f_ReturnValue = false;
//     }
//     return 0U;
// }

// /**
// *****************************************************************************************************************
// * @brief char string to byte array
// *
// * Example:
// * "12ab05" -> {0x12, 0xab, 0x05}
// *
// * @param[in]   const char* f_pHexString       : source char string to convert
// * @param[in]   size_t f_binLength             : destination array length
// *
// * @param[out]  uint8_t* f_pBin                : destination array
// *
// * @return      Convert result
// *****************************************************************************************************************
// **/
// bool hexstr2bin(const char* f_pHexString, uint8_t* f_pBin, size_t f_binLength)
// {
//     bool ret = true;
//     if (nullptr == f_pHexString)
//     {
//         return false;
//     }
//     const uint32_t lengthOfInputString{static_cast<uint32_t>(strlen(f_pHexString))};
//     if (0 != (lengthOfInputString % HEX_STR_LEN))
//     {
//         return false; //!< hex incorrect (not even letters)
//     }
//     if (lengthOfInputString > (f_binLength * HEX_STR_LEN))
//     {
//         return false; //!< hex incorrect (string too long)
//     }
//     for (size_t currentIndex{0U}; currentIndex < f_binLength; ++currentIndex)
//     {
//         // \todo Check if it was intended by the author that f_pHexString / f_pBin is incremented first before dereferencing
//         const uint8_t nibbleHigh{hexNibbleToBin(*(f_pHexString++), ret)};
//         if(!ret)
//         {
//             break;
//         }
//         const uint8_t nibbleLow{hexNibbleToBin(*(f_pHexString++), ret)};
//         if(!ret)
//         {
//             break;
//         }
//         *(f_pBin++) = static_cast<uint8_t>((nibbleHigh * BIT_4) | nibbleLow);
//     }
//     return ret;
// }

// /**
// *****************************************************************************************************************
// * @brief char string to vector byte array
// *
// * Example:
// * "12ab05" -> {0x12, 0xab, 0x05}
// *
// * @param[in]   const char* f_pHexString             : source char string to convert
// *
// * @param[out]  std::vector<uint8_t>& f_BinVector    : destination array
// *
// * @return      Convert result
// *****************************************************************************************************************
// **/
// bool hexstr2bin(const char* f_pHexString, std::vector<uint8_t>& f_BinVector)
// {
//     bool ret = false;
//     if (nullptr == f_pHexString)
//     {
//         return false;
//     }
//     const uint32_t lengthOfInputString{static_cast<uint32_t>(strlen(f_pHexString))};
//     if (0 != (lengthOfInputString % HEX_STR_LEN))
//     {
//         return false; //!< hex incorrect (not even letters)
//     }
//     if (lengthOfInputString > 0)
//     {
//         f_BinVector.clear();
//     }
//     for (size_t currentIndex{0U}; currentIndex < (lengthOfInputString / HEX_STR_LEN); ++currentIndex)
//     {
//         // \todo Check if it was intended by the author that f_pHexString / f_pBin is incremented first before dereferencing
//         const uint8_t nibbleHigh{hexNibbleToBin(*(f_pHexString++), ret)};
//         if(!ret)
//         {
//             break;
//         }
//         const uint8_t nibbleLow{hexNibbleToBin(*(f_pHexString++), ret)};
//         if(!ret)
//         {
//             break;
//         }
//         f_BinVector.push_back(static_cast<uint8_t>((nibbleHigh * BIT_4) | nibbleLow));
//     }
//     return ret;
// }

/**
*****************************************************************************************************************
* @brief       <b> convertHexToASCII </b>
* @details     handle hex data to ASCII data
*
* @param[in]   uint8_t   : hex data [0x00 ~ 0x0F]
* @return      uint8_t   : ASCII data ['0' ~ '9', 'A' ~ 'F']
*
* @pre <pre-condition N/A>
* @post <post-condition N/A>
* @bug <N/A>
*****************************************************************************************************************
**/
// uint8_t convertHexToASCII(const uint8_t hex_data)
// {
//     static const uint8_t HEX_0F = 0x0F;
//     static const uint8_t HEX_0A = 0x0A;
//     static const uint8_t HEX_09 = 0x09;
//     uint8_t ascii_data = '0';

//     if (hex_data <= HEX_09)
//     {
//         ascii_data = static_cast<uint8_t>('0' + hex_data);
//         return ascii_data;
//     }

//     if ((hex_data >= HEX_0A) && (hex_data <= HEX_0F))
//     {
//         ascii_data = static_cast<uint8_t>('A' + hex_data - HEX_0A);
//         return ascii_data;
//     }

//     return ascii_data;
// }

/**
*****************************************************************************************************************
* @brief       <b> convert uint64_t data to uint8_t vector </b>
*
* @param[in]    uint64_t src_data   : uint64_t source data
* @param[out]   std::vector<uint8_t>& des_vector  : uint8_t destination vector
*
* @pre <pre-condition N/A>
* @post <post-condition N/A>
* @bug <N/A>
*****************************************************************************************************************
**/
void Diag::convertUint64ToUint8Vector(uint64_t src_data, std::vector<uint8_t>& des_vector)
{
    des_vector.clear();
    des_vector.push_back(static_cast<uint8_t>((src_data / U64_BYTE_7) & U8_MAX));
    des_vector.push_back(static_cast<uint8_t>((src_data / U64_BYTE_6) & U8_MAX));
    des_vector.push_back(static_cast<uint8_t>((src_data / U64_BYTE_5) & U8_MAX));
    des_vector.push_back(static_cast<uint8_t>((src_data / U64_BYTE_4) & U8_MAX));
    des_vector.push_back(static_cast<uint8_t>((src_data / U64_BYTE_3) & U8_MAX));
    des_vector.push_back(static_cast<uint8_t>((src_data / U64_BYTE_2) & U8_MAX));
    des_vector.push_back(static_cast<uint8_t>((src_data / U64_BYTE_1) & U8_MAX));
    des_vector.push_back(static_cast<uint8_t>(src_data & U8_MAX));
}

/**
*****************************************************************************************************************
* @brief       <b> convert uint32_t data to uint8_t vector </b>
*
* @param[in]    uint32_t src_data   : uint32_t source data
* @param[out]   std::vector<uint8_t>& des_vector  : uint8_t destination vector
*
*****************************************************************************************************************
**/
void Diag::convertUint32ToUint8Vector(uint32_t src_data, std::vector<uint8_t>& des_vector)
{
    des_vector.clear();
    des_vector.push_back(static_cast<uint8_t>((src_data / U32_BYTE_3) & U8_MAX));
    des_vector.push_back(static_cast<uint8_t>((src_data / U32_BYTE_2) & U8_MAX));
    des_vector.push_back(static_cast<uint8_t>((src_data / U32_BYTE_1) & U8_MAX));
    des_vector.push_back(static_cast<uint8_t>(src_data & U8_MAX));
}

// /**
// *****************************************************************************************************************
// * @brief       <b> convert mac array to hex data type </b>
// *
// * @param[in]    uint64_t src_data   : uint8_t mac array
// * @return       uint64_t   : uint64_t hex mac address
// *
// * @pre <pre-condition N/A>
// * @post <post-condition N/A>
// * @bug <N/A>
// *****************************************************************************************************************
// **/
// uint64_t convertMacArrayToHexMac(uint8_t mac_array[])
// {
//     uint64_t var = 0;
//     var = ((uint64_t)mac_array[0] << 40) |
//           ((uint64_t)mac_array[1] << 32) |
//           ((uint64_t)mac_array[2] << 24) |
//           ((uint64_t)mac_array[3] << 16) |
//           ((uint64_t)mac_array[4] << 8) |
//           ((uint64_t)mac_array[5]);
//     return var;
// }

// /**
// *****************************************************************************************************************
// * @brief       <b> convert hex to BCD </b>
// *
// * @param[in]    uint8_t data
// * @return      uint8_t
// *
// * @pre <pre-condition N/A>
// * @post <post-condition N/A>
// * @bug <N/A>
// #.@eg: 0x14 -->20--> 0x20
// *****************************************************************************************************************
// **/
// uint8_t convertHexToBCD(uint8_t data)
// {
//     if (data < 100)
//     {
//         uint8_t result = static_cast<uint8_t>(data / 10 * 16 + data % 10);
//         return result;
//     }
//     return 0;
// }

// /**
// *****************************************************************************************************************
// * @brief       <b> convert dec to string </b>
// *
// * @param[in]    uint16_t data
// * @return      string
// *
// * @pre <pre-condition N/A>
// * @post <post-condition N/A>
// * @bug <N/A>
// #.@eg: 123-->"123"
// *****************************************************************************************************************
// **/
// std::string convertDecToString(uint16_t data)
// {
//     char result[6] = {0};
//     sprintf(result, "%d", data);
//     std::string result_str(result);

//     return result_str;
// }

// /**
//  * @brief       copy uint32_t value to Vector data in Big Endian Order
//  * @param[in]   start_index   index from where to start copy
//  * @param[in]   val           uint32_t value
//  * @param[out]  data          vector container of uint8_t
//  */
// void copyU32ToVecInBigEndianOrder(std::vector<uint8_t>& data, std::size_t start_index, const uint32_t val)
// {
//     if (data.size() < (start_index + 4u))
//     {
//         return;
//     }

//     data[start_index] = static_cast<uint8_t>(val >> 24u);
//     data[start_index + 1] = static_cast<uint8_t>(val >> 16u);
//     data[start_index + 2] = static_cast<uint8_t>(val >> 8u);
//     data[start_index + 3] = static_cast<uint8_t>(val);
// }

/**
 * @brief       cover hex data array to hex string
 * @param[in]   std::vector<uint8_t> &data_vec
 * @param[in]   size_t data_size
 * @param[out]  std::string
 * eg: std::vector<uint8_t> vec={0x01,0x02,0x03}--->string: 0x01 0x02 0x03
 */
std::string Diag::hexDataToHexString(std::vector<uint8_t>& data_vec, size_t data_size)
{
    std::stringstream str_stream;
    for (size_t i = 0; i < data_size; i++)
    {
        str_stream << "0x" << std::hex << std::setw(2) << std::setfill('0') << static_cast<int32_t>(data_vec[i]) << " ";
    }
    return str_stream.str();
}

void Diag::seprateU8ToVector(const std::vector<uint8_t>& input, std::vector<uint8_t>& output, const uint8_t reserveBit) /*PRQA S 4212 # RB_DEVIATION_PJ-W3_qac_4212*/
{
    for (auto input_item : input)
    {
        for (uint8_t i=0U; i<8; i++)
        {
            output.push_back(static_cast<uint8_t>(input_item%2));       // get a bit of a U8
            input_item = static_cast<uint8_t>(input_item >> 1);         // right shift a bit of rest U8
        }
    }
    output.erase((output.end()-reserveBit), output.end());  /*PRQA S 3803 # RB_DEVIATION_PJ-W3_qac_3803*/ // delete reserved bits
}

void Diag::combineVectorToU8(const std::vector<uint8_t>& input, std::vector<uint8_t>& output, const uint8_t bit_num)    /*PRQA S 4212 # RB_DEVIATION_PJ-W3_qac_4212*/
{
    output.clear();
    if (bit_num == 0u)
    {
        return;
    }
    // get bit pattern for checkout low bits, like 0000 0001(B), 0000 0011(B)
    uint8_t bit_pattern = 0;
    for (uint8_t i=0; i<bit_num; i++)
    {
        bit_pattern = static_cast<uint8_t>(bit_pattern << 1U);
        bit_pattern = static_cast<uint8_t>(bit_pattern + 1U);
    }

    for (uint8_t i=0; i<input.size(); i++)
    {
        if(0 == i%(8/bit_num))
        {
            output.push_back(0x00U);
        }
        // add vecotr content to U8 from low bit to high bit orderly, like {0x01, 0x01, 0x00, 0x01} -> {1011B}
        output[output.size()-1] = static_cast<uint8_t>(output[output.size()-1] + (input[i]<<((i%(8/bit_num))*bit_num)));
    }
}
