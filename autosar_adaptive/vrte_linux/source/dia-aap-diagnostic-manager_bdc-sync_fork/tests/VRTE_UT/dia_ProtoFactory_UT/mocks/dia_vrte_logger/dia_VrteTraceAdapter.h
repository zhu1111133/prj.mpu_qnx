#ifndef LIB_DIA_VRTEPLUGIN_DCM_DIA_VRTE_LOGGER_DIA_VRTETRACEADAPTER_H_
#define LIB_DIA_VRTEPLUGIN_DCM_DIA_VRTE_LOGGER_DIA_VRTETRACEADAPTER_H_

#include <dia_core.h>
#include <dia_Adapter.h>

namespace dia {

class dia_VrteTraceAdapter
   : public ukernel::Adapter
{
public:
   dia_VrteTraceAdapter()
      : Adapter( "dia_VrteTraceAdapter" )
   {
   }

   ~dia_VrteTraceAdapter() override
   {
   }

   tDiaResult setup() override
   {
      return dia::DIA_SUCCESS;
   }

   tDiaResult shutdown() override
   {
      return dia::DIA_SUCCESS;
   }

   tDiaResult install() override
   {
      return dia::DIA_SUCCESS;
   }

   tDiaResult deinstall() override
   {
      return dia::DIA_SUCCESS;
   }

   tDiaResult activate() override
   {
      return dia::DIA_SUCCESS;
   }

   tDiaResult deactivate() override
   {
      return dia::DIA_SUCCESS;
   };
};

} /* namespace dia */

#endif
