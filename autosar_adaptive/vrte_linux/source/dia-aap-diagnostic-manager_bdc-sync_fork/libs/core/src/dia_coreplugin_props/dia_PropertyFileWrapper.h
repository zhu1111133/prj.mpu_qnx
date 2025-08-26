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
 * \copyright  (c) 2021 Robert Bosch GmbH. All rights reserved.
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

      if( !m_file.doesExist() )
      {
         return DIA_FAILED;
      }
      size_t size { m_file.getSize() };

      if( 0U != m_fixedReadLen )
      {
         size = m_fixedReadLen;
      }

      if( std::numeric_limits<uint32_t>::max() == size )
      {
         return DIA_FAILED;
      }

      if( DIA_SUCCESS != m_file.open( "rb" ) )
      {
         return DIA_FAILED;
      }
      f_container.resize( size );

      if( DIA_SUCCESS != m_file.rawRead( (uint8_t*) f_container.data(), &size ) )
      {
         return DIA_FAILED;
      }
      f_container.resize( size );

      return DIA_SUCCESS;
   }

   template<class T>
   tDiaResult writeFile( T const& f_container )
   {
      if( DIA_SUCCESS != m_file.open( "wb" ) )
      {
         return DIA_FAILED;
      }
      DIA_TR_INF( "writeFile: data=%p", f_container.data() );

      size_t size { f_container.size() };

      if( DIA_SUCCESS != m_file.rawWrite( (uint8_t*) f_container.data(), &size ) )
      {
         return DIA_FAILED;
      }

      return DIA_SUCCESS;
   }

private:
   ukernel::File m_file;
   size_t        m_fixedReadLen;
};

} // namespace props

} // namespace dia

#endif // DIA_PLUGIN_PROPS_PROPERTY_FILE_WRAPPER_H_INCLUDED
