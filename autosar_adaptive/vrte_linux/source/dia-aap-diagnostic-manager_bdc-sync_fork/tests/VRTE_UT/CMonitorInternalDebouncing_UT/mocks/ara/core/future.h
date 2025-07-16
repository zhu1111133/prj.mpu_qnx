#ifndef APD_ARA_CORE_FAKE_FUTURE_HPP_
#define APD_ARA_CORE_FAKE_FUTURE_HPP_

#include <chrono>
#include <future>
#include <system_error>
#include <cassert>

#include <ara/core/error_code.h>
#include <ara/core/result.h>
#include <ara/core/core_error_domain.h>
#include <ara/core/exception.h>


namespace ara {

namespace core {

namespace internal {

struct State // only used here and in promise
{
   typedef std::shared_ptr<State> Ptr;
};

} /* namespace internal */


template<typename, typename>
class Promise;

enum class future_status : uint8_t
{
   kReady = 1, ///< the shared state is ready
   kTimeout,   ///< the shared state did not become ready before the specified timeout has passed
};

enum class future_errc : int32_t
{
   broken_promise = 128,
   future_already_retrieved,
   promise_already_satisfied,
   no_state,
};


class FutureException
   : public Exception
{
public:
   explicit FutureException( ErrorCode&& err ) noexcept
      : Exception( std::move( err ) )
   {
   }
};

class FutureErrorDomain
   : public ErrorDomain
{
   constexpr static ErrorDomain::IdType kId = 0x029f881224e61118LL;

public:
   using Errc      = future_errc;
   using Exception = FutureException;

   constexpr FutureErrorDomain() noexcept
      : ErrorDomain( kId )
   {
   }

   char const* Name() const noexcept override
   {
      return "Future";
   }

   char const* Message( ErrorDomain::CodeType errorCode ) const noexcept override
   {
      Errc const code = static_cast<Errc>( errorCode );

      switch( code )
      {
         case Errc::broken_promise:

            return "broken promise";

         case Errc::future_already_retrieved:

            return "future already retrieved";

         case Errc::promise_already_satisfied:

            return "promise already satisfied";

         case Errc::no_state:

            return "no state associated with this future";

         default:

            return "unknown future error";
      }
   }

   void ThrowAsException( ErrorCode const& errorCode ) const noexcept( false ) override
   {
      ThrowOrTerminate<Exception>( errorCode );
   }
};


namespace internal {

constexpr FutureErrorDomain g_futureErrorDomain;

}

inline constexpr ErrorDomain const& GetFutureErrorDomain()
{
   return internal::g_futureErrorDomain;
}

inline constexpr ErrorCode MakeErrorCode( FutureErrorDomain::Errc code, ErrorDomain::SupportDataType data, char const* = "" )
{
   return ErrorCode( static_cast<ErrorDomain::CodeType>( code ), GetFutureErrorDomain(), data );
}

inline std::ostream& operator<<( std::ostream& out, FutureException const& ex )
{
   return( out << "FutureException: " << ex.Error() << " (" << ex.what() << ")" );
}

template<typename T, typename E = ErrorCode>
class Future
{
   using R = Result<T, E>;

public:
   /// Alias type for T
   using ValueType = T;
   /// Alias type for the Promise type collaborating with this Future type
   using PromiseType = Promise<T, E>;
   /// Alias type for the FutureStatus type
   using Status = future_status;


   Future() noexcept = default;


   ~Future()
   {
   }

   Future( Future const& ) = delete;

   Future& operator=( Future const& ) = delete;

   // for UT
   Future( Future&& other, std::future_status fs ) noexcept
      : delegate_future_( std::move( other.delegate_future_ ) ),
        extra_state_( std::move( other.extra_state_ ) ),
        m_future_status( fs )
   {
   }

   Future( Future&& other ) noexcept
      : delegate_future_( std::move( other.delegate_future_ ) ),
        extra_state_( std::move( other.extra_state_ ) ),
        m_future_status( std::move( other.m_future_status ) )
   {
   }

   Future& operator=( Future&& other ) noexcept
   {
      delegate_future_ = std::move( other.delegate_future_ );
      extra_state_     = std::move( other.extra_state_ );
      m_future_status  = std::move( other.m_future_status );

      return *this;
   }

   R GetResult()
   {
      try {
         return delegate_future_.get();
      } catch( std::future_error const& ex ) {
         std::error_code const& ec = ex.code();
         future_errc            err;

         if( ec == std::future_errc::broken_promise )
         {
            err = future_errc::broken_promise;
         }
         else if( ec == std::future_errc::future_already_retrieved )
         {
            err = future_errc::future_already_retrieved;
         }
         else if( ec == std::future_errc::promise_already_satisfied )
         {
            err = future_errc::promise_already_satisfied;
         }
         else if( ec == std::future_errc::no_state )
         {
            err = future_errc::no_state;
         }
         else
         {
            // Should rather use a vendor/demonstrator-specific ErrorDomain here?
            return R::FromError( CoreErrc::kInvalidArgument );
         }
         R r = R::FromError( err );

         return r;
      }
   }

   template<typename Rep, typename Period>   // changed behavior
   Status wait_for( std::chrono::duration<Rep, Period> const& timeout_duration ) const
   {
      Status returnStatus = Status::kTimeout;

      switch( this->m_future_status )
      {
         case std::future_status::ready:
         {
            returnStatus = Status::kReady;
            break;
         }

         case std::future_status::timeout:
         {
            returnStatus = Status::kTimeout;
            break;
         }

         default:
            assert( !"this std::future_status should not occur in our setup" );
      }

      return returnStatus;
   }

   T get()
   {
      return GetResult().ValueOrThrow();
   }

   Future<void> then( std::function<void (Future<T>)> )
   {
      return Future<void>{};
   }

private:

   Future( std::future<R>&& delegate_future, internal::State::Ptr extra_state )
      : delegate_future_( std::move( delegate_future ) ),
        extra_state_( extra_state )
   {
   }

   std::future<R>       delegate_future_;
   internal::State::Ptr extra_state_;
   std::future_status   m_future_status {}; // additional member
   template<typename, typename>
   friend class Promise;
};

}  // namespace core

}  // namespace ara

#endif  // APD_ARA_CORE_FAKE_FUTURE_HPP_
