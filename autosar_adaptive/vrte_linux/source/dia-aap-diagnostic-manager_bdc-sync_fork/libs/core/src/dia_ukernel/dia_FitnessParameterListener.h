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
 */
#ifndef DIA_UCORE_FITNESSPARAMETER_LISTENER_H_INCLUDED
#define DIA_UCORE_FITNESSPARAMETER_LISTENER_H_INCLUDED

#include <dia_core.h>

namespace dia {

namespace ukernel {

class FitnessParameterListener
{
public:
   virtual ~FitnessParameterListener()
   {
   }

   virtual void onFitnessParameterUpdate( UID f_meteringPointUid, UID f_baseUid, std::string f_name ) = 0;
};

} // namespace ukernel

} // namespace dia

#endif // DIA_UCORE_FITNESSPARAMETER_LISTENER_H_INCLUDED
