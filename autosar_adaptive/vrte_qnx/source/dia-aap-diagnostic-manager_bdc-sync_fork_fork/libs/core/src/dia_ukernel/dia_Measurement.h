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
 * \copyright  (c) 2023 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */
#ifndef DIA_UKERNEL_DIA_MEASUREMENT_H_INCLUDED
#define DIA_UKERNEL_DIA_MEASUREMENT_H_INCLUDED
// project headers
#include <dia_core.h>

// 3rd library headers

// C++ standard library headers


namespace dia {

namespace ukernel {

class Measurement
{
public:
   Measurement() = delete;

   Measurement( UID f_measurementId )
      : m_measurementId{ f_measurementId }
   {
   }

   virtual ~Measurement()
   {
   }

   //! start the measurement for this measurement point. subclasses will know what to measure
   virtual void measure() = 0;

   virtual void trace() const = 0;

   UID getMeasurementId() const
   {
      return m_measurementId;
   }

protected:
   UID m_measurementId;
};

} // namespace ukernel

} // namespace dia

#endif // DIA_UKERNEL_DIA_MEASUREMENT_H_INCLUDED
