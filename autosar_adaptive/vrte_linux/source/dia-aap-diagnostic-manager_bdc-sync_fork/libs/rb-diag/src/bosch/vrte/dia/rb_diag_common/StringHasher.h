#ifndef LIBS_RB_DIAG_SRC_BOSCH_VRTE_DIA_RB_DIAG_EVENTMANAGEMENT_STRINGHASHER_H_
#define LIBS_RB_DIAG_SRC_BOSCH_VRTE_DIA_RB_DIAG_EVENTMANAGEMENT_STRINGHASHER_H_


#include <ara/core/string.h>
#include <iomanip>
#include <iostream>
#include <sstream>

namespace bosch {

namespace vrte {

namespace dia {

namespace rb_diag_common {

/// This class is added as a work around to shorten the instanceID length the instanceID has length limitation in COM
class StringHasher
{
private:
   /// method to calculate the hash.
   static uint32_t fnv_1a_32( const char* const start, const size_t len )
   {
      const uint32_t s_FNV_offset_basis = 2166136261U;
      const uint32_t s_FNV_prime        = 16777619U;

      const char* const end = start + len;

      uint32_t hash = s_FNV_offset_basis;

      for( const char* current = start; current < end; ++current )
      {
         hash ^= static_cast<uint32_t>( *current );
         hash *= s_FNV_prime;
      }

      return hash;
   }

public:

   /// Hash a variable size string to a constant length string.
   ///
   /// This hash is not one-way and should therefore not be used for
   /// cryptographic purposes. Focus is on fast execution.
   static std::string hash( const std::string& input )
   {
      std::ostringstream hash_stream;

      hash_stream << std::dec << std::setw( 10 ) << std::setfill( '0' );
      hash_stream << fnv_1a_32( input.data(), input.size() );

      return hash_stream.str();
   }

   /// Hash a variable size string to a constant length string.
   ///
   /// This hash is not one-way and should therefore not be used for
   /// cryptographic purposes. Focus is on fast execution.
   static ara::core::String hash( const ara::core::String& input )
   {
      return hash( std::string( input.data(), input.size() ) );
   }
};

} // namespace rb_diag_eventmanagement

} // namespace dia

} // namespace vrte

} // namespace bosch


#endif
