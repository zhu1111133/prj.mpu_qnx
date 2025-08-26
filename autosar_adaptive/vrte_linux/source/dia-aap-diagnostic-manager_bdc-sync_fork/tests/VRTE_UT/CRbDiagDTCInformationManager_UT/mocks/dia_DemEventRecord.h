/*
 * dia_DemEventRecord.h
 *
 *  Created on: 25.02.2020
 *      Author: upi2si
 */

#ifndef DIA_PLUGIN_DEM_DEM_EVENT_RECORD_H_INCLUDED
#define DIA_PLUGIN_DEM_DEM_EVENT_RECORD_H_INCLUDED

#include "gmock/gmock.h"

namespace dia {

namespace dem {

class UDSStatus
{
public:
   uint8_t statusBits = 0U;
   UDSStatus()
   {
   };
   uint8_t getStatus() const
   {
      return statusBits;
   }
};

class EventRecord
{
   uint32_t mITC;
public:
   EventRecord()
   {
   };
   MOCK_CONST_METHOD0( getITC, uint32_t() );
   MOCK_CONST_METHOD0( getDTC, uint32_t() );
   MOCK_CONST_METHOD0( getStatus, UDSStatus() );
};

}

}

#endif /* DIA_PLUGIN_DEM_DEM_EVENT_RECORD_H_INCLUDED */
