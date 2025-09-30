// qacpp_nullptr.h
//

#ifndef PRLGCC_INCLUDED_QACPP_NULLPTR
#define PRLGCC_INCLUDED_QACPP_NULLPTR

#  if ( ( __QACPP_MAJOR__ < 41 ) || ( defined( __clang__ ) && ( __cplusplus < 201103L ) ) )

#    if ( defined( __clang__ ) && ( __cplusplus < 201103L ) && ( __PRL_GLIBCXX__ != 14 ) )
#      define NULLPTR __nullptr
#    else
#      define NULLPTR nullptr
#    endif

namespace __qacpp_nullptr
{
  class __qacpp_nullptr_t
  {
  public:
    struct __qacpp_nullptr_convtype;
  
  public:
    __qacpp_nullptr_t();
    __qacpp_nullptr_t(__qacpp_nullptr_convtype *);
    template<class T> inline operator T*() const { return 0; }
    template<class C, class T> inline operator T C ::* () const { return 0; }

    template <typename T> friend bool operator== ( __qacpp_nullptr_t, T * t ) { return !t; }
    template <typename T> friend bool operator== ( T * t, __qacpp_nullptr_t ) { return !t; }
    template <typename T> friend bool operator!= ( __qacpp_nullptr_t, T * t)  { return  t; }
    template <typename T> friend bool operator!= ( T * t, __qacpp_nullptr_t ) { return  t; }

  private:
    void operator&() const;
 
  } const NULLPTR;
  
}

using __qacpp_nullptr::NULLPTR;

namespace std
{
  using __qacpp_nullptr::NULLPTR;
}

#    undef NULLPTR

#  endif

#endif
