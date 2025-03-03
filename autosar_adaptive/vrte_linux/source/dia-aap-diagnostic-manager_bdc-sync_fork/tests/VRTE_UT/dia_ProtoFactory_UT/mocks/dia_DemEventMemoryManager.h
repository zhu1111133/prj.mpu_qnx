/*!
 * \file
 *
 * \brief
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_VRTE_UT
 *
 * \copyright  (c) 2018-2021 Robert Bosch GmbH. All rights reserved.
 */
#ifndef DIA_COREPLUGIN_DEM_BASE_DEM_EVENT_MEMORY_MANAGER_H_INCLUDED
#define DIA_COREPLUGIN_DEM_BASE_DEM_EVENT_MEMORY_MANAGER_H_INCLUDED

#include <dia_DemEventMemory.h>

namespace dia {
namespace dem {

class EventMemoryManager
{
public:
   EventMemoryManager() {}
   virtual ~EventMemoryManager() {}

   tDiaResult addEventMemory(std::shared_ptr<dem::EventMemory> const) { return dia::DIA_SUCCESS; }
   tDiaResult readConfig( std::vector<std::string> const& ) { return dia::DIA_SUCCESS; }

   static EventMemoryManager* getInstance() {
       if(mpInstance == nullptr) {
           mpInstance = new EventMemoryManager();
       }
       return mpInstance;
   }
   static EventMemoryManager *mpInstance;

};

EventMemoryManager* getInstanceOfEventMemoryManager();

} // namespace dem
} // namespace dia

#endif
