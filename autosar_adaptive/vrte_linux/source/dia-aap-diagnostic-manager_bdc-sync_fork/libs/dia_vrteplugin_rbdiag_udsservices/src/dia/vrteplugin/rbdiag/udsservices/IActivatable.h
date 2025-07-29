/*
 * IActivatable.h
 *
 *  Created on: 06.08.2020
 *      Author: SOG1WA3
 */

#ifndef LIBS_DIA_VRTEPLUGIN_RBDIAG_UDSSERVICES_SRC_DIA_VRTEPLUGIN_RBDIAG_UDSSERVICES_IACTIVATABLE_H_
#define LIBS_DIA_VRTEPLUGIN_RBDIAG_UDSSERVICES_SRC_DIA_VRTEPLUGIN_RBDIAG_UDSSERVICES_IACTIVATABLE_H_

#include <dia_types.h>

namespace dia {

namespace vrteplugin {

namespace rbdiag {

namespace udsservices {

class IActivatable
{
public:
   virtual ~IActivatable()
   {
   }

   virtual dia::tDiaResult activate()   = 0;
   virtual dia::tDiaResult deactivate() = 0;
};

} // namespace udsservices

} // namespace rbdiag

} // namespace vrteplugin

} // namespace dia

#endif // include protection
