#ifndef DIAG_UTILITIES_H
#define DIAG_UTILITIES_H

#include <cstdint>
#include <cstddef>
#include <cstdlib>
#include <string>
#include <sys/types.h>
#include <sys/wait.h>
#include <vector>

namespace Diag
{

bool isValidString(const char* ptr);
bool isValidString(const char* ptr, const size_t size);
std::string bin2hexstr(char const* f_pData, size_t f_DataLength, bool f_AddHexPrefix, size_t const maxLength);
std::string bin2hexstr ( const std::vector<uint8_t>& f_Data, bool f_AddHexPrefix);
// uint8_t convertHexToASCII(const uint8_t hex_data);
void convertUint64ToUint8Vector(uint64_t src_data, std::vector<uint8_t>& des_vector);
void convertUint32ToUint8Vector(uint32_t src_data, std::vector<uint8_t>& des_vector);
uint64_t convertMacArrayToHexMac(uint8_t mac_array[]);
// bool hexstr2bin(const char* f_pHexString, uint8_t* f_pBin, size_t f_binLength);
// bool hexstr2bin(const char* f_pHexString, std::vector<uint8_t>& f_BinVector);
// uint8_t convertHexToBCD(uint8_t data);
// std::string convertDecToString(uint16_t data);
// void copyU32ToVecInBigEndianOrder(std::vector<uint8_t> & data, std::size_t start_index, const uint32_t val);
std::string hexDataToHexString(std::vector<uint8_t> &data_vec,size_t data_size);
void seprateU8ToVector(const std::vector<uint8_t>& input, std::vector<uint8_t>& output, const uint8_t reserveBit);
void combineVectorToU8(const std::vector<uint8_t>& input, std::vector<uint8_t>& output, const uint8_t bit_num);
}   // end of namespace Diag

#endif
