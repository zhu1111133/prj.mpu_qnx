/*!
 * \file
 *
 * \brief
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_props
 *
 * \copyright  (c) 2021-2022 Robert Bosch GmbH. All rights reserved.
 * \copyright  (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */
#ifndef DIA_PLUGIN_PROPS_PROPERTY_FILE_WRAPPER_H_INCLUDED
#define DIA_PLUGIN_PROPS_PROPERTY_FILE_WRAPPER_H_INCLUDED
// project headers
#include <dia_core.h>
#include "dia_defsProps.h"
#include <dia_File.h>

// 3rd library headers

// C++ standard library headers
#include <limits>


namespace dia {

namespace props {

class FileWrapper
{
public:
   FileWrapper( PropertyBagInfo& f_propertyBagInfo );

   virtual ~FileWrapper();

   tDiaResult getExists( uint64_t& f_val );

   tDiaResult setExists( bool f_wantVal );

   template<class T>
   tDiaResult readFile( T& f_container )
   {
      f_container.clear();

      if( !m_file_sp || !m_file_sp->doesExist() )
      {
         return DIA_FAILED;
      }
      size_t size { m_file_sp->getSize() };

      if( 0U != m_fixedReadLen )
      {
         size = m_fixedReadLen;
      }

      if( std::numeric_limits<uint32_t>::max() == size )
      {
         return DIA_FAILED;
      }

      if( DIA_SUCCESS != m_file_sp->open( "rb" ) )
      {
         return DIA_FAILED;
      }
      f_container.resize( size );

      if( DIA_SUCCESS != m_file_sp->rawRead( (uint8_t*) f_container.data(), &size ) )
      {
         return DIA_FAILED;
      }
      f_container.resize( size );

      return DIA_SUCCESS;
   }

   template<class T>
   tDiaResult writeFile( T const& f_container )
   {
      if( !m_file_sp )
      {
         DIA_TR_WRN( "m_file_sp is nullptr" );

         return DIA_FAILED;
      }

      if( DIA_SUCCESS != m_file_sp->open( "wb" ) )
      {
         return DIA_FAILED;
      }
      DIA_TR_INF( "writeFile: data=%p", f_container.data() );

      size_t size { f_container.size() };

      if( DIA_SUCCESS != m_file_sp->rawWrite( (uint8_t*) f_container.data(), &size ) )
      {
         return DIA_FAILED;
      }

      return DIA_SUCCESS;
   }

protected:
   std::shared_ptr<ukernel::File> m_file_sp;
   size_t                         m_fixedReadLen;
};

} // namespace props

} // namespace dia

#endif // DIA_PLUGIN_PROPS_PROPERTY_FILE_WRAPPER_H_INCLUDED
