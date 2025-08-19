/*!
 * \file
 *
 * \brief
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_dem_base
 *
 * \copyright  (c) 2018-2019 Robert Bosch GmbH. All rights reserved.
 */


#ifndef DIA_COREPLUGIN_DEM_BASE_DIA_IDEM_PERSISTENT_OBJECT_H_INCLUDED
#define DIA_COREPLUGIN_DEM_BASE_DIA_IDEM_PERSISTENT_OBJECT_H_INCLUDED

#include <iterator>     // std::distance
#include <vector>

#include <dia_Logger.h>

namespace dia {

namespace dem {

/// @brief IPersistentObject class
/// @version IPersistentObject_MAJOR_1
/// @version IPersistentObject_MINOR_0
class IPersistentObject
{
public:
   //! Convert data from vector to data object. The vector stores chunks of uint8 packages which will be reinterpreted as T.
   //! The start position for reading from the vector is given by the iterator.
   //!
   //! \param[in,out] data -- pointer to data from vector will be stored here
   //! \param[in,out] it   -- starting point for new data package
   //!
   //! \return iterator -- pointing to the position where new elements/data can be read from
   //!
   template<typename T>
   static std::vector<uint8_t>::iterator deserialise( T& f_dest, std::vector<uint8_t>& f_source, std::vector<uint8_t>::iterator f_it )
   {
      DIA_TR_SCOPE();
      std::vector<uint8_t>::iterator l_itReturnValue = f_source.end();

      bool const l_ReadPossible = ( ( ( f_it + sizeof( T ) ) <= ( f_source.end() ) ) && ( f_it >= f_source.begin() ) );

      if( l_ReadPossible )
      {
         auto tmp = reinterpret_cast<unsigned char*>( &( *f_it ) );
         f_dest = *(T*) ( tmp );

         l_itReturnValue = ( f_it + sizeof( T ) );
      }
      else
      {
         DIA_TR_ERR( "Error in deserialize" );
         DIA_TR_ERR( "  Size of vector == %zu", f_source.size() );
         DIA_TR_ERR( "  Position of f_it == %u", std::distance( f_source.begin(), f_it ) );
         DIA_TR_ERR( "  sizeof( T ) == %u", sizeof( T ) );
         DIA_TR_ERR( "  ( f_it + sizeof( T ) ) <= ( f_source.end() ) --> %u", static_cast<uint32_t>( ( f_it + sizeof( T ) ) < ( f_source.end() ) ) );
         DIA_TR_ERR( "  f_it >= f_source.begin() --> %u", static_cast<uint32_t>( f_it >= f_source.begin() ) );
      }

      return l_itReturnValue;
   }

   template<typename T>
   static void serialise( std::vector<uint8_t>& f_dest, T f_data )
   {
      auto l_tmp = ( reinterpret_cast<std::uint8_t*>( &f_data ) );

      f_dest.insert( f_dest.end(), l_tmp, l_tmp + sizeof( T ) );
   }

   //! serialize a vector of uint8_t
   static void serialise( std::vector<uint8_t>& f_dest, std::vector<uint8_t>& f_data )
   {
      serialise( f_dest, f_data.size() );

      for( auto curByte : f_data )
      {
         serialise( f_dest, curByte );
      }
   }

   //! deserialize a vector of uint8_t
   static std::vector<uint8_t>::iterator deserialise( std::vector<uint8_t>& f_dest, std::vector<uint8_t>& f_source, std::vector<uint8_t>::iterator f_it )
   {
      DIA_TR_SCOPE();
      bool l_ErrorOccured { false };

      auto const        l_CurrentIndex { std::distance<std::vector<uint8_t>::const_iterator>( f_source.begin(), f_it ) };
      std::size_t const l_SizeOfSource { f_source.size() };
      std::size_t const l_MinimumBytesToRead { 8U };

      bool const l_ReadPossible = ( ( l_CurrentIndex + l_MinimumBytesToRead ) <= l_SizeOfSource );

      std::size_t l_size { 0U };

      if( l_ReadPossible )
      {
         f_it = deserialise( l_size, f_source, f_it );
         f_dest.resize( l_size );

         for( size_t iByte { 0U }; iByte < l_size; ++iByte )
         {
            if( f_it != f_source.end() )
            {
               f_it = deserialise( f_dest[iByte], f_source, f_it );
            }
            else
            {
               DIA_TR_FAT( "Error: stored data mismatch" );
               l_ErrorOccured = true;
               break;
            }
         }
      }
      else
      {
         DIA_TR_ERR( "Error in deserialize" );
         l_ErrorOccured = true;
      }

      if( l_ErrorOccured )
      {
         // cleanup
         f_it = f_source.end();
         f_dest.clear();
      }

      return f_it;
   }

public:
   virtual std::vector<uint8_t>::iterator load( std::vector<uint8_t>& f_source, std::vector<uint8_t>::iterator f_it ) = 0;
   virtual void save( std::vector<uint8_t>& f_db)                                                                     = 0;
};

} // namespace dem

} // namespace dia

#endif // DIA_COREPLUGIN_DEM_BASE_DIA_IDEM_PERSISTENT_OBJECT_H_INCLUDED
