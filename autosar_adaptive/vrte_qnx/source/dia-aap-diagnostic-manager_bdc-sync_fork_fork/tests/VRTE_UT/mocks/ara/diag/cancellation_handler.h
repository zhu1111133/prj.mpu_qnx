//! @copyright 2023 ETAS GmbH. All rights reserved.

#ifndef TESTS_VRTE_UT_MOCKS_ARA_DIAG_CANCELLATION_HANDLER_H_INCLUDED
#define TESTS_VRTE_UT_MOCKS_ARA_DIAG_CANCELLATION_HANDLER_H_INCLUDED

#include <functional>
#include <ara/core/promise.h>
#include <ara/core/future.h>

#include <gmock/gmock.h>

namespace ara {

namespace diag {

namespace internal {

// Forward declaration to protect access
class PrivateApi;

}

// Forward declaration
class CancellationHandler;

class CancellationHandlerMockHelper
{
public:
   static CancellationHandlerMockHelper& getInstance()
   {
      static CancellationHandlerMockHelper instance {};

      return instance;
   }

   MOCK_METHOD( void, ctor, ( CancellationHandler&, ara::core::Future<void> ) );
};

/**
 * @brief CancellationHandler contains a shared state if the processing should be canceled
 * @traceid{SWS_DM_00608}@tracestatus{draft}
 * @uptrace{RS_Diag_04169}
 */
class CancellationHandler final
{
public:

   /**
    * @brief Constructor of CancellationHandler cannot be used
    *
    * @traceid{SWS_DM_00609}@tracestatus{draft}
    * @uptrace{RS_Diag_04169}
    */
   CancellationHandler() = default; // Default constructor for easier use of mock

   /**
    * @brief Cancellation handler shall not be constructed from application code.
    */
   // RULECHECKER_comment(2, 1, check_cheap_to_copy_in_parameter, "PrivateApi is not copyable, see PWI #36646", false);
   // RULECHECKER_comment(1, 1, check_expensive_to_copy_in_parameter, "false positive, analyzed with PWI #25949", false);
   CancellationHandler( ara::core::Future<void> f_future, const ara::diag::internal::PrivateApi& )
   {
      CancellationHandlerMockHelper::getInstance().ctor( *this, std::move( f_future ) );
   }

   /**
    * @brief Move constructor of CancellationHandler
    *
    * @traceid{SWS_DM_00610}@tracestatus{draft}
    * @uptrace{RS_AP_00133}
    * @uptrace{RS_Diag_04169}
    */
   CancellationHandler( CancellationHandler&& ) noexcept = default;

   /**
    * @brief Copy constructor of CancellationHandler cannot be used
    *
    * @traceid{SWS_DM_00611}@tracestatus{draft}
    * @uptrace{RS_Diag_04169}
    */
   CancellationHandler( const CancellationHandler& ) = delete;

   /**
    * @brief Destructor of CancellationHandler
    */
   ~CancellationHandler() noexcept = default;

   /**
    * @brief Move assignment operator of CancellationHandler
    *
    * @traceid{SWS_DM_00612}@tracestatus{draft}
    * @uptrace{RS_AP_00133}
    * @uptrace{RS_Diag_04169}
    */
   CancellationHandler& operator=( CancellationHandler&& ) noexcept = default;

   /**
    * @brief Copy assignment operator of CancellationHandler cannot be used
    *
    * @traceid{SWS_DM_00613}@tracestatus{draft}
    * @uptrace{RS_Diag_04169}
    */
   CancellationHandler& operator=( const CancellationHandler& ) = delete;

   /**
    * @brief Returns true in if the diagnostic service execution is cancelled in DM.
    *
    * @traceid{SWS_DM_00614}@tracestatus{draft}
    * @uptrace{RS_Diag_04169}
    */
   bool IsCanceled() const;

   /**
    * @brief Regisering a notifier function which is called if the diagnostic service execution is canceled in DM.
    *
    * @traceid{SWS_DM_00615}@tracestatus{draft}
    * @uptrace{RS_Diag_04169}
    */
   // RULECHECKER_comment(1, 1, check_expensive_to_copy_in_parameter, "false positive, analyzed with PWI #25949", false);
   void SetNotifier( std::function<void (void)> notifier );
};

}  // namespace diag

}  // namespace ara

#endif // TESTS_VRTE_UT_MOCKS_ARA_DIAG_CANCELLATION_HANDLER_H_INCLUDED
