//! @copyright 2023 ETAS GmbH. All rights reserved.

#ifndef LIBS_RB_DIAG_SRC_CANCEL_NOTIFIER_H_
#define LIBS_RB_DIAG_SRC_CANCEL_NOTIFIER_H_

#include <ara/core/future.h>
#include <ara/core/promise.h>
#include <ara/core/result.h>
#include <ara/diag/cancellation_handler.h>

namespace ara {

namespace diag {

namespace internal {

class CancelNotifier
{
public:
   CancelNotifier() = delete;

   CancelNotifier( const CancelNotifier& ) = delete;

   CancelNotifier( CancelNotifier&& ) = delete;

   //! \brief construct CancelNotify with requestId
   //! \details construct instane with requestId
   //! \param[in] f_requestId - Request ID for specifing notify target
   explicit CancelNotifier( uint32_t f_requestId );

   /**
    * @brief Destructor of class CancelNotifier
    * @details default destructor
    */
   virtual ~CancelNotifier();

   //! \brief acquire CancellationHandler
   //! \details construct CancellationHandler using m_promise
   //! \return CancellationHandler related with CancelNotifier
   CancellationHandler getCancellationHandler( void );

   CancelNotifier& operator=( const CancelNotifier& ) = delete;

   // RULECHECKER_comment(1, 1, check_member_function_missing_const, "false positive, analyzed with PWI #42905", false);
   CancelNotifier& operator=( CancelNotifier&& ) = default;

   //! \brief update CancelNotifier
   //! \param[in] f_notifier - CancelNotifier that is moved from
   void updateCancelNotifierIfRequestIsNewer( CancelNotifier&& f_notifier );

   //! \brief acquire requestId
   //! \details return m_requestId
   //! \return requestId related with CancelNotifier
   uint32_t getRequestId( void ) const;

   //! \brief request notification
   //! \details issue related promise to call set_value()
   //! \param[in] f_requestId - Request ID for specifing notify target
   //! \return Result notification is done or not
   //! \retval true  - f_requestId is same as m_requestId, so issued notify
   //! \retval false - f_requestId is NOT same as m_requestId, so didnt issue notify
   bool requestNotify( uint32_t f_requestId );

private:
   bool isRequestIdNewer( std::uint32_t f_requestId ) const;

   //! \brief evaluate CancelNotifier is valid
   //! \details evaluate CanelNotifier.m_requestId is 0 or NOT
   //! \return Result of evaluation
   //! \retval true  - m_requestId is NOT 0U ( = valid )
   //! \retval false - m_requestId is 0U (= invalid )
   bool isValid( void ) const;
   void cancel();

   std::uint32_t            m_requestId;
   ara::core::Promise<void> m_promise;
};

} /* namespace internal */

} /* namespace diag */

} /* namespace ara */

#endif
