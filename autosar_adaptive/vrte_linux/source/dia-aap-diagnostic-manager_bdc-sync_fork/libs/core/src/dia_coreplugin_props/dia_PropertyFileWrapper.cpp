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
// project headers
#include <dia_PropertyFileWrapper.h>

// 3rd library headers

// C++ standard library headers


namespace dia {

namespace props {

//-----------------------------------------------------------------------------

FileWrapper::FileWrapper( PropertyBagInfo& f_propertyBagInfo )
   : m_file( f_propertyBagInfo[1] ?
             std::string( reinterpret_cast<const char*>( f_propertyBagInfo[1] ) ) // filePath
             + "/"
             + reinterpret_cast<const char*>( f_propertyBagInfo[0] )              // fileName
          :
             reinterpret_cast<const char*>( f_propertyBagInfo[0] )                // fileNameAndPath
             ),
     m_fixedReadLen( static_cast<size_t>( f_propertyBagInfo[2] ) )
{
}

//-----------------------------------------------------------------------------

FileWrapper::~FileWrapper()
{
   if( m_file.isOpen() )
   {
      m_file.close();
   }
}

//-----------------------------------------------------------------------------

tDiaResult FileWrapper::getExists( uint64_t& f_val )
{
   f_val = m_file.doesExist() ? 1 : 0;

   return DIA_SUCCESS;
}

//-----------------------------------------------------------------------------

tDiaResult FileWrapper::setExists( bool f_wantVal )
{
   tDiaResult res { DIA_FAILED };
   bool       haveVal { m_file.doesExist() };

   if( haveVal == f_wantVal )
   {
      res = DIA_SUCCESS;
   }
   else if( f_wantVal )
   {
      if( DIA_SUCCESS == m_file.open( "wb" ) )
      {
         if( DIA_SUCCESS == m_file.writeLine( "1" ) )
         {
            res = DIA_SUCCESS;
         }
      }
   }
   else if( DIA_SUCCESS == m_file.remove() )
   {
      res = DIA_SUCCESS;
   }

   return res;
}

//-----------------------------------------------------------------------------

} // namespace props

} // namespace dia
