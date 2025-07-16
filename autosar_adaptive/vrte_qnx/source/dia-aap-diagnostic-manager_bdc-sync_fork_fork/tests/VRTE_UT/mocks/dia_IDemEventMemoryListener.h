//! @copyright 2020-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.

#ifndef TEST_VRTE_UT_MOCKS_DIA_IDEMEVENTMEMORYLISTENER_H_
#define TEST_VRTE_UT_MOCKS_DIA_IDEMEVENTMEMORYLISTENER_H_

#include "gmock/gmock.h"
#include <vector>
#include <dia_DemEventRecord.h>
#include <memory>

namespace dia {

namespace dem {

class IDemEventMemoryListener
{
public:
   //! Listener: Will be called if the complete Event Memory was cleared
   //!
   //! \param[in] f_memID -- Memory for which the clear call was executed
   virtual void onEventMemoryClear( const uint16_t f_memID )                                                                                 = 0;
   virtual void onEventMemoryClear( const uint16_t f_memID, std::vector<std::shared_ptr<const dia::dem::EventRecord>>& f_clearedRecordsVev ) = 0;
   virtual void onSetControlDTC( const uint16_t f_memID, const uint8_t f_controlType, const uint8_t f_PrevControlType )                      = 0;
   virtual void onGetFaultDetectionCounter( dem::EventRecord const* f_eventRecord_p, int8_t& f_outFDC )                                      = 0;

protected:
   //! virtual base class destructor
   virtual ~IDemEventMemoryListener()
   {
   }
};

}

}
#endif /* TEST_VRTE_UT_MOCKS_DIA_IDEMEVENTMEMORYLISTENER_H_ */
