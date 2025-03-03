/*!
 * \file
 *
 * \brief CRbDiagMonitorWrapper class header
 *
 * \copyright (c) 2021 Robert Bosch GmbH. All rights reserved.
 */

#ifndef DIA_VRTEPLUGIN_RBDIAG_EVENTMANAGEMENT_CRBDIAGMONITORWRAPPER_H_
#define DIA_VRTEPLUGIN_RBDIAG_EVENTMANAGEMENT_CRBDIAGMONITORWRAPPER_H_

namespace dia {

namespace vrteplugin {

namespace rbdiag {

namespace eventmanagement {

//! CRbDiagMonitorWrapper encapsulates one monitor proxy handle from the ara::com CRbDiagMonitor service.
class CRbDiagMonitorWrapper
{
public:
   //! ctor
   CRbDiagMonitorWrapper()
   {
   }

   //! dtor
   ~CRbDiagMonitorWrapper()
   {
   }

   //! Method initMonitor triggers the application monitor to init anew via the ara::com CRbDiagMonitor service.

private:
   //! Method onMonitorAction informs about status changes (failed or passed).
   void onMonitorAction()
   {
   }
};

} // namespace eventmanagement

} // namespace rbdiag

} // namespace vrteplugin

} // namespace dia

#endif // include protection
