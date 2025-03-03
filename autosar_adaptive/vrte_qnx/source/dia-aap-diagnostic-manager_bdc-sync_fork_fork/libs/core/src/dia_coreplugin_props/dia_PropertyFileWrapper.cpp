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
 * \copyright  (c) 2022-2023 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */
// project headers
#include <dia_PropertyFileWrapper.h>

// 3rd library headers

// C++ standard library headers


namespace dia {

namespace props {

//-----------------------------------------------------------------------------

FileWrapper::FileWrapper( PropertyBagInfo& f_propertyBagInfo )
   : m_file_sp
     (
        ( 0U != f_propertyBagInfo[1] )
        ?
        std::make_shared<ukernel::File>( reinterpret_cast<const char*>( f_propertyBagInfo[1] ) + std::string( "/" ) + reinterpret_cast<const char*>( f_propertyBagInfo[0] ) )
        :
        std::make_shared<ukernel::File>( reinterpret_cast<const char*>( f_propertyBagInfo[0] ) )
     ),
     m_fixedReadLen( static_cast<size_t>( f_propertyBagInfo[2] ) )
{
}

//-----------------------------------------------------------------------------

FileWrapper::~FileWrapper()
{
   if( m_file_sp && m_file_sp->isOpen() )
   {
      m_file_sp->close();
   }
}

//-----------------------------------------------------------------------------

tDiaResult FileWrapper::getExists( uint64_t& f_val )
{
   f_val = ( m_file_sp && m_file_sp->doesExist() );

   return DIA_SUCCESS;
}

//-----------------------------------------------------------------------------

tDiaResult FileWrapper::setExists( bool f_wantVal )
{
   if( !m_file_sp )
   {
      return DIA_FAILED;
   }

   tDiaResult res { DIA_FAILED };

   bool haveVal { m_file_sp->doesExist() };

   if( haveVal == f_wantVal )
   {
      res = DIA_SUCCESS;
   }
   else if( f_wantVal )
   {
      if( DIA_SUCCESS == m_file_sp->open( "wb" ) )
      {
         if( DIA_SUCCESS == m_file_sp->writeLine( "1" ) )
         {
            res = DIA_SUCCESS;
         }
      }
   }
   else if( DIA_SUCCESS == m_file_sp->remove() )
   {
      res = DIA_SUCCESS;
   }

   return res;
}

//-----------------------------------------------------------------------------

} // namespace props

} // namespace dia
