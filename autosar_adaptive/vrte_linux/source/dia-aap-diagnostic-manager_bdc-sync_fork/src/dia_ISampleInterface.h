/*
 * dia_ISampleInterface.h
 *
 *  Created on: Jul 23, 2018
 *      Author: gib2hi
 */

#ifndef DIA_ISAMPLEINTERFACE_H_
#define DIA_ISAMPLEINTERFACE_H_


#define IID_SAMPLE_INTERFACE   ( (IID) 0x3a7f358e ) // {BB6C8EF7-9265-4DC7-A236-1141335C09C1}


//#ifndef __INCLUDED_DIA_COMMON__
//#include <common/framework/application/dia_common.h>
//#endif
#include <dia_core.h>
//#include "dia_Listener.h"

//#ifndef __INCLUDED_DIA_INTERFACES__
//#include <common/interfaces/dia_interfaces.h>
//#endif

namespace dia {

class ISampleInterface
{
   DIA_DECL_INTERFACE_IID( IID_SAMPLE_INTERFACE )
//   DIA_DECL_INTERFACE_VERSION_MAJOR_MINOR(1,0)

public:
   virtual tDiaResult doSomething( void ) = 0;

protected:
   //! virtual base class destructor
   virtual ~ISampleInterface()
   {
   }
};

}

#endif /* DIA_ISAMPLEINTERFACE_H_ */
