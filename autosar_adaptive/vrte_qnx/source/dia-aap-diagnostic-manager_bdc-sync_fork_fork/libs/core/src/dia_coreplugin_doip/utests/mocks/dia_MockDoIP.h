/**
 * \file
 *
 * \brief      initializes the DoIP mocks
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_doip_UT
 *
 * \copyright  (c) 2021-2022 Robert Bosch GmbH. All rights reserved.
 * \copyright  (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 *
 */
#ifndef DIA_PLUGIN_DOIP_UT_DIA_MOCK_DOIP_H_INCLUDED
#define DIA_PLUGIN_DOIP_UT_DIA_MOCK_DOIP_H_INCLUDED

#include "dia_DoIP.h"
#include "gtest/gtest.h"
#include "gmock/gmock.h" // Brings in Google Mock.

namespace dia {

namespace doip {

class dia_DoIP_FactoryMock
   : public dia_DoIP_Factory
{
public:
   virtual ~dia_DoIP_FactoryMock()
   {
   }

   DoIP_IThread* createThreadMock( std::string const& f_Name )
   {
      return createThread( f_Name );
   }

   DoIP_Channel* createChannelMock( DoIP_Connection& f_oConn,
                                    DoIP_ChannelType f_Type, uint8_t f_BusNumber, uint16_t f_TesterSA,
                                    uint16_t f_TargetSA, uint32_t f_Baseaddr, uint8_t f_Addrext )
   {
      return createChannel( f_oConn, f_Type, f_BusNumber, f_TesterSA, f_TargetSA,
                            f_Baseaddr, f_Addrext );
   }
};

class IDoIPChannelListenerStub
   : public IDoIPChannelListener
{
public:
   ~IDoIPChannelListenerStub() override
   {
   }

   virtual void vRxIndication( const DoIPChannel& /*f_Channel*/, uint8_t /*f_Au8Data*/[],
                               uint32_t /*f_Len*/ )
   {
   }

   virtual void onDoipChnDestroy( const DoIPChannel& f_channel )
   {
      (void) f_channel;
   }

   virtual void vCallCancelEvent( const DoIPChannel& f_channel )
   {
      (void) f_channel;
   }
};

class IDoIPChannelListenerMock
   : public IDoIPChannelListener
{
public:
   ~IDoIPChannelListenerMock() override
   {
   }

   MOCK_METHOD( uint32_t, rxStartOfReception, ( DoIPChannel&, uint32_t ), ( override ) );
   MOCK_METHOD( void, vTxConfirmation, ( const DoIPChannel&, bool ), ( override ) );
   MOCK_METHOD( void, vRxError, ( const DoIPChannel&, uint32_t ), ( override ) );
   MOCK_METHOD( void, vRxIndication, ( const DoIPChannel&, uint8_t [], uint32_t ), ( override ) );
   MOCK_METHOD( void, onDoipChnDestroy, ( const DoIPChannel& ), ( override ) );
   MOCK_METHOD1( vCallCancelEvent, void (const DoIPChannel&) );
};

class IDoIPChannelCreatorMock
   : public IDoIPChannelCreator
{
public:
   IDoIPChannelCreatorMock()
   {
   }

   virtual ~IDoIPChannelCreatorMock()
   {
   }

   MOCK_METHOD3( fits, bool ( DoIP_ChannelType f_Type, uint16_t f_TesterSA, uint16_t f_TargetSA ) );
   MOCK_METHOD1( createChannel, DoIP_Channel * ( DoIPChannelCreationParams const& f_ChnCreationParams ) );
};

class DoIPChannelMock
   : public DoIPChannel
{
public:
   bool setIsPhysicalTACntRetVal;
   DoIPChannelMock( DoIP_Connection& f_oConn, uint16_t f_TargetAddress, IDoIPChannelListener& f_Listener )
      : DoIPChannel( f_oConn, f_TargetAddress, f_Listener )
   {
      setIsPhysicalTACntRetVal = false;
   }

   MOCK_METHOD1( onDoipChnDestroy, void (const DoIPChannel&) );
};

} // doip

} // dia

#endif // DIA_PLUGIN_DOIP_UT_DIA_MOCK_INITIALIZE_DOIP_H_INCLUDED
