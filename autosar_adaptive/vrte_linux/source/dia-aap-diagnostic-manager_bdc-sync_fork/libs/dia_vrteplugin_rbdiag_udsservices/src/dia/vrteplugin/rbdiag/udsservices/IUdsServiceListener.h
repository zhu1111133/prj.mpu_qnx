/*!
 * \file   IUdsServiceListener.h
 *
 * \class  IUdsServiceListener
 *
 * \brief  Listener interface for UDS Service Interfaces
 *
 * \ingroup  dia_vrteplugin_dcm
 *
 * \copyright  (c) 2018-2019 Robert Bosch GmbH
 *
 * The reproduction, distribution and utilization of this file as
 * well as the communication of its contents to others without express
 * authorization is prohibited. Offenders will be held liable for the
 * payment of damages. All rights reserved in the event of the grant
 * of a patent, utility model or design.
 */

#ifndef __INCLUDED_DIA_UDS_SERVICE_LISTENER_H_
#define __INCLUDED_DIA_UDS_SERVICE_LISTENER_H_

#include <bosch/vrte/dia/rb_diag_udsservices/ServiceResponse.h>

namespace dia {

namespace vrteplugin {

namespace rbdiag {

namespace udsservices {

class IUdsServiceListener
{
public:
   virtual void onServiceResponse( bosch::vrte::dia::rb_diag_udsservices::ServiceResponse ) = 0;

protected:
   virtual ~IUdsServiceListener() = default;
};

} // namespace udsservices

} // namespace rbdiag

} // namespace vrteplugin

} // namespace dia

#endif // include protection
