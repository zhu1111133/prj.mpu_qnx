/*!
 * \file
 *
 * \brief      templates for functors
 *
 * \details    Base class for all functor classes
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_ucore
 *
 * \copyright  (c) 2015 Robert Bosch GmbH. All rights reserved.
 */
#ifndef DIA_UCORE_FUNCTOR_H_INCLUDED
#define DIA_UCORE_FUNCTOR_H_INCLUDED
// project headers
#include <dia_core.h>

// 3rd library headers

// C++ standard library headers


namespace dia {

namespace ukernel {

template<class RET>
class FunctorRet
{
public:
   //! class constructor
   FunctorRet()
   {
   }

   //! overloaded () operator. Via this operator an object can be used like a function
   virtual RET operator()( void ) = 0;

   virtual RET execute()
   {
      return this->operator()();
   }

   //! class destructor
   virtual ~FunctorRet()
   {
   }
};


using Functor     = FunctorRet<tDiaResult>;
using FunctorVoid = FunctorRet<void>;

///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//
// Functor class for member functions without arguments
//
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

template<class _T>
class FunctorNoArgs
   : public Functor
{
   typedef tDiaResult (_T::* MemFuncPtr) ( /*Functor**/ );

public:
   //! constructor - takes pointer to an object and pointer to a member function
   FunctorNoArgs( _T* f_obj_p, MemFuncPtr f_funcPtr_p )
      : m_obj_p( f_obj_p ),
        m_memberFunc_p( f_funcPtr_p )
   {
   }

   //! class destructor
   ~FunctorNoArgs() override
   {
   }

   //! override operator "()" in order to call the member function with stored argument
   tDiaResult operator()( void ) override
   {
      return ( *m_obj_p.*m_memberFunc_p ) ();
   }

   //! deprecated default constructor without implementation
   FunctorNoArgs() = delete;

private:
   //! pointer to object
   _T* m_obj_p;
   //! function pointer
   MemFuncPtr m_memberFunc_p;
};

///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//
// Functor class for member functions without arguments
//
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

template<class _T>
class FunctorNoArgsNoReturnValue
   : public Functor
{
   typedef void (_T::* MemFuncPtr) ( /*Functor**/ );

public:
   //! constructor - takes pointer to an object and pointer to a member function
   FunctorNoArgsNoReturnValue( _T* f_obj_p, MemFuncPtr f_funcPtr_p )
      : m_obj_p( f_obj_p ),
        m_memberFunc_p( f_funcPtr_p )
   {
   }

   //! class destructor
   ~FunctorNoArgsNoReturnValue() override
   {
   }

   //! override operator "()" in order to call the member function with stored argument
   tDiaResult operator()( void ) override
   {
      ( *m_obj_p.*m_memberFunc_p ) ();

      return DIA_SUCCESS;
   }

   //! deprecated default constructor without implementation
   FunctorNoArgsNoReturnValue() = delete;

private:
   //! pointer to object
   _T* m_obj_p;
   //! function pointer
   MemFuncPtr m_memberFunc_p;
};

///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//
// Functor class for member functions with one argument
//
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

// derived template class
template<class _T, typename _P1>
class FunctorOneArg
   : public Functor
{
   typedef tDiaResult (_T::* MemFuncPtr) ( _P1 );

public:
   //! constructor - takes pointer to an object and pointer to a member function
   FunctorOneArg( _T* f_obj_p, MemFuncPtr f_funcPtr_p, _P1 f_arg1 )
      : m_obj_p( f_obj_p ),
        m_memberFunc_p( f_funcPtr_p ),
        m_arg1( f_arg1 )
   {
   }

   //! class destructor
   ~FunctorOneArg() override
   {
   }

   //! override operator "()" in order to call the member function with stored argument
   tDiaResult operator()( void ) override
   {
      return ( *m_obj_p.*m_memberFunc_p ) ( m_arg1 );
   }

   //! deprecated default constructor without implementation
   FunctorOneArg() = delete;

private:
   //! pointer to object
   _T* m_obj_p;
   //! function pointer
   MemFuncPtr m_memberFunc_p;
   //!
   _P1 m_arg1;
};

///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//
// Functor class for member functions with one argument
//
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

// derived template class
template<class _T, typename _P1>
class FunctorOneArgNoReturnValue
   : public Functor
{
   typedef void (_T::* MemFuncPtr) ( _P1 );

public:
   //! constructor - takes pointer to an object and pointer to a member function
   FunctorOneArgNoReturnValue( _T* f_obj_p, MemFuncPtr f_funcPtr_p, _P1 f_arg1 )
      : FunctorRet(),
        m_obj_p( f_obj_p ),
        m_memberFunc_p( f_funcPtr_p ),
        m_arg1( f_arg1 )
   {
   }

   //! class destructor
   ~FunctorOneArgNoReturnValue() override
   {
   }

   //! override operator "()" in order to call the member function with stored argument
   tDiaResult operator()( void ) override
   {
      ( *m_obj_p.*m_memberFunc_p ) ( m_arg1 );

      return DIA_SUCCESS;
   }

   //! deprecated default constructor without implementation
   FunctorOneArgNoReturnValue() = delete;

private:
   //! pointer to object
   _T* m_obj_p;
   //! function pointer
   MemFuncPtr m_memberFunc_p;
   //!
   _P1 m_arg1;
};

// derived template class
template<class _T, typename _P1>
class FunctorOneRefArgNoReturnValue
   : public Functor
{
   typedef void (_T::* MemFuncPtr) ( const _P1& );

public:
   //! constructor - takes pointer to an object and pointer to a member function
   FunctorOneRefArgNoReturnValue( _T* f_obj_p, MemFuncPtr f_funcPtr_p, _P1& f_arg1 )
      : m_obj_p( f_obj_p ),
        m_memberFunc_p( f_funcPtr_p ),
        m_arg1( f_arg1 )
   {
   }

   //! class destructor
   ~FunctorOneRefArgNoReturnValue() override
   {
   }

   //! override operator "()" in order to call the member function with stored argument
   tDiaResult operator()( void ) override
   {
      ( *m_obj_p.*m_memberFunc_p ) ( m_arg1 );

      return DIA_SUCCESS;
   }

   //! deprecated default constructor without implementation
   FunctorOneRefArgNoReturnValue() = delete;

private:
   //! pointer to object
   _T* m_obj_p;
   //! function pointer
   MemFuncPtr m_memberFunc_p;
   //!
   _P1 m_arg1;
};

///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//
// Functor class for member functions with one argument of template type
//
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

// derived template class
template<class _T, class _T2, template<typename, typename> class _T3>
class FunctorOneTemplateArgNoReturnValue
   : public Functor
{
   typedef void (_T::* MemFuncPtr) ( const _T3<_T2, std::allocator<_T2>>& );

public:
   //! constructor - takes pointer to an object and pointer to a member function
   FunctorOneTemplateArgNoReturnValue( _T* f_obj_p, MemFuncPtr f_funcPtr_p, const _T3<_T2, std::allocator<_T2>>& f_arg1 )
      : m_obj_p( f_obj_p ),
        m_memberFunc_p( f_funcPtr_p ),
        m_arg1( f_arg1 )
   {
   }

   //! class destructor
   ~FunctorOneTemplateArgNoReturnValue() override
   {
   }

   //! override operator "()" in order to call the member function with stored argument
   tDiaResult operator()( void ) override
   {
      ( *m_obj_p.*m_memberFunc_p ) ( m_arg1 );

      return DIA_SUCCESS;
   }

   //! deprecated default constructor without implementation
   FunctorOneTemplateArgNoReturnValue() = delete;

private:
   //! pointer to object
   _T* m_obj_p;
   //! function pointer
   MemFuncPtr m_memberFunc_p;
   //!
   _T3<_T2, std::allocator<_T2>> m_arg1;
};

///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//
// Functor class for member functions with two arguments
//
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

template<class _T, typename _P1, typename _P2>
class FunctorTwoArgs
   : public Functor
{
   typedef tDiaResult (_T::* MemFuncPtr) ( _P1, _P2 );

public:
   //! constructor - takes pointer to an object and pointer to a member function
   FunctorTwoArgs( _T* f_obj_p, MemFuncPtr f_funcPtr_p, _P1 f_arg1, _P2 f_arg2 )
      : m_obj_p( f_obj_p ),
        m_memberFunc_p( f_funcPtr_p ),
        m_arg1( f_arg1 ),
        m_arg2( f_arg2 )
   {
   }

   //! class destructor
   ~FunctorTwoArgs() override
   {
   }

   //! override operator "()" in order to call the member function with stored argument
   tDiaResult operator()( void ) override
   {
      return ( *m_obj_p.*m_memberFunc_p ) ( m_arg1, m_arg2 );
   }

   //! deprecated default constructor without implementation
   FunctorTwoArgs() = delete;

private:
   //! pointer to object
   _T* m_obj_p;
   //! function pointer
   MemFuncPtr m_memberFunc_p;
   //!
   _P1 m_arg1;
   //!
   _P2 m_arg2;
};

///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//
// Functor class for member functions with one argument
//
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

// derived template class
template<class _T, typename _P1, typename _P2>
class FunctorTwoArgsNoReturnValue
   : public Functor
{
   typedef void (_T::* MemFuncPtr) ( _P1, _P2 );

public:
   //! constructor - takes pointer to an object and pointer to a member function
   FunctorTwoArgsNoReturnValue( _T* f_obj_p, MemFuncPtr f_funcPtr_p, _P1 f_arg1, _P2 f_arg2 )
      : FunctorRet(),
        m_obj_p( f_obj_p ),
        m_memberFunc_p( f_funcPtr_p ),
        m_arg1( f_arg1 ),
        m_arg2( f_arg2 )
   {
   }

   //! class destructor
   ~FunctorTwoArgsNoReturnValue() override
   {
   }

   //! override operator "()" in order to call the member function with stored argument
   tDiaResult operator()( void ) override
   {
      ( *m_obj_p.*m_memberFunc_p ) ( m_arg1, m_arg2 );

      return DIA_SUCCESS;
   }

   //! deprecated default constructor without implementation
   FunctorTwoArgsNoReturnValue() = delete;

private:
   //! pointer to object
   _T* m_obj_p;
   //! function pointer
   MemFuncPtr m_memberFunc_p;
   //!
   _P1 m_arg1;
   //!
   _P2 m_arg2;
};

///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//
// Functor class for member functions with three arguments
//
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

template<class _T, typename _P1, typename _P2, typename _P3>
class FunctorThreeArgs
   : public Functor
{
   typedef tDiaResult (_T::* MemFuncPtr) ( _P1, _P2, _P3 );

public:
   //! constructor - takes pointer to an object and pointer to a member function
   FunctorThreeArgs( _T* f_obj_p, MemFuncPtr f_funcPtr_p, _P1 f_arg1, _P2 f_arg2, _P3 f_arg3 )
      : m_obj_p( f_obj_p ),
        m_memberFunc_p( f_funcPtr_p ),
        m_arg1( f_arg1 ),
        m_arg2( f_arg2 ),
        m_arg3( f_arg3 )
   {
   }

   //! class destructor
   ~FunctorThreeArgs() override
   {
   }

   //! override operator "()" in order to call the member function with stored argument
   tDiaResult operator()( void ) override
   {
      return ( *m_obj_p.*m_memberFunc_p ) ( m_arg1, m_arg2, m_arg3 );
   }

   //! deprecated default constructor without implementation
   FunctorThreeArgs() = delete;

private:
   //! pointer to object
   _T* m_obj_p;
   //! function pointer
   MemFuncPtr m_memberFunc_p;
   //!
   _P1 m_arg1;
   //!
   _P2 m_arg2;
   //!
   _P3 m_arg3;
};

///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//
// Functor class for member functions with three arguments no return value
//
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// derived template class
template<class _T, typename _P1, typename _P2, typename _P3>
class FunctorThreeArgsNoReturnValue
   : public Functor
{
   typedef void (_T::* MemFuncPtr) ( _P1, _P2, _P3 );

public:
   //! constructor - takes pointer to an object and pointer to a member function
   FunctorThreeArgsNoReturnValue( _T* f_obj_p, MemFuncPtr f_funcPtr_p, _P1 f_arg1, _P2 f_arg2, _P3 f_arg3 )
      : FunctorRet(),
        m_obj_p( f_obj_p ),
        m_memberFunc_p( f_funcPtr_p ),
        m_arg1( f_arg1 ),
        m_arg2( f_arg2 ),
        m_arg3( f_arg3 )
   {
   }

   //! class destructor
   ~FunctorThreeArgsNoReturnValue() override
   {
   }

   //! override operator "()" in order to call the member function with stored argument
   tDiaResult operator()( void ) override
   {
      ( *m_obj_p.*m_memberFunc_p ) ( m_arg1, m_arg2, m_arg3 );

      return DIA_SUCCESS;
   }

   //! deprecated default constructor without implementation
   FunctorThreeArgsNoReturnValue() = delete;

private:
   //! pointer to object
   _T* m_obj_p;
   //! function pointer
   MemFuncPtr m_memberFunc_p;
   //!
   _P1 m_arg1;
   //!
   _P2 m_arg2;
   //!
   _P3 m_arg3;
};

///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//
// Functor class for member functions with four arguments
//
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

template<class _T, typename _P1, typename _P2, typename _P3, typename _P4>
class FunctorFourArgs
   : public Functor
{
   typedef tDiaResult (_T::* MemFuncPtr) ( _P1, _P2, _P3, _P4 );

public:
   //! constructor - takes pointer to an object and pointer to a member function
   FunctorFourArgs( _T* f_obj_p, MemFuncPtr f_funcPtr_p, _P1 f_arg1, _P2 f_arg2, _P3 f_arg3, _P4 f_arg4 )
      : m_obj_p( f_obj_p ),
        m_memberFunc_p( f_funcPtr_p ),
        m_arg1( f_arg1 ),
        m_arg2( f_arg2 ),
        m_arg3( f_arg3 ),
        m_arg4( f_arg4 )
   {
   }

   //! class destructor
   ~FunctorFourArgs() override
   {
   }

   //! override operator "()" in order to call the member function with stored argument
   tDiaResult operator()( void ) override
   {
      return ( *m_obj_p.*m_memberFunc_p ) ( m_arg1, m_arg2, m_arg3, m_arg4 );
   }

   //! deprecated default constructor without implementation
   FunctorFourArgs() = delete;

private:
   //! pointer to object
   _T* m_obj_p;
   //! function pointer
   MemFuncPtr m_memberFunc_p;
   //!
   _P1 m_arg1;
   //!
   _P2 m_arg2;
   //!
   _P3 m_arg3;
   //!
   _P4 m_arg4;
};
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//
// Functor class for member functions with four arguments no return value
//
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

template<class _T, typename _P1, typename _P2, typename _P3, typename _P4>
class FunctorFourArgsNoReturnValue
   : public Functor
{
   typedef void (_T::* MemFuncPtr) ( _P1, _P2, _P3, _P4 );

public:
   //! constructor - takes pointer to an object and pointer to a member function
   FunctorFourArgsNoReturnValue( _T* f_obj_p, MemFuncPtr f_funcPtr_p, _P1 f_arg1, _P2 f_arg2, _P3 f_arg3, _P4 f_arg4 )
      : m_obj_p( f_obj_p ),
        m_memberFunc_p( f_funcPtr_p ),
        m_arg1( f_arg1 ),
        m_arg2( f_arg2 ),
        m_arg3( f_arg3 ),
        m_arg4( f_arg4 )
   {
   }

   //! class destructor
   ~FunctorFourArgsNoReturnValue() override
   {
   }

   //! override operator "()" in order to call the member function with stored argument
   tDiaResult operator()( void ) override
   {
      ( *m_obj_p.*m_memberFunc_p ) ( m_arg1, m_arg2, m_arg3, m_arg4 );

      return DIA_SUCCESS;
   }

   //! deprecated default constructor without implementation
   FunctorFourArgsNoReturnValue() = delete;

private:
   //! pointer to object
   _T* m_obj_p;
   //! function pointer
   MemFuncPtr m_memberFunc_p;
   //!
   _P1 m_arg1;
   //!
   _P2 m_arg2;
   //!
   _P3 m_arg3;
   //!
   _P4 m_arg4;
};

///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//
// Functor class for member functions with five arguments
//
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

template<class _T, typename _P1, typename _P2, typename _P3, typename _P4, typename _P5>
class FunctorFiveArgs
   : public Functor
{
   typedef tDiaResult (_T::* MemFuncPtr) ( _P1, _P2, _P3, _P4, _P5 );

public:
   //! constructor - takes pointer to an object and pointer to a member function
   FunctorFiveArgs( _T* f_obj_p, MemFuncPtr f_funcPtr_p, _P1 f_arg1, _P2 f_arg2, _P3 f_arg3, _P4 f_arg4, _P5 f_arg5 )
      : m_obj_p( f_obj_p ),
        m_memberFunc_p( f_funcPtr_p ),
        m_arg1( f_arg1 ),
        m_arg2( f_arg2 ),
        m_arg3( f_arg3 ),
        m_arg4( f_arg4 ),
        m_arg5( f_arg5 )
   {
   }

   //! class destructor
   ~FunctorFiveArgs() override
   {
   }

   //! override operator "()" in order to call the member function with stored argument
   tDiaResult operator()( void ) override
   {
      return ( *m_obj_p.*m_memberFunc_p ) ( m_arg1, m_arg2, m_arg3, m_arg4, m_arg5 );
   }

   //! deprecated default constructor without implementation
   FunctorFiveArgs() = delete;

private:
   //! pointer to object
   _T* m_obj_p;
   //! function pointer
   MemFuncPtr m_memberFunc_p;
   //!
   _P1 m_arg1;
   //!
   _P2 m_arg2;
   //!
   _P3 m_arg3;
   //!
   _P4 m_arg4;
   //!
   _P5 m_arg5;
};

///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//
// Functor class for member functions with Five arguments no return value
//
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//derived class
template<class _T, typename _P1, typename _P2, typename _P3, typename _P4, typename _P5>
class FunctorFiveArgsNoReturnValue
   : public Functor
{
   typedef void (_T::* MemFuncPtr) ( _P1, _P2, _P3, _P4, _P5 );

public:
   //! constructor - takes pointer to an object and pointer to a member function
   FunctorFiveArgsNoReturnValue( _T* f_obj_p, MemFuncPtr f_funcPtr_p, _P1 f_arg1, _P2 f_arg2, _P3 f_arg3, _P4 f_arg4, _P5 f_arg5 )
      : m_obj_p( f_obj_p ),
        m_memberFunc_p( f_funcPtr_p ),
        m_arg1( f_arg1 ),
        m_arg2( f_arg2 ),
        m_arg3( f_arg3 ),
        m_arg4( f_arg4 ),
        m_arg5( f_arg5 )
   {
   }

   //! class destructor
   ~FunctorFiveArgsNoReturnValue() override
   {
   }

   //! override operator "()" in order to call the member function with stored argument
   tDiaResult operator()( void ) override
   {
      ( *m_obj_p.*m_memberFunc_p ) ( m_arg1, m_arg2, m_arg3, m_arg4, m_arg5 );

      return DIA_SUCCESS;
   }

   //! deprecated default constructor without implementation
   FunctorFiveArgsNoReturnValue() = delete;

private:
   //! pointer to object
   _T* m_obj_p;
   //! function pointer
   MemFuncPtr m_memberFunc_p;
   //!
   _P1 m_arg1;
   //!
   _P2 m_arg2;
   //!
   _P3 m_arg3;
   //!
   _P4 m_arg4;
   //!
   _P5 m_arg5;
};


///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//
// Functor class ...
//
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

// helpers to put arg-list to touple and back.
namespace FunctorHelpers {

template<typename ... T>
using tuple_with_removed_refs = std::tuple<typename std::remove_reference<T>::type...>;

template<size_t ...> struct seq {};

template<size_t N, size_t ... S> struct gens
   : gens<N - 1U, N - 1U, S...> {};

template<size_t ... S> struct gens<0, S...> { typedef seq<S...> type; };

}

/*
   functor that stores that arguments given by ARGS into a touple.
   When executing, elements of stored touple will be used a arg-list for called member-method.
 */
template<class RET, class CLS, typename ... ARGS>
class FunctorRetImpl
   : public FunctorRet<RET>
{
public:
   typedef RET (CLS::* MemFuncPtr) ( ARGS... );

   //! constructor - takes pointer to an object and pointer to a member function
   FunctorRetImpl( CLS* f_obj, MemFuncPtr f_method, ARGS... f_args )
      : FunctorRet<RET>(),
        m_obj_p( f_obj ),
        m_method( f_method ),
        m_tuple( f_args ... )
   {
   }

   //! class destructor
   ~FunctorRetImpl() override
   {
   }

   //! override operator "()" in order to call the member function with stored argument
   RET operator()() override
   {
      return execute();
   }

   RET execute() override
   {
      return static_cast<RET>( callFunc( typename FunctorHelpers::gens<sizeof...( ARGS )>::type() ) );
   }

protected:

private:
   //! pointer to object
   CLS* m_obj_p;
   //! function pointer
   MemFuncPtr m_method;
   //! argument which has to be passed when calling the function
   std::tuple<ARGS...> m_tuple;


   template<std::size_t... S>
   RET callFunc( FunctorHelpers::seq<S...> )
   {
      return ( m_obj_p->*m_method ) ( std::get<S>( m_tuple ) ... );
   }
};

/*
   as FunctorRetImpl, but arguments with reference-type will be stored by value.
 */
template<class RET, class CLS, typename ... ARGS>
class FunctorRetCpImpl
   : public FunctorRet<RET>
{
public:
   typedef RET (CLS::* MemFuncPtr) ( ARGS... );

   //! constructor - takes pointer to an object and pointer to a member function
   FunctorRetCpImpl( CLS* f_obj_p, MemFuncPtr f_method, ARGS... f_args )
      : m_obj_p( f_obj_p ),
        m_method( f_method ),
        m_tuple( f_args ... )
   {
   }

   //! class destructor
   ~FunctorRetCpImpl() override
   {
   }

   //! override operator "()" in order to call the member function with stored argument
   RET operator()() override
   {
      return static_cast<RET>( execute() );
   }

   RET execute() override
   {
      return callFunc( typename FunctorHelpers::gens<sizeof...( ARGS )>::type() );
   }

protected:

private:
   //! pointer to object
   CLS* m_obj_p;
   //! function pointer
   MemFuncPtr m_method;
   //! argument which has to be passed when calling the function
   FunctorHelpers::tuple_with_removed_refs<ARGS...> m_tuple;


   template<std::size_t... S>
   RET callFunc( FunctorHelpers::seq<S...> )
   {
      return ( m_obj_p->*m_method ) ( std::get<S>( m_tuple ) ... );
   }
};

// shortcuts for FunctorImpl and FunctorCpImpl with fixed return-types
template<class CLS, typename ... ARGS>
using FunctorImpl = FunctorRetImpl<tDiaResult, CLS, ARGS...>;

template<class CLS, typename ... ARGS>
using FunctorCpImpl = FunctorRetCpImpl<tDiaResult, CLS, ARGS...>;

template<class CLS, typename ... ARGS>
using FunctorVoidImpl = FunctorRetImpl<void, CLS, ARGS...>;

template<class CLS, typename ... ARGS>
using FunctorVoidCpImpl = FunctorRetCpImpl<void, CLS, ARGS...>;

} // namespace ukernel

} // namespace dia

#endif // DIA_UCORE_FUNCTOR_H_INCLUDED
