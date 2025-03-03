#ifndef APD_ARA_CORE_FAKE_PROMISE_HPP_
#define APD_ARA_CORE_FAKE_PROMISE_HPP_

#include <exception>
#include <future>
#include <mutex>
#include <system_error>

#include <ara/core/error_code.h>
#include <ara/core/result.h>
#include "future.h"

namespace ara {

namespace core {

template<typename T, typename E = ErrorCode>
class Promise
{
   using R = Result<T, E>;

public:
   using ValueType = T;

   Promise()
      : extra_state_( std::make_shared<internal::State>() )
   {
   }

   ~Promise()
   {
   }

   Promise( Promise const& ) = delete;

   Promise& operator=( Promise const& ) = delete;

   Promise( Promise&& other ) noexcept
      : delegate_promise_( std::move( other.delegate_promise_ ) ),
        extra_state_( std::move( other.extra_state_ ) )
   {
   }

   Promise& operator=( Promise&& other ) noexcept
   {
      delegate_promise_ = std::move( other.delegate_promise_ );
      extra_state_      = std::move( other.extra_state_ );

      return *this;
   }

   Future<T, E> get_future()
   {
      return Future<T, E>( delegate_promise_.get_future(), extra_state_ );
   }

   void SetError( E&& err )
   {
      R r = R::template FromError( std::move( err ) );

      delegate_promise_.set_value( r );
   }

   void set_exception( std::exception_ptr p )
   {
      delegate_promise_.set_exception( p );
   }

   void set_value( T&& value )
   {
      R r = std::move( value );

      delegate_promise_.set_value( r );
   }

   void set_value( T const& value )
   {
      R r = value;

      delegate_promise_.set_value( r );
   }

private:
   std::promise<R>      delegate_promise_;
   internal::State::Ptr extra_state_;
};

} // namespace core

} // namespace ara

#endif // APD_ARA_CORE_FAKE_PROMISE_HPP_
