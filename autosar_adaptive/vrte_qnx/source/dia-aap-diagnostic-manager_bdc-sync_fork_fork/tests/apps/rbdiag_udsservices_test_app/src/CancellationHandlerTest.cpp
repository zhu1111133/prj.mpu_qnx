/*!
 * \file
 *
 * \brief
 *
 * \details    -
 *
 * \component  rbdiag_udsservices_test_app
 *
 * \ingroup
 *
 * \copyright  (c) 2022 Robert Bosch GmbH. All rights reserved.
 */
#include "CancellationHandlerTest.h"

uint8_t CancellationHandlerTest::assignId()
{
   auto l_AssignId = m_IdMax;

   if( m_AssignId < m_IdMax )
   {
      l_AssignId  = m_AssignId;
      m_AssignId += 1U;
   }

   return static_cast<uint8_t>( l_AssignId );
}

void CancellationHandlerTest::setIsCanceled( uint8_t f_Id, bool f_IsCanceled )
{
   uint8_t l_IsCanceledStatus;

   if( f_Id >= m_AssignId )
   {
      // if f_Id exceed the m_IdMax(=usually it is same as m_AssignId), ignore to store
      return;
   }

   if( f_IsCanceled )
   {
      l_IsCanceledStatus = 0x01U;
   }
   else
   {
      l_IsCanceledStatus = 0x00U;
   }

   // store
   if( f_Id < m_ObserveValues.size() )
   {
      // update value
      m_ObserveValues[f_Id].m_IsCanceledStatus = l_IsCanceledStatus;
   }
   else
   {
      // add value
      struct CancellationHandlerValue l_Value;
      l_Value.m_IsCanceledStatus  = l_IsCanceledStatus;
      l_Value.m_SetNotifierCalled = 0x00U;
      m_ObserveValues.push_back( l_Value );
   }

   // notify
   createMessage();

   return;
}

void CancellationHandlerTest::callbackNotification( uint8_t f_Id )
{
   uint8_t l_SetNotifierCalled = 0x01U;

   if( f_Id >= m_AssignId )
   {
      // if f_Id exceed the m_IdMax(=usually it is same as m_AssignId), ignore to store
      return;
   }

   // store
   if( f_Id < m_ObserveValues.size() )
   {
      // update value
      m_ObserveValues[f_Id].m_SetNotifierCalled = l_SetNotifierCalled;
   }
   else
   {
      // add value
      struct CancellationHandlerValue l_Value;
      l_Value.m_IsCanceledStatus  = 0x00U;
      l_Value.m_SetNotifierCalled = l_SetNotifierCalled;
      m_ObserveValues.push_back( l_Value );
   }

   // notify
   createMessage();

   return;
}
