/*!
 * \file
 *
 * \brief      Mock for class ara::Runtime
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    mock
 *
 * \copyright  (c) 2021 Robert Bosch GmbH
 *
 * The reproduction, distribution and utilization of this file as
 * well as the communication of its contents to others without express
 * authorization is prohibited. Offenders will be held liable for the
 * payment of damages. All rights reserved in the event of the grant
 * of a patent, utility model or design.
 */

#ifndef ARA_RUNTIME_HPP_INCLUDED
#define ARA_RUNTIME_HPP_INCLUDED

#include <string>

namespace ara {

class Runtime
{
public:
   virtual ~Runtime( )
   {
   };
   static Runtime& GetInstance( const std::string& f_name = "dummy", const std::string& f_manifestFile = "" )
   {
      (void)f_name;
      (void)f_manifestFile;

      getInstance( );

      return *mpInstance;
   }

   static Runtime* getInstance( )
   {
      if ( mpInstance == nullptr )
      {
         mpInstance = new Runtime( );
      }

      return mpInstance;
   }

   static void deleteInstance( )
   {
      if ( mpInstance != nullptr )
      {
         delete mpInstance;
         mpInstance = nullptr;
      }
   }

   static Runtime* mpInstance;
};

} // namespace ara

#endif
