//! @copyright 2023 ETAS GmbH. All rights reserved.

#ifndef TESTS_VRTE_UT_MOCKS_ARA_DIAG_INTERNAL_CANCELNOTIFIER_H_INCLUDED
#define TESTS_VRTE_UT_MOCKS_ARA_DIAG_INTERNAL_CANCELNOTIFIER_H_INCLUDED

#include <cstdint>
#include <gmock/gmock.h>

#include <ara/diag/cancellation_handler.h>
#include <ara/core/pmr/safe_memory_resource.h>

namespace ara {

namespace diag {

namespace internal {

// Forward declaration
class CancelNotifier;

class CancelNotifierMockHelper
{
public:
   static CancelNotifierMockHelper& getInstance()
   {
      static CancelNotifierMockHelper instance {};

      return instance;
   }

   MOCK_METHOD( void, ctor, ( CancelNotifier&, uint32_t f_requestId, bool f_isAraCoreAllocator ) );
};

class CancelNotifier
{
public:
   CancelNotifier() = delete;

   CancelNotifier( const CancelNotifier& ) = delete;

   CancelNotifier( CancelNotifier&& ) = delete;


   template<typename _Alloc = std::allocator<void>>
   explicit CancelNotifier( uint32_t f_requestId, const _Alloc& f_allocator = _Alloc() )
   {
      (void) f_allocator;
      Initialize( f_requestId, std::integral_constant<bool, std::is_same<_Alloc, ara::core::pmr::polymorphic_allocator<void>>::value>{} );
   }

private:
   void Initialize( uint32_t f_requestId, std::true_type /* is_void_allocator */ )
   {
      CancelNotifierMockHelper::getInstance().ctor( *this, f_requestId, true );
   }

   void Initialize( uint32_t f_requestId, std::false_type /* is_void_allocator */ )
   {
      CancelNotifierMockHelper::getInstance().ctor( *this, f_requestId, false );
   }

public:
   //! @brief Destructor of class CancelNotifier
   //! @details default destructor
   virtual ~CancelNotifier() = default;

   //! \brief acquire CancellationHandler
   //! \details construct CancellationHandler using m_promise
   //! \return CancellationHandler related with CancelNotifier
   MOCK_METHOD( CancellationHandler, getCancellationHandler, ( ) );

   CancelNotifier& operator=( const CancelNotifier& ) = delete;

   // RULECHECKER_comment(1, 1, check_member_function_missing_const, "false positive, analyzed with PWI #42905", false);
   CancelNotifier& operator=( CancelNotifier&& ) = default;

   //! \brief update CancelNotifier
   //! \param[in] f_notifier - CancelNotifier that is moved from
   MOCK_METHOD( bool, checkAndUpdateCancelNotifierIfRequestIsNewer, ( CancelNotifier && f_notifier ) );

   //! \brief request notification
   //! \details issue related promise to call set_value()
   //! \param[in] f_requestId - Request ID for specifing notify target
   //! \return Result notification is done or not
   //! \retval true  - f_requestId is same as m_requestId, so issued notify
   //! \retval false - f_requestId is NOT same as m_requestId, so didnt issue notify
   MOCK_METHOD( bool, requestNotify, ( uint32_t f_requestId ) );

   //! \brief reinitialize request ID
   MOCK_METHOD( void, initRequestId, ( ) );
};

} // namespace internal

} // namespace diag

} //* namespace ara

#endif // TESTS_VRTE_UT_MOCKS_ARA_DIAG_INTERNAL_CANCELNOTIFIER_H_INCLUDED
