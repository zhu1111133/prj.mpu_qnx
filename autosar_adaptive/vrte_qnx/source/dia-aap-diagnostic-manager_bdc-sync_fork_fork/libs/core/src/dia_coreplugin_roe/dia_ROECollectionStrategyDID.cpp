/*!
 * \file       dia_ROECollectionStrategyDID.cpp
 *
 * \brief      Base class for all ROE DID collection strategies
 *
 * \details    Base class for all ROE DID collection strategies
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_roe
 *
 * \copyright  (c) 2022 Robert Bosch GmbH. All rights reserved.
 */

#include <dia_EngineManager.h>

#include "dia_ROECollectionStrategyDID.h"
#include "dia_ResponseOnEventManager.h"
#include "dia_ResponseOnEventDIDScheduler.h"

namespace dia {

namespace roe {

void ROECollectionStrategyDID::onResponseReady( std::vector<ROECollectionStrategyDIDItem>&& f_items )
{
   std::shared_ptr<ResponseOnEventManager> roeManager_sp { getInstanceOfResponseOnEventManager() };

   if( nullptr == roeManager_sp )
   {
      DIA_TR_ERR( "No ROE manager!!" );

      return;
   }

   ResponseOnEventDIDScheduler* didScheduler_p { roeManager_sp->getDIDScheduler() };

   if( nullptr == didScheduler_p )
   {
      DIA_TR_ERR( "No ROE DID scheduler on the ROE manager!!" );

      return;
   }

   std::vector<ROECollectionStrategyDIDItem> didItems { std::move( f_items ) };

   const tDiaResult result { didScheduler_p->postFunctorEvent(
                                [didScheduler_p, items = std::move( didItems )]( void ) mutable
            {
               didScheduler_p->onDIDsRead( items );
            } ) };

   if( DIA_SUCCESS != result )
   {
      DIA_TR_ERR( "Failed post event to the engine manager" );
   }
}

} //roe

} //dia
