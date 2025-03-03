/*!
 * \file
 *
 * \brief      FitnessParameterListener
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_ucore
 *
 * \copyright  (c) 2022 Robert Bosch GmbH. All rights reserved.
 * \copyright  (c) 2023 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */
#ifndef DIA_UCORE_FITNESSPARAMETER_LISTENER_H_INCLUDED
#define DIA_UCORE_FITNESSPARAMETER_LISTENER_H_INCLUDED
// project headers
#include <dia_core.h>

// 3rd library headers

// C++ standard library headers


namespace dia {

namespace ukernel {

class MeteringPoint;

class FitnessParameterListener
{
public:
   virtual ~FitnessParameterListener()
   {
   }

   virtual void onFitnessParameterUpdate( UID f_meteringPointUid, UID f_baseUid, std::string f_name )
   {
      (void) f_meteringPointUid;
      (void) f_baseUid;
      (void) f_name;
   }

   virtual void onFitnessParameterUpdate( std::shared_ptr<MeteringPoint> f_meteringPoint_sp )
   {
      (void) f_meteringPoint_sp;
   }
};

} // namespace ukernel

} // namespace dia

#endif // DIA_UCORE_FITNESSPARAMETER_LISTENER_H_INCLUDED
