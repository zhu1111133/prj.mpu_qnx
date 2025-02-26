/*!
 * \file
 *
 * \brief
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_security
 *
 * \copyright  (c) 2015-2022 Robert Bosch GmbH. All rights reserved.
 * \copyright  (c) 2023 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */
#include <dia_SecurityLevelConfiguration.h>

namespace dia {

namespace security {

// ------------------------------------------------------------------------------------------------

SecurityLevelConfiguration::SecurityLevelConfiguration()
{
}

// ------------------------------------------------------------------------------------------------

tDiaResult SecurityLevelConfiguration::getAccessTypes( std::vector<uint16_t>& f_accessTypesVec ) const
{
   if( 0U != mAccessTypeSeed )
   {
      f_accessTypesVec.push_back( mAccessTypeSeed );
   }

   if( 0U != mAccessTypeKey )
   {
      f_accessTypesVec.push_back( mAccessTypeKey );
   }

   return DIA_SUCCESS;
}

// ------------------------------------------------------------------------------------------------

} // namespace security

} // namespace dia
