/*!
 * \file
 *
 * \brief
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup
 *
 * \copyright  (c) 2018-2020 Robert Bosch GmbH
 *
 * The reproduction, distribution and utilization of this file as
 * well as the communication of its contents to others without express
 * authorization is prohibited. Offenders will be held liable for the
 * payment of damages. All rights reserved in the event of the grant
 * of a patent, utility model or design.
 */

#ifndef DIA_PROTOFACTORY_H_
#define DIA_PROTOFACTORY_H_

#include <dia_Factory.h>

namespace dia {

class ProtoFactory
   : public ukernel::Factory
{
public:
   ProtoFactory( void )
   {
   }

   ProtoFactory( std::string const& )
   {
   }

   virtual ~ProtoFactory()
   {
   }

   tDiaResult makeConfigurations()
   {
      return DIA_SUCCESS;
   }
};

}

#endif /* DIA_PROTOFACTORY_H_ */
