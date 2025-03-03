/*!
 * \file
 *
 * \brief
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_ucore
 *
 * \copyright  (c) 2018-2022 Robert Bosch GmbH. All rights reserved.
 * \copyright  (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */
// project headers
#include <dia_utilities.h>
#include <dia_APIPosix.h>

// 3rd library headers

// C++ standard library headers
#include <chrono>
#include <regex>
#include <time.h>

#ifdef DIA_DBG_ENABLE_GLOBAL_STOPWATCH
dia::ukernel::utils::StopWatch DIA_StopWatch( "DIA_STOPWATCH" );
#endif

#ifdef DIA_DBG_ENABLE_P2_PEAK_MEASUREMENT
dia::ukernel::utils::P2PeakMeasurement DIA_P2PeakMeasurement;
#endif


namespace dia {

namespace ukernel {

namespace utils {

uint16_t U8_2_U16( uint8_t const f_highByte, uint8_t const f_lowByte )
{
   return static_cast<uint16_t>( ( static_cast<uint16_t>( f_highByte ) << 8U ) + ( static_cast<uint16_t>( f_lowByte ) ) );
}

uint8_t U16_BYTE1( uint16_t const f_value )
{
   constexpr uint16_t upperByteMask { 0xFF00U };

   return static_cast<uint8_t>( ( f_value & upperByteMask ) >> 8U );
}

uint8_t U16_BYTE2( uint16_t const f_value )
{
   constexpr uint16_t lowerByteMask { 0x00FFU };

   return static_cast<uint8_t>( f_value & lowerByteMask );
}

std::string bin2str( const unsigned char* f_data_p, size_t f_dataLength, char f_separator, size_t const f_maxLength )
{
   std::stringstream returnStream( std::ios_base::out );

   returnStream << std::hex;

   for( size_t currentIndex { 0U }; ( currentIndex < f_dataLength ) && ( currentIndex < f_maxLength ); ++currentIndex )
   {
      returnStream << std::setw( 2 ) << std::setfill( '0' ) << static_cast<int>( f_data_p[currentIndex] );

      // add separator
      if( ( 0U != f_separator ) && ( ( currentIndex + 1 ) < f_dataLength ) && ( ( currentIndex + 1 ) < f_maxLength ) )
      {
         returnStream << f_separator;
      }
   }

   if( f_dataLength > f_maxLength )
   {
      returnStream << "...";
   }

   return returnStream.str();
}

std::string bin2str( const std::vector<uint8_t>& f_data, char f_separator, size_t const f_maxLength )
{
   std::stringstream returnStream( std::ios_base::out );

   returnStream << std::hex;

   for( size_t currentIndex { 0U }; ( currentIndex < f_data.size() ) && ( currentIndex < f_maxLength ); ++currentIndex )
   {
      returnStream << std::setw( 2 ) << std::setfill( '0' ) << static_cast<int>( f_data[currentIndex] );

      if( ( 0U != f_separator ) && ( ( currentIndex + 1U ) < f_data.size() ) )
      {
         returnStream << f_separator;
      }
   }

   if( f_data.size() > f_maxLength )
   {
      returnStream << "...";
   }

   return returnStream.str();
}

std::vector<uint8_t> string2vector( std::string const& f_data, bool f_addNullTerminator )
{
   // copy without null terminator
   if( !f_data.empty() )
   {
      std::vector<uint8_t> vec( f_data.begin(), f_data.end() );

      if( f_addNullTerminator )
      {
         vec.push_back( 0U );
      }

      return vec;
   }

   std::vector<uint8_t> vec;

   if( f_addNullTerminator )
   {
      vec.push_back( 0U );
   }

   return vec;
}

std::string vector2string( const std::vector<uint8_t>& f_data, size_t const f_maxLength )
{
   std::stringstream returnValue;

   for( size_t currentIndex { 0U }; ( currentIndex < f_data.size() ) && ( currentIndex < f_maxLength ); ++currentIndex )
   {
      returnValue << static_cast<char>( f_data[currentIndex] );
   }

   return returnValue.str();
}

std::vector<std::string> string2VectorOfStrings( const std::string& f_data, char f_delimiter )
{
   // Remove all leading / trailing Space(s) and replace multiple Spaces with a single Space
   std::string command { std::regex_replace( f_data, std::regex( "^ +| +$|( ) +" ), "$1" ) };

   std::istringstream       stream( command );
   std::string              item;
   std::vector<std::string> ret {};

   // Split by single Space
   while( std::getline( stream, item, f_delimiter ) )
   {
      ret.push_back( item.c_str() );
   }

   return ret;
}

std::string vector2string( const std::vector<std::string>& f_data )
{
   std::stringstream stream;

   for( const auto& el : f_data )
   {
      stream << el << " ";
   }
   std::string returnStr { std::regex_replace( stream.str(), std::regex( "^ +| +$|( ) +" ), "$1" ) };

   return returnStr;
}

std::string bin2hexstr( unsigned char const* f_data_p, size_t f_dataLength, bool f_addHexPrefix, size_t const f_maxLength )
{
   std::stringstream returnValue;

   if( f_addHexPrefix )
   {
      returnValue << "0x";
   }

   returnValue << std::hex;

   for( size_t currentIndex { 0U }; ( currentIndex < f_dataLength ) && ( currentIndex < f_maxLength ); ++currentIndex )
   {
      returnValue << std::setw( 2 ) << std::setfill( '0' ) << static_cast<int>( f_data_p[currentIndex] );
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
 * @param f_data byte vector
 * @param f_addHexPrefix Whether or not 0x prefix shall be used
 * @return resulting string
 */
std::string bin2hexstr( const std::vector<uint8_t>& f_data, bool f_addHexPrefix, size_t const f_maxLength )
{
   std::stringstream returnValue;

   if( f_addHexPrefix )
   {
      returnValue << "0x";
   }

   returnValue << std::hex;

   for( size_t currentIndex { 0U }; ( currentIndex < f_data.size() ) && ( currentIndex < f_maxLength ); ++currentIndex )
   {
      returnValue << std::setw( 2 ) << std::setfill( '0' ) << static_cast<int>( f_data[currentIndex] );
   }

   return returnValue.str();
}

std::string byte2hexstr( const uint8_t f_byte, bool f_addHexPrefix )
{
   std::stringstream returnValue;

   if( f_addHexPrefix )
   {
      returnValue << "0x";
   }
   returnValue << std::hex << std::setw( 2 ) << std::setfill( '0' ) << static_cast<int>( f_byte );

   return returnValue.str();
}

uint8_t hexstr2byte( const std::string& f_string )
{
   std::istringstream iss( f_string );
   int                temp;

   iss >> std::hex >> temp;

   return static_cast<uint8_t>( temp );
}

uint16_t hexstr2word( const std::string& f_string )
{
   const size_t     sizeOfInputString { f_string.size() };
   constexpr size_t lengthOfWord { 4U };

   if( lengthOfWord != sizeOfInputString )
   {
      return 0U;
   }
   std::istringstream iss( f_string );
   int                temp;

   iss >> std::hex >> temp;

   return static_cast<uint16_t>( temp );
}

static inline uint8_t hexNibbleToBin( char f_character, tDiaResult& f_returnValue )
{
   if( ( f_character >= '0' ) && ( f_character <= '9' ) )
   {
      return static_cast<uint8_t>( f_character - '0' );
   }
   else if( ( f_character >= 'a' ) && ( f_character <= 'f' ) )
   {
      return static_cast<uint8_t>( f_character + 10 - 'a' );
   }
   else if( ( f_character >= 'A' ) && ( f_character <= 'F' ) )
   {
      return static_cast<uint8_t>( f_character + 10 - 'A' );
   }
   else
   {
      f_returnValue = DIA_FAILED;
   }

   return 0U;
}

//-----------------------------------------------------------------------------

tDiaResult hexstr2bin( const char* f_hexString_p, uint8_t* f_bin_p, size_t f_binLength )
{
   tDiaResult retCode { DIA_SUCCESS };

   if( nullptr == f_hexString_p )
   {
      return DIA_FAILED;
   }
   const uint32_t lengthOfInputString { static_cast<uint32_t>( strlen( f_hexString_p ) ) };

   if( 0 != ( lengthOfInputString % 2 ) )
   {
      return DIA_FAILED;   //!< hex incorrect (not even letters)
   }

   if( lengthOfInputString > ( f_binLength * 2 ) )
   {
      return DIA_FAILED;   //!< hex incorrect (string too long)
   }

   for( size_t currentIndex { 0U }; currentIndex < f_binLength; ++currentIndex )
   {
      const uint8_t nibbleHigh { hexNibbleToBin( *( f_hexString_p++ ), retCode ) };
      const uint8_t nibbleLow { hexNibbleToBin( *( f_hexString_p++ ), retCode ) };
      *( f_bin_p++ ) = static_cast<uint8_t>( ( nibbleHigh << 4U ) | nibbleLow );
   }

   return retCode;
}

//-----------------------------------------------------------------------------

tDiaResult hexstr2bin( const std::string& f_hexString, std::vector<uint8_t>& f_binVector )
{
   size_t const sizeOfHexString { f_hexString.size() };

   f_binVector.clear();

   if( ( sizeOfHexString % 2 ) > 0u )
   {
      return DIA_FAILED; //!< hex incorrect (not even letters)
   }

   size_t startIndex { 0u };

   if( ( sizeOfHexString > 1u ) &&
       ( f_hexString[0] == '0' ) &&
       ( ( f_hexString[1] == 'X' ) || ( f_hexString[1] == 'x' ) )
        )
   {
      startIndex = 2u;
   }

   char const* cur       = f_hexString.data() + startIndex;
   char const* end       = f_hexString.data() + f_hexString.size();
   tDiaResult  diaResult = DIA_SUCCESS;

   while( cur < end )
   {
      const uint8_t nibbleHigh { hexNibbleToBin( *( cur++ ), diaResult ) };
      const uint8_t nibbleLow { hexNibbleToBin( *( cur++ ), diaResult ) };
      f_binVector.push_back( static_cast<uint8_t>( ( nibbleHigh << 4U ) | nibbleLow ) );
   }

   if( DIA_SUCCESS != diaResult )
   {
      f_binVector.clear();
   }

   return diaResult;
}

//-----------------------------------------------------------------------------

uint16_t getU16( uint8_t const* const f_data_p )
{
   return static_cast<uint16_t>( getUxx( f_data_p, 2U ) );
}

//-----------------------------------------------------------------------------

uint32_t getU32( uint8_t const* const f_data_p )
{
   return static_cast<uint32_t>( getUxx( f_data_p, 4U ) );
}

//-----------------------------------------------------------------------------

uint64_t getUxx( uint8_t const* f_data_p, size_t const f_numBytes )
{
   if( ( nullptr == f_data_p ) || ( 8U < f_numBytes ) || ( 0U == f_numBytes ) )
   {
      return 0U;
   }

   uint64_t returnValue { *f_data_p };

   for( uint8_t currentIndex { 0U }; currentIndex < ( f_numBytes - 1U ); ++currentIndex )
   {
      ++f_data_p;
      returnValue <<= 8U;
      returnValue  |= ( static_cast<uint64_t>( *f_data_p ) );
   }

   return returnValue;
}

//-----------------------------------------------------------------------------

void setUxx( uint64_t const f_value, size_t const f_numBytes, uint8_t* f_returnArray_p )
{
   if( ( nullptr == f_returnArray_p ) || ( 8U < f_numBytes ) || ( 0U == f_numBytes ) )
   {
      return;
   }
   memset( f_returnArray_p, 0, f_numBytes );

   for( int32_t currentIndex { static_cast<int32_t>( f_numBytes ) - 1 }; currentIndex >= 0; --currentIndex )
   {
      *f_returnArray_p = ( ( f_value >> ( currentIndex * 8U ) ) & 0xFFU );
      ++f_returnArray_p;
   }
}

//-----------------------------------------------------------------------------

void addUxx( uint64_t const f_value, size_t const f_numBytes, std::vector<uint8_t>& f_returnVector )
{
   DIA_TR_VRB( "addUxx: val=%llu numBytes=%u", f_value, f_numBytes );

   if( ( 8U < f_numBytes ) || ( 0U == f_numBytes ) )
   {
      DIA_TR_WRN( "NumBytes: %d Argument out of Range[1-8]. No Value will be added to ReturnVector", f_numBytes );

      return;
   }

   for( int32_t currentIndex { static_cast<int32_t>( f_numBytes ) - 1 }; currentIndex >= 0; --currentIndex )
   {
      uint8_t curVal { static_cast<uint8_t>( f_value >> ( currentIndex * 8U ) ) };
      f_returnVector.push_back( curVal );
   }
}

//-----------------------------------------------------------------------------

uint16_t getU16_LE( uint8_t const* const f_data_p )
{
   return static_cast<uint16_t>( getUxx_LE( f_data_p, 2U ) );
}

//-----------------------------------------------------------------------------

uint32_t getU32_LE( uint8_t const* const f_data_p )
{
   return static_cast<uint32_t>( getUxx_LE( f_data_p, 4U ) );
}

//-----------------------------------------------------------------------------

uint64_t getUxx_LE( uint8_t const* f_data_p, size_t f_numBytes )
{
   uint64_t returnValue { 0U };

   if( ( nullptr == f_data_p ) || ( 8U < f_numBytes ) || ( 0U == f_numBytes ) )
   {
      return 0U;
   }

   for(size_t currentIndex { 0U }; currentIndex < f_numBytes; ++currentIndex)
   {
      returnValue |= ( static_cast<uint64_t>( *( f_data_p++ ) ) << ( currentIndex * 8U ) );
   }

   return returnValue;
}

//-----------------------------------------------------------------------------

void setUxx_LE( uint64_t const f_value, size_t const f_numBytes, uint8_t* f_returnArray_p )
{
   if( ( nullptr == f_returnArray_p ) || ( 8U < f_numBytes ) || ( 0U == f_numBytes ) )
   {
      return;
   }
   memset( f_returnArray_p, 0, f_numBytes );

   for(size_t currentIndex { 0U }; currentIndex < f_numBytes; ++currentIndex)
   {
      *f_returnArray_p = ( ( f_value >> ( currentIndex * 8U ) ) & 0xFFU );
      ++f_returnArray_p;
   }
}

//-----------------------------------------------------------------------------

void addUxx_LE( uint64_t const f_value, size_t const f_numBytes, std::vector<uint8_t>& f_returnVector )
{
   if( ( 8U < f_numBytes ) || ( 0U == f_numBytes ) )
   {
      return;
   }

   for(size_t currentIndex { 0U }; currentIndex < f_numBytes; ++currentIndex)
   {
      uint8_t curVal { static_cast<uint8_t>( f_value >> ( currentIndex * 8U ) ) };
      f_returnVector.push_back( curVal );
   }
}

//-----------------------------------------------------------------------------

bool strToU64( std::string const& f_str, uint64_t& f_res )
{
   DIA_TR_INF( "utils::strToU64() str='%s'", f_str.c_str() );

   if( isDecimal( f_str ) )
   {
      std::istringstream iss( f_str );
      iss >> std::dec >> f_res;

      return true;
   }
   else if( isHex( f_str ) )
   {
      size_t offset = 0U;

      if( ( f_str.size() >= 2U ) && ( f_str[0] == '0' ) && ( ( f_str[1] == 'x' ) || ( f_str[1] == 'X' ) ) )
      {
         offset = 2U;
      }
      DIA_TR_VRB( "utils::strToU64() hex: '%s'", f_str.data() + offset );
      std::istringstream iss( f_str.data() + offset );
      iss >> std::hex >> f_res;

      return true;
   }
   f_res = 0U;
   DIA_TR_WRN( "Could not convert String %s to U64. Not Decimal or Hex", f_str.c_str() );

   return false;
}

bool isDecimal( std::string const& f_str )
{
   std::string::const_iterator it = f_str.begin();

   while( ( it != f_str.end() ) && std::isdigit( *it ) )
   {
      ++it;
   }

   return( !f_str.empty() && it == f_str.end() );
}

bool isHex( std::string const& f_str )
{
   size_t                      minLen = 0U;
   std::string::const_iterator it     = f_str.begin();

   if( f_str.length() >= 2U )
   {
      if( ( f_str[0] == '0' ) && ( ( f_str[1] == 'x' ) || ( f_str[1] == 'X' ) ) )
      {
         it     += 2;
         minLen += 2U;
      }
   }

   while( ( it != f_str.end() ) && std::isxdigit( *it ) )
   {
      ++it;
   }

   return ( f_str.size() > minLen ) && it == f_str.end();
}

/// @brief Convert a time from realtime wall clock to string
/// @return Time in string format
std::string ConvertTime() noexcept
{
   std::chrono::time_point<std::chrono::system_clock> now      = std::chrono::system_clock::now();
   auto                                               duration = now.time_since_epoch();

   auto hours = std::chrono::duration_cast<std::chrono::hours>( duration );

   duration -= hours;

   auto minutes = std::chrono::duration_cast<std::chrono::minutes>( duration );

   duration -= minutes;

   auto seconds = std::chrono::duration_cast<std::chrono::seconds>( duration );

   duration -= seconds;

   auto milliseconds = std::chrono::duration_cast<std::chrono::milliseconds>( duration );

   std::stringstream sStream;

   sStream << hours.count() % 24 << ":"
           << minutes.count() << ":"
           << seconds.count() << "."
           << milliseconds.count() << " ";

   return sStream.str();
}

int usleep( uint64_t f_microSeconds, uint16_t f_maximumRepeats )
{
   DIA_TR_SCOPE();
   uint16_t repeats { 0U };
   struct timespec requestedTime {};
   struct timespec remainingTime {};

   requestedTime.tv_sec  = 0; //std::usleep is only defined for 1 second
   requestedTime.tv_nsec = f_microSeconds * 1000;

   while( ukernel::clock_nanosleep( CLOCK_MONOTONIC, 0, &requestedTime, &remainingTime ) == -1 )
   {
      requestedTime = remainingTime;
      ++repeats;

      if( repeats >= f_maximumRepeats )
      {
         DIA_TR_ERR( "clock_nanosleep() aborted: count %u of %u reached! ", repeats, f_maximumRepeats );

         return -1;
      }
   }

   return 0;
}

void sleep_ms( unsigned int f_milliseconds )
{
   struct timespec ts;

   ts.tv_sec  = f_milliseconds / 1000;
   ts.tv_nsec = ( f_milliseconds % 1000 ) * 1000000;
   ukernel::clock_nanosleep( CLOCK_MONOTONIC, 0, &ts, NULL );
}

#if 0
std::string tail( std::string const& source, size_t const length )
{
   if( length >= source.size() )
   {
      return source;
   }

   return source.substr( source.size() - length );
}

//search a file with given key (e.g. "*.pdx") in specific directory, result is stored in fileRep
tDiaResult scanFilesInDir( const std::string& folderName, const std::string& key, std::list<std::string>& fileRep )
{
   DIA_TR_SCOPE();
   const static uint16_t MAX_BUFFER_SIZE = 1024;

   dia_FileDir dir( folderName );

   if( !dir.doesExist() )
   {
      DIA_TR_ERR( "### DIRECTORY %s DOESN'T EXIST.", folderName.c_str() );

      return DIA_E_FILE_DOES_NOT_EXIST;
   }

   std::string cmdString = "ls " + folderName + key; // command used to retrieve the list of shared libraries in the given folder
   FILE*       cmdPipe   = ::popen( cmdString.c_str(), "r" );

   if( !cmdPipe )
   {
      ::perror( "popen" );

      return DIA_FAILED;
   }

   char buffer[MAX_BUFFER_SIZE];
   char pdxFileName[MAX_BUFFER_SIZE];

   DIA_TR_INF( "Scanning folder '%s' for '%s' files", folderName.c_str(), key.c_str() );

   while( ::fgets( buffer, MAX_BUFFER_SIZE, cmdPipe ) )
   {
      // trim off the whitespace
      char* whitespace = ::strpbrk( buffer, " \t\n" );

      if( whitespace )
      {
         *whitespace = '\0';
      }
      // append "$folderName/" to the front of the library name
      (void) ::sprintf( pdxFileName, "%s", buffer );

      std::string fullPdxFileName( pdxFileName );
      size_t      found = fullPdxFileName.find_last_of( "/\\" );
      std::string strippedPdxFileName( fullPdxFileName.substr( found + 1 ) );
      DIA_TR_VRB( "  + Found PDX container '%s'", strippedPdxFileName.c_str() );
      fileRep.push_back( fullPdxFileName );
   }

   (void) ::pclose( cmdPipe );

   return DIA_SUCCESS;
}
#endif

bool strEqualCaseInsensitive( const std::string& f_str1, const std::string& f_str2 )
{
   DIA_TR_SCOPE();

   if( f_str1.size() != f_str2.size() )
   {
      return false;
   }
   auto compareCaseInsensitively = [](const char& f_ch1, const char& f_ch2)
                                   {
                                      return( ( f_ch1 == f_ch2 ) || ( std::toupper( f_ch1 ) == std::toupper( f_ch2 ) ) );
                                   };

   return std::equal( std::begin( f_str1 ), std::end( f_str1 ), std::begin( f_str2 ), std::end( f_str2 ), compareCaseInsensitively );
}

// declaration of getTraceContext() to be used in namespace 'utils'. Trace statements within this namespace are associated with the 'ukernel' namespace
DIA_DECLARE_TRACE_CONTEXT( "ukernel" )

} // utils

} // namespace ukernel

} // namespace dia
