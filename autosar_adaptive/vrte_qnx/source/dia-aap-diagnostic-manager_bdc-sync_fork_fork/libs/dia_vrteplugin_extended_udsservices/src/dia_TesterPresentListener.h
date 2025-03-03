//! @copyright 2024 ETAS GmbH. All rights reserved.

#ifndef LIBS_DIA_VRTEPLUGIN_DCM_DIA_TESTERPRESENTLISTENER
#define LIBS_DIA_VRTEPLUGIN_DCM_DIA_TESTERPRESENTLISTENER


#include <ara/diag/internal/testerpresenteventinterface_skeleton.h>
#include "dia_ITesterPresentListener.h"
#include <dia_InterfaceManager.h>
#include <dia_core.h>

namespace dia {

namespace vrteplugin {

namespace extended {

namespace udsservices {

class TesterPresentListener
   : public dia::vrteplugin::extended::udsservices::ITesterPresentListener
{
   std::unique_ptr<ara::diag::internal::skeleton::TesterPresentEventInterfaceSkeleton> uptrTesterPresentEventInterfaceSkeleton;
public:
   TesterPresentListener();

   ~TesterPresentListener();

   void initializeAndRegisterInterface();
   void deInitializeAndDeRegisterInterface();
   virtual void onTesterPresent() override;
};

} // namespace udsservices

} // namespace extended

} // namespace vrteplugin

} // namespace dia


#endif /* LIBS_DIA_VRTEPLUGIN_DCM_DIA_TESTERPRESENTLISTENER */
