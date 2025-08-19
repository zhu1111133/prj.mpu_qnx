//! @copyright 2024 ETAS GmbH. All rights reserved.

#include "dia_TesterPresentListener.h"

namespace dia {

namespace vrteplugin {

namespace extended {

namespace udsservices {

void TesterPresentListener::deInitializeAndDeRegisterInterface()
{
   DIA_TR_SCOPE();
   dia::ukernel::unsetInterfaceListener( this );

   if( uptrTesterPresentEventInterfaceSkeleton )
   {
      uptrTesterPresentEventInterfaceSkeleton->StopOfferService();
      uptrTesterPresentEventInterfaceSkeleton.reset( nullptr );
   }
   else
   {
      DIA_TR_ERR( "TesterPresentListener::deInitializeAndDeRegisterInterface : uptrTesterPresentEventInterfaceSkeleton is nullptr" );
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
   uptrTesterPresentEventInterfaceSkeleton = std::make_unique<ara::diag::internal::skeleton::TesterPresentEventInterfaceSkeleton>( ara::com::InstanceIdentifier("100") );

   if( uptrTesterPresentEventInterfaceSkeleton )
   {
      uptrTesterPresentEventInterfaceSkeleton->OfferService();
   }
   else
   {
      DIA_TR_ERR( "TesterPresentListener::initializeAndRegisterInterface : uptrTesterPresentEventInterfaceSkeleton is nullptr" );
   }
   dia::ukernel::setInterface( this );
}

void TesterPresentListener::onTesterPresent()
{
   DIA_TR_SCOPE();
   ara::diag::internal::TesterPresentType val;
   val.isFunctional = true;

   if( uptrTesterPresentEventInterfaceSkeleton )
   {
      uptrTesterPresentEventInterfaceSkeleton->TesterPresentEvent.Send( val );
      DIA_TR_INF( "TesterPresentListener::onTesterPresent: Tester Present Event triggered." );
   }
   else
   {
      DIA_TR_ERR( "TesterPresentListener::onTesterPresent : uptrTesterPresentEventInterfaceSkeleton is nullptr" );
   }
}

} // namespace udsservices

} // namespace extended

} // namespace vrteplugin

}    // namespace dia
