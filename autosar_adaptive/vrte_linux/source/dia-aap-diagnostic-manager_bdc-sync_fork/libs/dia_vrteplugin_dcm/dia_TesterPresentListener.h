/*!
 * \file     dia_TesterPresentListener.h
 *
 * \brief    TesterPresentListener  class header
 *
 * \details
 *
 * \component Diagnostics
 *
 * \ingroup dia_vrte_dcm
 *
 * \copyright (c) 2023 ETAS GmbH. All rights reserved.
 */


#ifndef LIBS_DIA_VRTEPLUGIN_DCM_DIA_TESTERPRESENTLISTENER
#define LIBS_DIA_VRTEPLUGIN_DCM_DIA_TESTERPRESENTLISTENER


#include <ara/diag/internal/testerpresenteventinterface_skeleton.h>
#include "dia_ITesterPresentListener.h"
#include <dia_core.h>
namespace dia {

class TesterPresentListener
   : public dia::ITesterPresentListener
{
   std::unique_ptr<ara::diag::internal::skeleton::TesterPresentEventInterfaceSkeleton> uptrTesterPresentEventInterfaceSkeleton;
public:
   TesterPresentListener();
   ~TesterPresentListener();
   void initializeAndRegisterInterface();
   void deInitializeAndDeRegisterInterface();
   virtual void onTesterPresent( ) override;
};

}


#endif /* LIBS_DIA_VRTEPLUGIN_DCM_DIA_TESTERPRESENTLISTENER */
