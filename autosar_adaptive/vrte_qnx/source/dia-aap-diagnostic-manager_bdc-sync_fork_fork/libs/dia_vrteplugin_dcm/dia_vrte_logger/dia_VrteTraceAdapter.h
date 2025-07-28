/*
 * dia_VrteTraceAdapter.h
 *
 *  Created on: 31.05.2019
 *      Author: AJM6ABT
 */

#ifndef LIB_DIA_VRTEPLUGIN_DCM_DIA_VRTE_LOGGER_DIA_VRTETRACEADAPTER_H_
#define LIB_DIA_VRTEPLUGIN_DCM_DIA_VRTE_LOGGER_DIA_VRTETRACEADAPTER_H_

#include <dia_core.h>
#include <dia_Adapter.h>

namespace dia {

class dia_VrteTraceAdapter
   : public ukernel::Adapter
{
public:
   dia_VrteTraceAdapter();

   ~dia_VrteTraceAdapter() override
   {
   }

   tDiaResult setup() override;
   tDiaResult shutdown() override;

   tDiaResult install() override;
   tDiaResult deinstall() override;

   tDiaResult activate() override;
   tDiaResult deactivate() override;
};

} /* namespace dia */

#endif /* LIB_DIA_VRTEPLUGIN_DCM_DIA_VRTE_LOGGER_DIA_VRTETRACEADAPTER_H_ */
