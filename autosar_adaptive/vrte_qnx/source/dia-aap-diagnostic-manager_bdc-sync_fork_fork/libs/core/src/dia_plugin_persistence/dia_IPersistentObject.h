/*!
 * \file
 *
 * \brief
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_plugin_persistence
 *
 * \copyright  (c) 2018-2022 Robert Bosch GmbH. All rights reserved.
 * \copyright  (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */
#ifndef DIA_PLUGIN_PERSISTENCE_DIA_IPERSISTENT_OBJECT_H_INCLUDED
#define DIA_PLUGIN_PERSISTENCE_DIA_IPERSISTENT_OBJECT_H_INCLUDED
// project headers
#include <dia_Logger.h>

// 3rd library headers

// C++ standard library headers
#include <iterator>     // std::distance
#include <vector>


namespace dia {

namespace persistence {

/// @brief IPersistentObject class
/// @version IPersistentObject_MAJOR_1
/// @version IPersistentObject_MINOR_0
class IPersistentObject
{
public:
   //! Convert data from vector to data object. The vector stores chunks of uint8 packages which will be reinterpreted as T.
   //! The start position for reading from the vector is given by the iterator.
   //!
   //! \param[out] f_dest  -- data from f_source will be read by f_it and stored within this pointer
   //! \param[in] f_source -- data vector stream
   //! \param[in] f_it     -- starting point for new data package
   //!
   //! \return iterator -- pointing to the position where new elements/data can be read from
   //!
   template<typename T>
   static std::vector<uint8_t>::iterator deserialise( T& f_dest, std::vector<uint8_t>& f_source, std::vector<uint8_t>::iterator f_it )
   {
      DIA_TR_SCOPE();
      std::vector<uint8_t>::iterator itReturnValue { f_source.end() };

      bool const readPossible { ( ( ( f_it + sizeof( T ) ) <= ( f_source.end() ) ) && ( f_it >= f_source.begin() ) ) };

      if( readPossible )
      {
         auto tmp = reinterpret_cast<unsigned char*>( &( *f_it ) );
         f_dest = *(T*) ( tmp );

         itReturnValue = ( f_it + sizeof( T ) );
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

      return itReturnValue;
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
      bool errorOccurred { false };

      auto const        currentIndex { std::distance<std::vector<uint8_t>::const_iterator>( f_source.begin(), f_it ) };
      std::size_t const sizeOfSource { f_source.size() };
      std::size_t const minimumBytesToRead { 8U };

      bool const readPossible { ( ( currentIndex + minimumBytesToRead ) <= sizeOfSource ) };

      std::size_t curSize { 0U };

      if( readPossible )
      {
         f_it = deserialise( curSize, f_source, f_it );
         f_dest.resize( curSize );

         for( size_t iByte { 0U }; iByte < curSize; ++iByte )
         {
            if( f_it != f_source.end() )
            {
               f_it = deserialise( f_dest[iByte], f_source, f_it );
            }
            else
            {
               DIA_TR_FAT( "Error: stored data mismatch" );
               errorOccurred = true;
               break;
            }
         }
      }
      else
      {
         DIA_TR_ERR( "Error in deserialize" );
         errorOccurred = true;
      }

      if( errorOccurred )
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

} // namespace persistence

} // namespace dia

#endif // DIA_PLUGIN_PERSISTENCE_DIA_IPERSISTENT_OBJECT_H_INCLUDED