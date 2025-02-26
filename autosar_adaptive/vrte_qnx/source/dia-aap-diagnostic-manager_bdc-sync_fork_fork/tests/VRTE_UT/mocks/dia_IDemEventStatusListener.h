#ifndef TEST_VRTE_UT_MOCKS_DIA_IDEMEVENTSTATUSLISTENER_H_
#define TEST_VRTE_UT_MOCKS_DIA_IDEMEVENTSTATUSLISTENER_H_

#include "gmock/gmock.h"
#include <vector>
#include <dia_DemEventRecord.h>

namespace dia {

namespace dem {

class IDemEventStatusListener
{
public:
   //! triggered when the status of the bits are changed
   virtual void onEventStatusChanged( EventRecord const& pEventRecord, uint8_t const newStatus, uint8_t const oldStatus ) = 0;

   //! sends the list of changed event records when the status of the bits are changed
   virtual void onSendChangedEventRecords( uint16_t const f_memID, std::vector<std::shared_ptr<EventRecord>> const& f_changedRecords ) = 0;

protected:
   //! virtual base class destructor
   virtual ~IDemEventStatusListener()
   {
   }
};

class IDemEventStatusListenerImpl
   : public IDemEventStatusListener
{
public:
   //! triggered when the status of the DTC changes
   void onEventStatusChanged( EventRecord const& /*pEventRecord*/, uint8_t const /*newStatus*/, uint8_t const /*oldStatus*/ ) override
   {
   }

   //! sends the list of changed event records when the status of the bits are changed
   void onSendChangedEventRecords( uint16_t const /*f_memID*/, std::vector<std::shared_ptr<EventRecord>> const& /*f_changedRecords*/ ) override
   {
   }

protected:
   //! virtual base class destructor
   virtual ~IDemEventStatusListenerImpl()
   {
   }
};

} // namespace dem

} // namespace dia


#endif /* TEST_VRTE_UT_MOCKS_DIA_IDEMEVENTSTATUSLISTENER_H_ */
