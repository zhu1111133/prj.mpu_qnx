/*!
 * \file
 *
 * \brief
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_udd
 *
 * \copyright  (c) 2011-2021 Robert Bosch GmbH. All rights reserved.
 */

#include "udd_CommChannel.h"
#include "udd_DriverFacade.h"

namespace dia {

namespace udd {

DIA_IMPL_SINGLETON( DriverFacade )

t_DriverFacadeFP g_getInstanceOfFacadeUDDFP = DriverFacade::getInstance;
t_voidFP g_releaseInstanceOfFacadeUDDFP = DriverFacade::deleteInstance;

//-----------------------------------------------------------------------------

void setDriverFacadeFunctionPointers( t_DriverFacadeFP getInstanceOfFacadeUDD, t_voidFP releaseInstanceOfFacadeUDD )
{
   g_getInstanceOfFacadeUDDFP     = getInstanceOfFacadeUDD;
   g_releaseInstanceOfFacadeUDDFP = releaseInstanceOfFacadeUDD;
}

//-----------------------------------------------------------------------------

DriverFacade* getInstanceOfFacadeUDD()
{
   return g_getInstanceOfFacadeUDDFP();
}

//-----------------------------------------------------------------------------

void releaseInstanceOfFacadeUDD()
{
   g_releaseInstanceOfFacadeUDDFP();
}

//-----------------------------------------------------------------------------

DriverFacade::DriverFacade()
{
}

//-----------------------------------------------------------------------------

DriverFacade::~DriverFacade()
{
}

//-----------------------------------------------------------------------------


tDiaResult DriverFacade::addCommChannel( UID f_UID, CommChannel& f_Channel )
{
   DIA_TR_SCOPE();
   DIA_TR_INF( "f_UID = 0x%X", f_UID );

   tDiaResult retCode { DIA_FAILED };

   if( mChannelRep.find( f_UID ) == mChannelRep.end() )
   {
      mChannelRep[f_UID] = &f_Channel;
      retCode            = DIA_SUCCESS;
   }
   else
   {
      DIA_TR_INF( "CommChannel registration failed (UID = 0x%08x). Already registered", f_UID );
   }

   return retCode;
}

//-----------------------------------------------------------------------------

tDiaResult DriverFacade::queryCommChannel( UID f_UID, CommChannel** f_pChannel )
{
   tDiaResult retCode { DIA_FAILED };

   if( f_pChannel && ( UDD_CHANNEL_UID_UNKNOWN != f_UID ) )
   {
      std::map<UID, CommChannel*>::iterator iter = mChannelRep.find( f_UID );

      if( iter != mChannelRep.end() )
      {
         *f_pChannel = mChannelRep[f_UID];
         retCode     = DIA_SUCCESS;
      }
   }

   return retCode;
}

} // namespace udd

} // namespace dia
