//! @copyright 2018-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.

#ifndef TESTS_VRTE_UT_DIA_PROTOFACTORY_UT_MOCKS_DIA_DEMEVENTMEMORYMANAGER_H_INCLUDED
#define TESTS_VRTE_UT_DIA_PROTOFACTORY_UT_MOCKS_DIA_DEMEVENTMEMORYMANAGER_H_INCLUDED

#include <dia_DemEventMemory.h>

namespace dia {

namespace dem {

class EventMemoryManager
{
public:
   EventMemoryManager()
   {
   }

   virtual ~EventMemoryManager()
   {
   }

   tDiaResult addEventMemory( std::shared_ptr<dem::EventMemory> const )
   {
      return dia::DIA_SUCCESS;
   }

   tDiaResult readConfig( std::vector<std::string> const& )
   {
      return dia::DIA_SUCCESS;
   }

   static EventMemoryManager* getInstance()
   {
      if( mpInstance == nullptr )
      {
         mpInstance = new EventMemoryManager();
      }

      return mpInstance;
   }

   static void deleteInstance()
   {
      if( mpInstance != nullptr )
      {
         delete mpInstance;
         mpInstance = nullptr;
      }
   }

   static EventMemoryManager* mpInstance;
};

EventMemoryManager* getInstanceOfEventMemoryManager();
void releaseInstanceOfEventMemoryManager();

} // namespace dem

} // namespace dia

#endif // TESTS_VRTE_UT_DIA_PROTOFACTORY_UT_MOCKS_DIA_DEMEVENTMEMORYMANAGER_H_INCLUDED
