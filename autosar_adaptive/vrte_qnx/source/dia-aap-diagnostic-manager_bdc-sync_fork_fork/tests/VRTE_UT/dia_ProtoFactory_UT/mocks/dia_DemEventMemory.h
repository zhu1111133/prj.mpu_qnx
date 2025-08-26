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
#ifndef DIA_COREPLUGIN_DEM_DEM_EVENT_MEMORY_H_INCLUDED
#define DIA_COREPLUGIN_DEM_DEM_EVENT_MEMORY_H_INCLUDED

#include <dia_DemEventMemoryConfiguration.h>

namespace dia {

namespace dem {

constexpr uint16_t DEM_MEMORY_KIND_ID { 0xFF00U };             //!< MemoryKindMask
constexpr uint16_t DEM_USER_DEFINED_MEMORY_ID { 0x0100U };     //!< MemoryID
constexpr uint8_t  DEM_PRIMARY_MEMORY_ID { 0x01U };            //!< Memory ID for primary

class EventMemory
{
public:
   EventMemory( std::unique_ptr<EventMemoryConfiguration> )
   {
   }

   virtual ~EventMemory()
   {
   }

   void snapshotDataCollected()
   {
   }

   void extendedDataCollected()
   {
   }
};

}

}

#endif
