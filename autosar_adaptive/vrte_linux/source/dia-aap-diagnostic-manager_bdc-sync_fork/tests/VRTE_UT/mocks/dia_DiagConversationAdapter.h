/*
 * dia_DiagConversationAdapterMOCK.h
 *
 *  Created on: 14.03.2019
 *      Author: FEB6SI
 */

#ifndef LIB_DIA_VRTEPLUGIN_DCM_UTEST_MOCKS_DIA_DIAGCONVERSATIONADAPTER_H_
#define LIB_DIA_VRTEPLUGIN_DCM_UTEST_MOCKS_DIA_DIAGCONVERSATIONADAPTER_H_

#include "gtest/gtest.h"
#include "gmock/gmock.h"

#include "ara/com/types.h"
#include <dia_IConversationListener.h>

namespace dia {

class dia_DiagConversationAdapter
   : public engine::IConversationListenerImpl
{
public:
   dia_DiagConversationAdapter()
   {
   };
   ~dia_DiagConversationAdapter()
   {
   };
   tDiaResult initializeAndRegisterHandlers( ara::com::InstanceIdentifier )
   {
      return DIA_SUCCESS;
   };
   static std::shared_ptr<dia_DiagConversationAdapter> getInstanceOfDiagConversationAdapter( void )
   {
      if( diagConAdapt == nullptr )
      {
         diagConAdapt = std::make_shared<dia_DiagConversationAdapter>();
      }

      return diagConAdapt;
   }

   uint8_t getActiveSessionId()
   {
      return 0x01;
   };
   static void deleteInstance()
   {
   };
protected:
   static std::shared_ptr<dia_DiagConversationAdapter> diagConAdapt;
};

}
#endif /* LIB_DIA_VRTEPLUGIN_DCM_UTEST_MOCKS_DIA_DIAGCONVERSATIONADAPTERMOCK_H_ */
