//! @copyright 2020-2023 Robert Bosch GmbH and ETAS GmbH. All rights reserved.

#include <dia_utilities.h>
#include <iomanip>
#include <vector>
#include <string.h>
#include <stdio.h>

namespace dia {

namespace ukernel {

namespace utils {

uint16_t U8_2_U16( const uint8_t f_HighByte, const uint8_t f_LowByte )
{
   return static_cast<uint16_t>( ( static_cast<uint16_t>( f_HighByte ) << 8U ) + ( static_cast<uint16_t>( f_LowByte ) ) );
}

uint8_t U16_BYTE1( const uint16_t f_Value )
{
   constexpr uint16_t upperByteMask { 0xFF00U };

   return static_cast<uint8_t>( ( f_Value & upperByteMask ) >> 8U );
}

uint8_t U16_BYTE2( const uint16_t f_Value )
{
   constexpr uint16_t lowerByteMask { 0x00FFU };

   return static_cast<uint8_t>( f_Value & lowerByteMask );
}

std::string bin2str( const unsigned char* f_pData, size_t f_DataLength, char f_Separator, size_t const maxLength )
{
   std::stringstream returnStream;

   returnStream << std::hex;

   for( size_t currentIndex { 0U }; ( currentIndex < f_DataLength ) && ( currentIndex < maxLength ); ++currentIndex)
   {
      returnStream << std::setw( 2 ) << std::setfill( '0' ) << static_cast<int>( f_pData[currentIndex] );

      if( ( 0U != f_Separator ) && ( ( currentIndex + 1 ) < f_DataLength ) && ( ( currentIndex + 1 ) < maxLength ) )
      {
         returnStream << f_Separator;
      }
   }

   return returnStream.str();
}

std::string bin2str( const std::vector<uint8_t>& f_Data, char f_Separator, size_t const maxLength )
{
   std::stringstream returnValue;

   returnValue << std::hex;

   for( size_t currentIndex { 0U }; ( currentIndex < f_Data.size() ) && ( currentIndex < maxLength ) ; ++currentIndex )
   {
      returnValue << std::setw( 2 ) << std::setfill( '0' ) << static_cast<int>( f_Data[currentIndex] );

      if( ( 0U != f_Separator ) && ( ( currentIndex + 1U ) < f_Data.size() ) )
      {
         returnValue << f_Separator;
      }
   }

   return returnValue.str();
}

std::string vector2string( const std::vector<uint8_t>& f_Data, size_t const maxLength )
{
   std::stringstream returnValue;

   for(size_t currentIndex { 0U }; ( currentIndex < f_Data.size() ) && ( currentIndex < maxLength ); ++currentIndex )
   {
      returnValue << static_cast<char>( f_Data[currentIndex] );
   }

   return returnValue.str();
}

std::string bin2hexstr( unsigned char const* f_pData, size_t f_DataLength, bool f_AddHexPrefix, size_t const maxLength )
{
   std::stringstream returnValue;

   if( f_AddHexPrefix )
   {
      returnValue << "0x";
   }

   returnValue << std::hex;

   for( size_t currentIndex { 0U }; ( currentIndex < f_DataLength ) && ( currentIndex < maxLength ); ++currentIndex )
   {
      returnValue << std::setw( 2 ) << std::setfill( '0' ) << static_cast<int>( f_pData[currentIndex] );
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
std::string bin2hexstr( const std::vector<uint8_t>& f_Data, bool f_AddHexPrefix, size_t const maxLength )
{
   std::stringstream returnValue;

   if( f_AddHexPrefix )
   {
      returnValue << "0x";
   }

   returnValue << std::hex;

   for( size_t currentIndex { 0U }; ( currentIndex < f_Data.size() ) && ( currentIndex < maxLength ); ++currentIndex )
   {
      returnValue << std::setw( 2 ) << std::setfill( '0' ) << static_cast<int>( f_Data[currentIndex] );
   }

   return returnValue.str();
}

std::string byte2hexstr( const uint8_t f_Byte, bool f_AddHexPrefix )
{
   std::stringstream returnValue;

   if( f_AddHexPrefix )
   {
      returnValue << "0x";
   }
   returnValue << std::hex << std::setw( 2 ) << std::setfill( '0' ) << static_cast<int>( f_Byte );

   return returnValue.str();
}

uint8_t hexstr2byte( const std::string& f_String )
{
   std::istringstream iss( f_String );
   int                temp;

   iss >> std::hex >> temp;

   return static_cast<uint8_t>( temp );
}

uint16_t hexstr2word( const std::string& f_String )
{
   const size_t     sizeOfInputString { f_String.size() };
   constexpr size_t lengthOfWord { 4U };

   if( lengthOfWord != sizeOfInputString )
   {
      return 0U;
   }
   std::istringstream iss( f_String );
   int                temp;

   iss >> std::hex >> temp;

   return static_cast<uint16_t>( temp );
}

static inline uint8_t hexNibbleToBin( char f_Character, tDiaResult& f_ReturnValue )
{
   if( ( f_Character >= '0' ) && ( f_Character <= '9' ) )
   {
      return static_cast<uint8_t>( f_Character - '0' );
   }
   else if( ( f_Character >= 'a' ) && ( f_Character <= 'f' ) )
   {
      return static_cast<uint8_t>( f_Character + 10 - 'a' );
   }
   else if( ( f_Character >= 'A' ) && ( f_Character <= 'F' ) )
   {
      return static_cast<uint8_t>( f_Character + 10 - 'A' );
   }
   else
   {
      f_ReturnValue = DIA_FAILED;
   }

   return 0U;
}

tDiaResult hexstr2bin( const char* f_pHexString, uint8_t* f_pBin, size_t f_binLength )
{
   tDiaResult retCode { DIA_SUCCESS };

   if( nullptr == f_pHexString )
   {
      return DIA_FAILED;
   }
   const uint32_t lengthOfInputString { static_cast<uint32_t>( strlen( f_pHexString ) ) };

   if( 0 != ( lengthOfInputString % 2 ) )
   {
      return DIA_FAILED;   //!< hex incorrect (not even letters)
   }

   if( lengthOfInputString > ( f_binLength * 2 ) )
   {
      return DIA_FAILED;   //!< hex incorrect (string too long)
   }

   for(size_t currentIndex { 0U }; currentIndex < f_binLength; ++currentIndex)
   {
      // \todo Check if it was intended by the author that f_pHexString / f_pBin is incremented first before dereferencing
      const uint8_t nibbleHigh { hexNibbleToBin( *( f_pHexString++ ), retCode ) };
      const uint8_t nibbleLow { hexNibbleToBin( *( f_pHexString++ ), retCode ) };
      *( f_pBin++ ) = static_cast<uint8_t>( ( nibbleHigh << 4U ) | nibbleLow );
   }

   return retCode;
}

tDiaResult hexstr2bin( const std::string& f_HexString, std::vector<uint8_t>& f_BinVector )
{
   const size_t sizeOfHexString { f_HexString.size() };

   if( ( sizeOfHexString % 2 ) > 0 )
   {
      return DIA_FAILED;   //!< hex incorrect (not even letters)
   }

   if( sizeOfHexString > 0 )
   {
      f_BinVector.clear();
   }

   for(size_t currentIndex { 0U }; currentIndex < sizeOfHexString; currentIndex += 2)
   {
      const std::string  twoCharsSubString { f_HexString.substr( currentIndex, 2 ) }; //!< 2-chars string from index currentIndex
      std::istringstream tempIStringStream( twoCharsSubString );
      int                tempInteger { 0 };
      tempIStringStream >> std::hex >> tempInteger;

      if( tempInteger > 0xFF )
      {
         DIA_TR_ERR( "### hexstr2bin failed temp=%d is greater than 0xFF.", tempInteger );
         f_BinVector.clear();

         return DIA_FAILED;
      }
      f_BinVector.push_back( static_cast<uint8_t>( tempInteger ) );
   }

   return ( 0U < sizeOfHexString )? DIA_SUCCESS : DIA_FAILED;
}

uint16_t getU16( const uint8_t* f_pData )
{
   return static_cast<uint16_t>( getUxx( f_pData, 2U ) );
}

uint32_t getU32( const uint8_t* f_pData )
{
   return static_cast<uint32_t>( getUxx( f_pData, static_cast<size_t>( 4U ) ) );
}

uint64_t getUxx( const uint8_t* f_pData, size_t f_NumBytes )
{
   uint64_t returnValue { 0U };

   if( ( nullptr == f_pData ) || ( f_NumBytes > 8U ) || ( f_NumBytes == 0U ) )
   {
      return 0U;
   }
   returnValue = *f_pData;

   for(size_t currentIndex { 0U }; currentIndex < ( f_NumBytes - 1U ); ++currentIndex)
   {
      ++f_pData;
      returnValue <<= 8U;
      returnValue  |= ( static_cast<uint64_t>( *f_pData ) );
   }

   return returnValue;
}

void setUxx( const uint64_t f_Value, const size_t f_NumBytes, uint8_t* f_pReturnArray )
{
   if( ( nullptr == f_pReturnArray ) || ( f_NumBytes > 8U ) || ( f_NumBytes == 0U ) )
   {
      return;
   }
   memset( f_pReturnArray, 0, f_NumBytes );

   for(int32_t currentIndex { static_cast<int32_t>( f_NumBytes ) - 1 }; currentIndex >= 0; --currentIndex)
   {
      *f_pReturnArray = ( ( f_Value >> ( currentIndex * 8 ) ) & 0xFF );
      ++f_pReturnArray;
   }
}

void addUxx( uint64_t f_Value, const uint8_t f_NumBytes, std::vector<uint8_t>& f_ReturnVector )
{
   DIA_TR_ERR( "addUxx: val=%llu numBytes=%u", f_Value, f_NumBytes );

   if( ( f_NumBytes > 8U ) || ( f_NumBytes == 0U ) )
   {
      return;
   }

   for(int32_t currentIndex { static_cast<int32_t>( f_NumBytes ) - 1 }; currentIndex >= 0; --currentIndex)
   {
      uint8_t curVal { static_cast<uint8_t>( f_Value >> ( currentIndex * 8 ) ) };
      DIA_TR_ERR( "addUxx: curVal=%02x", curVal );
      f_ReturnVector.push_back( curVal );
   }
}

DIA_IMPL_TRACE_CONTEXT( "utils" )

} // utils

} // namespace ukernel

} // namespace dia
