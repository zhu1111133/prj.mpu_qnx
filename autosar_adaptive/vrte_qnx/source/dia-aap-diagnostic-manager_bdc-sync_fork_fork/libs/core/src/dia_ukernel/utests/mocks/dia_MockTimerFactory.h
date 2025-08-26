/*!
 * \file
 *
 * \brief
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_ucore_UT
 *
 * \copyright  (c) 2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */
#ifndef DIA_UCORE_DIA_MOCK_TIMER_FACTORY_H_INCLUDED
#define DIA_UCORE_DIA_MOCK_TIMER_FACTORY_H_INCLUDED

// project headers
#include <dia_ITimerFactory.h>
#include <dia_MockTimer.h>

namespace dia {

namespace ukernel {

class MockTimerFactory
   : public ITimerFactory
{
public:
   //! class constructor
   MockTimerFactory()
      : m_mockTimer_sp( std::make_shared<MockTimer>() )
   {
   }

   //! class destructor
   ~MockTimerFactory() override = default;

   //! create a timer
   std::shared_ptr<Timer> create() override
   {
      if( m_returnNullptr )
      {
         return nullptr;
      }
      else if( m_createMockTimer )
      {
         return m_mockTimer_sp;
      }
      else
      {
         return std::make_shared<Timer>();
      }
   }

   void reset()
   {
      m_returnNullptr = false;
   }

   void setReturnNullptr( bool f_value )
   {
      m_returnNullptr = f_value;
   }

   void setCreateMockTimer( bool f_value )
   {
      m_createMockTimer = f_value;
   }

   std::shared_ptr<MockTimer> getMockTimer()
   {
      return m_mockTimer_sp;
   }

private:
   bool                       m_returnNullptr { false };
   bool                       m_createMockTimer { false };
   std::shared_ptr<MockTimer> m_mockTimer_sp { nullptr };
};

} // namespace ukernel

} // namespace dia


#endif // DIA_UCORE_DIA_MOCK_TIMER_FACTORY_H_INCLUDED
