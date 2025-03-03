/*!
 * \file     dia_TesterPresentListener.h
- *
 * \brief    TesterPresentListener  class header
 *
 * \details
 *
 * \component Diagnostics
 *
 * \ingroup dia_vrte_dcm
 *
 * \copyright (c) 2024 ETAS GmbH. All rights reserved.
 */
#ifndef CD4BD4E3_E76F_48CB_A460_01C255CB09A0
#define CD4BD4E3_E76F_48CB_A460_01C255CB09A0

#ifndef LIBS_DIA_VRTEPLUGIN_DCM_DIA_TESTERPRESENTLISTENER
#define LIBS_DIA_VRTEPLUGIN_DCM_DIA_TESTERPRESENTLISTENER
#include "gtest/gtest.h"
#include "gmock/gmock.h"
#include <mock_delegatee.h>
namespace dia {

namespace vrteplugin{

namespace extended{

namespace udsservices{



class TesterPresentListenerMock: public MockDelegatee<TesterPresentListenerMock>
{
public:
   static inline const char* GetMockName()
   {
      return "TesterPresentListenerMock";
   }

   static TesterPresentListenerMock& GetDelegatee()
   {
      return MockDelegatee<TesterPresentListenerMock>::GetDelegatee();
   }
   MOCK_METHOD(void,initializeAndRegisterInterface,());
   MOCK_METHOD(void,deInitializeAndDeRegisterInterface,());
   MOCK_METHOD(void, onTesterPresent, ());
};

class TesterPresentListener
{
public:
   TesterPresentListener(){}
   ~TesterPresentListener(){}
   void initializeAndRegisterInterface()
   {
      return TesterPresentListenerMock::GetDelegatee().initializeAndRegisterInterface();
   }
   void deInitializeAndDeRegisterInterface()
   {
      return TesterPresentListenerMock::GetDelegatee().deInitializeAndDeRegisterInterface();
   }
   void onTesterPresent()
   {
      return TesterPresentListenerMock::GetDelegatee().deInitializeAndDeRegisterInterface();
   }
};

} // namespace udsservices

} // namespace extended

} // namespace vrteplugin

} // dia


#endif /* LIBS_DIA_VRTEPLUGIN_DCM_DIA_TESTERPRESENTLISTENER */


#endif /* CD4BD4E3_E76F_48CB_A460_01C255CB09A0 */
