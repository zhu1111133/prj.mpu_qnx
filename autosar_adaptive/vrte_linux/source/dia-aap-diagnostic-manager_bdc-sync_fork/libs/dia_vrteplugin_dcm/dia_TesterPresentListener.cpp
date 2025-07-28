/*!
 * \file      dia_TesterPresentListener.cpp
 *
 * \brief     TesterPresentListener class
 *
 * \details
 *
 * \component Diagnostics
 *
 * \ingroup dia_vrte_dcm
 *
 * \copyright (c) 2023 ETAS GmbH. All rights reserved.
 */


#include "dia_TesterPresentListener.h"
#include <dia_InterfaceManager.h>

namespace dia {

void TesterPresentListener::deInitializeAndDeRegisterInterface()
{
   DIA_TR_SCOPE();
   ukernel::unsetInterfaceListener(this);
   if(uptrTesterPresentEventInterfaceSkeleton )
   {
      uptrTesterPresentEventInterfaceSkeleton->StopOfferService();
      uptrTesterPresentEventInterfaceSkeleton.reset( nullptr );
   }
}

TesterPresentListener::TesterPresentListener()
{
   DIA_TR_SCOPE();
}

TesterPresentListener::~TesterPresentListener()
{
   DIA_TR_SCOPE();
}

void TesterPresentListener::initializeAndRegisterInterface()
{
   DIA_TR_SCOPE();
   uptrTesterPresentEventInterfaceSkeleton = std::make_unique<ara::diag::internal::skeleton::TesterPresentEventInterfaceSkeleton>("dia_daemon_TesterPresentEvent");
   uptrTesterPresentEventInterfaceSkeleton->OfferService();
   ukernel::setInterface(this);
}
void TesterPresentListener::onTesterPresent( )
{
   DIA_TR_SCOPE();
   ara::diag::internal::TesterPresentType val;
   val.isFunctional = true;
   uptrTesterPresentEventInterfaceSkeleton->TesterPresentEvent.Send(val);
   DIA_TR_INF("Tester Present Event triggered.");
}

} // namespace dia
