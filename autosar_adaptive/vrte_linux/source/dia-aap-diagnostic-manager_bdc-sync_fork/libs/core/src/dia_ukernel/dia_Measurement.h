/*!
 * \file
 *
 * \brief      Measurement
 *
 * \details    Abstract base class for measurements.
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_ucore
 *
 * \copyright  (c) 2022 Robert Bosch GmbH. All rights reserved.
 */
#ifndef LIBS_CORE_SRC_DIA_UKERNEL_DIA_MEASUREMENT_H_
#define LIBS_CORE_SRC_DIA_UKERNEL_DIA_MEASUREMENT_H_

#include <dia_core.h>

namespace dia {

namespace ukernel {

class Measurement
{
public:
   Measurement()
   {
   }

   virtual ~Measurement()
   {
   }

   //! start the measurement for this measurement point. subclasses will know what to measure
   virtual void measure() = 0;

   virtual void trace() = 0;
};

} // namespace ukernel

} // namespace dia

#endif /* LIBS_CORE_SRC_DIA_UKERNEL_DIA_MEASUREMENT_H_ */
