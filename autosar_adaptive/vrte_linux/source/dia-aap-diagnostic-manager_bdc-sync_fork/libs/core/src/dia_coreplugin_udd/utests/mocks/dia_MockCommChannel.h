/**
 * \file
 *
 * \brief      Mock for CommChannel
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_udd_UT
 *
 * \copyright  (c) 2020-2021 Robert Bosch GmbH. All rights reserved.
 */
#ifndef DIA_PLUGIN_UDD_UTESTS_MOCKS_DIA_MOCK_COMM_CHANNEL_H_INCLUDED
#define DIA_PLUGIN_UDD_UTESTS_MOCKS_DIA_MOCK_COMM_CHANNEL_H_INCLUDED

#include "gmock/gmock.h" // Brings in Google Mock.
#include "udd_CommChannel.h"

#include <dia_Lock.h>

namespace dia {

namespace udd {

class MockCommChannel
   : public CommChannel
{
   DECL_SINGLETON_CONSTRUCTOR_AND_DESTRUCTOR( MockCommChannel );

public:
   ukernel::Lock mLock;

public:
   MockCommChannel()
      : CommChannel( "CommChannel", UDD_CHANNEL_UID_UDS_DOIP ),
        mLock( "LOCK MockCommChannel" )
   {
      DIA_TR_INF( "Creating MockCommChannel()" );
   }

   MockCommChannel( std::string const& f_Name, UID f_channelUid )
      : CommChannel( f_Name, f_channelUid ),
        mLock( "LOCK MockCommChannel" )
   {
      DIA_TR_INF( "Creating MockCommChannel(std::string const&,UID)" );
   }

   MockCommChannel( std::string const& f_Name, std::list<UID>& f_UidList )
      : CommChannel( f_Name, f_UidList ),
        mLock( "LOCK MockCommChannel" )
   {
      DIA_TR_INF( "Creating MockCommChannel(std::string const&,std::list<UID>&)" );
   }

   virtual ~MockCommChannel()
   {
   }

   MOCK_METHOD4( connect, tDiaResult( UID uid, CbFuncStartOfReception f_startOfReceptionFunction, CbFuncRx f_rxCBFunction, CbFuncNotification f_notifyCBFunction ) );
   MOCK_METHOD3( sendAsync, tDiaResult( UID uid, std::shared_ptr<ukernel::Message> msgTx, CbFuncAck msgAck ) );
};

} // namespace udd

} // namespace dia

#endif // DIA_PLUGIN_UDD_UTESTS_MOCKS_DIA_MOCK_COMM_CHANNEL_H_INCLUDED
