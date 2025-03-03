/*!
 * \file       dia_DefaultCollectionStrategyDID.h
 *
 * \brief      The daufault DID collection strategy
 *
 * \details    The daufault DID collection strategy
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_roe
 *
 * \copyright  (c) 2022 Robert Bosch GmbH. All rights reserved.
 */

#ifndef DIA_COREPLUGIN_DEFAULT_DIDCOLLECTIONSTRATEGY_H_INCLUDED
#define DIA_COREPLUGIN_DEFAULT_DIDCOLLECTIONSTRATEGY_H_INCLUDED

#include <dia_MultipleReadDataByIDHandler.h>

#include "dia_ROECollectionStrategyDID.h"

namespace dia {

namespace ukernel {

class Message;

}

namespace roe {

class DefaultCollectionStrategyDID
   : public ROECollectionStrategyDID
{
public:
   DefaultCollectionStrategyDID()
      : ROECollectionStrategyDID()
   {
      DIA_TR_SCOPE();
   }

   ~DefaultCollectionStrategyDID() override
   {
      DIA_TR_SCOPE();
   }

   //! copy constructor no implementation
   DefaultCollectionStrategyDID( const DefaultCollectionStrategyDID& ) = delete;

   //! assignment operator no implementation
   DefaultCollectionStrategyDID& operator=( const DefaultCollectionStrategyDID& ) = delete;

   //! move constructor no implementation
   DefaultCollectionStrategyDID( DefaultCollectionStrategyDID&& ) = delete;

   //! move assignment operator no implementation
   DefaultCollectionStrategyDID& operator=( DefaultCollectionStrategyDID&& ) = delete;

   //! setup the collection strategy
   tDiaResult setup() override;

   //! tearDown the collection strategy
   tDiaResult tearDown() override;

   //! start collecting the data for the given DIDs async
   tDiaResult collectDIDsAsync( std::vector<uint16_t>&& f_didsToQuery ) override;

private:
   //! [callback] called by the MultipleReadDataByIDHandler instance
   static tDiaResult onMultipleDidResponseMethod( engine::MultipleReadDataByIDHandler& f_handler, std::shared_ptr<ukernel::Message>& f_message_sp );

   //! [callback] called by onMultipleDidResponseMethod
   static void onMultipleDidResponseMethodImpl( std::vector<ROECollectionStrategyDIDItem>&& f_dids );

private:
   std::unique_ptr<engine::MultipleReadDataByIDHandler> m_didReadHandler_up { nullptr };                                         //!< handler used to query DIDs data async
   std::string                                          m_customResponseMethodName { "DefaultCollectionStrategyDID_Callback" };  //!< name used to identify the callback method registered in the factory
};

} //roe

} //dia

#endif
