/**
 * @swcomponent resource-monitor
 * @{
 * @file MemoryMonitor.h
 * @brief This header file contains class and methods for performing the Actions when memory threshold is reached
 * @copyright (C) 2023 Robert Bosch GmbH.
 *            The reproduction, distribution and utilization of this file as
 *            well as the communication of its contents to others without express
 *            authorization is prohibited. Offenders will be held liable for the
 *            payment of damages. All rights reserved in the event of the grant
 *            of a patent, utility model or design.
 * @}
 */

#ifndef _HWMON_MEMORY_MONITOR_H_
#define _HWMON_MEMORY_MONITOR_H_ /*PRQA S 5003, 0204 , 4079 EOF*/

#include <string>
#include <pthread.h>
#include "Object.h"

namespace bosch {
namespace hwmonitor {

inline uint64_t blockSize(uint64_t blocksize, int32_t *level = nullptr)
{
   uint64_t b = blocksize;
   int32_t n = 0;
   while (b / 1024 > 0) {
      b = b / 1024;
      n++;
   }

   if ( level != nullptr ) {
      *level = n;
   }

   return b;
}

/**
 * Abstract class for MemoryMonitor class to support unit testing using gtest framework
 *
 */
class IMemoryMonitor
{
public:
   virtual ~IMemoryMonitor() = default;
   virtual bool initialize(uint64_t threshold) = 0;
   virtual void release() = 0;
   virtual void actionHandlerThreadFunction() = 0;
};

/**
 * Implementation of MemoryMonitor class
 *
 * MemoryMonitor is responsible for performing action corresponding
 * to the threshold
 *
 */
class MemoryMonitor: public common::HWMObject, public IMemoryMonitor
{
public:
   MemoryMonitor();
   ~MemoryMonitor() override = default;
   bool initialize(uint64_t threshold) override;
   void release() override;
   void actionHandlerThreadFunction() override;

protected:
   static void * threadRun(void *);

private:
   bool _stop;
   int32_t _freeMemActionID;
   int32_t _chid;
   int32_t _coid;
   uint64_t _threshold;
   pthread_t _actionHandlerThread;
   ssize_t _watchId;

   DISABLE_COPY(MemoryMonitor)
};

}
}
#endif /* _HWMON_MEMORY_MONITOR_H_ */
