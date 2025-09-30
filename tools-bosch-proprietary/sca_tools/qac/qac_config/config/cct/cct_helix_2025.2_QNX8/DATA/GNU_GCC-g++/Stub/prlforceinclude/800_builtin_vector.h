#ifndef PRLGCC_INCLUDED_BUILTIN_VECTOR_H
#define PRLGCC_INCLUDED_BUILTIN_VECTOR_H

#if __cplusplus >= 201103L
#define __QACPP_VECTOR_CONSTEXPR constexpr
#define __QACPP_VECTOR_STATICASSERT(A, B) static_assert(A, B)
#else
#define __QACPP_VECTOR_CONSTEXPR // this feature is older than C++11
#define __QACPP_VECTOR_STATICASSERT(A, B)
#endif

template <typename Elem, PRQA_SIZE_T Size>
struct __qacpp_builtin_vector final
{
public:
  using Vector = __qacpp_builtin_vector;
  using size_type = PRQA_SIZE_T;

  // __QACPP_VECTOR_STATICASSERT (std::is_arithmetic <Elem>::value
  //     , "element type must be an arithmetic type");
  __QACPP_VECTOR_STATICASSERT ((Size > 0) && (Size % sizeof (Elem) == 0)
      , "must be a nonzero size with no padding at the end");
  static const size_type Count = Size / sizeof (Elem);

public:
  // NO explicit ctors or dtors - aggregate type

  // unary operators

  #define __QACPP_UNARYOP(OP)                                                           \
  __QACPP_VECTOR_CONSTEXPR Vector operator OP () const {                                \
      Vector ret = *this; for (Elem & elem : ret.__buf) { elem = OP elem; } return ret; \
  }

  __QACPP_UNARYOP(+)
  __QACPP_UNARYOP(-)
  __QACPP_UNARYOP(!)
  __QACPP_UNARYOP(~)

  #undef __QACPP_UNARYOP

  // binary operators are non-member
  // comparison operators are non-member

  // modifying operators

  Vector & operator ++ ()
  {
    for (Elem & elem : __buf) { ++ elem; }
    return *this;
  }
  Vector & operator -- ()
  {
    for (Elem & elem : __buf) { -- elem; }
    return *this;
  }
  Vector operator ++ (int)
  {
    Vector ret = *this;
    ++ *this;
    return ret;
  }
  Vector operator -- (int)
  {
    Vector ret = *this;
    -- *this;
    return ret;
  }

  #define __QACPP_VECASGNOP(OP)                                           \
  Vector & operator OP (Vector const & rhs) {                             \
    for (size_type i = 0; i < Count; ++ i) { __buf[i] OP rhs.__buf[i]; }  \
    return *this;                                                         \
  }

  __QACPP_VECASGNOP(*=)
  __QACPP_VECASGNOP(/=)
  __QACPP_VECASGNOP(%=)
  __QACPP_VECASGNOP(+=)
  __QACPP_VECASGNOP(-=)
  __QACPP_VECASGNOP(<<=)
  __QACPP_VECASGNOP(>>=)
  __QACPP_VECASGNOP(&=)
  __QACPP_VECASGNOP(|=)
  __QACPP_VECASGNOP(^=)

  #undef __QACPP_VECASGNOP

  // element access

  __QACPP_VECTOR_CONSTEXPR Elem operator[] (size_type index) const noexcept
  {
    return __buf[index];
  }
  Elem & operator[] (size_type index) & noexcept
  {
    return __buf[index];
  }

  // STL-style size

  __QACPP_VECTOR_CONSTEXPR size_type size () const
  {
    return Count;
  }

  // not iterable
  // not a container

public: // (this is an aggregate, cannot have private data members)
  Elem __buf[Count];
};


// (slightly different requirements from std::make_signed)
template <typename T> struct __qacpp_element_to_signed_helper {
  using type = int;
};
template <> struct __qacpp_element_to_signed_helper <bool>               { using type = bool;             };
template <> struct __qacpp_element_to_signed_helper <char>               { using type = signed char;      };
template <> struct __qacpp_element_to_signed_helper <unsigned char>      { using type = signed char;      };
template <> struct __qacpp_element_to_signed_helper <unsigned short>     { using type = signed short;     };
template <> struct __qacpp_element_to_signed_helper <unsigned int>       { using type = signed int;       };
template <> struct __qacpp_element_to_signed_helper <unsigned long>      { using type = signed long;      };
template <> struct __qacpp_element_to_signed_helper <unsigned long long> { using type = signed long long; };
#define __QACPP_ELEMENT_TO_SIGNED(T) typename __qacpp_element_to_signed_helper <T>::type


#define __QACPP_REMOVEPAREN(...) __VA_ARGS__

#define __QACPP_DO_BINARYOP(RET, EXPR)              \
    RET ret {};                                     \
    for (PRQA_SIZE_T i = 0; i < ret.Count; ++ i) {  \
      ret.__buf[i] = EXPR;                          \
    }                                               \
    return ret;

#define __QACPP_DO_DECLARE_BINOP(OP, TMPLPFX, VECTOR, RET)                  \
    TMPLPFX __QACPP_VECTOR_CONSTEXPR                                        \
    RET operator OP (VECTOR const & lhs, VECTOR const & rhs) {              \
      __QACPP_DO_BINARYOP (__QACPP_REMOVEPAREN (RET), lhs[i] OP rhs[i])     \
    }                                                                       \
    __QACPP_REMOVEPAREN(TMPLPFX) __QACPP_VECTOR_CONSTEXPR                   \
    RET operator OP (VECTOR const & lhs, Scalar const & rhs) {              \
      __QACPP_DO_BINARYOP (__QACPP_REMOVEPAREN (RET), lhs[i] OP (Elem)rhs)  \
    }                                                                       \
    __QACPP_REMOVEPAREN(TMPLPFX) __QACPP_VECTOR_CONSTEXPR                   \
    RET operator OP (Scalar const & lhs, VECTOR const & rhs) {              \
      __QACPP_DO_BINARYOP (__QACPP_REMOVEPAREN (RET), (Elem)lhs OP rhs[i])  \
    }

#define __QACPP_DECLARE_BINOP(OP)                                           \
    __QACPP_DO_DECLARE_BINOP(OP                                             \
        , __QACPP_REMOVEPAREN (template <typename Elem, PRQA_SIZE_T Size, typename Scalar = void>)  \
        , __QACPP_REMOVEPAREN (__qacpp_builtin_vector <Elem, Size>)         \
        , __QACPP_REMOVEPAREN (__qacpp_builtin_vector <Elem, Size>))

#define __QACPP_DECLARE_CMPOP(OP)                                           \
    __QACPP_DO_DECLARE_BINOP(OP                                             \
        , __QACPP_REMOVEPAREN (template <typename Elem, PRQA_SIZE_T Size, typename Scalar = void>)  \
        , __QACPP_REMOVEPAREN (__qacpp_builtin_vector <Elem, Size>)         \
        , __QACPP_REMOVEPAREN (__qacpp_builtin_vector <__QACPP_ELEMENT_TO_SIGNED (Elem), Size>))

__QACPP_DECLARE_BINOP(*)
__QACPP_DECLARE_BINOP(/)
__QACPP_DECLARE_BINOP(%)

__QACPP_DECLARE_BINOP(+)
__QACPP_DECLARE_BINOP(-)

__QACPP_DECLARE_BINOP(<<)
__QACPP_DECLARE_BINOP(>>)

__QACPP_DECLARE_BINOP(&)
__QACPP_DECLARE_BINOP(|)
__QACPP_DECLARE_BINOP(^)

__QACPP_DECLARE_CMPOP(==)
__QACPP_DECLARE_CMPOP(!=)
__QACPP_DECLARE_CMPOP(<)
__QACPP_DECLARE_CMPOP(>)
__QACPP_DECLARE_CMPOP(<=)
__QACPP_DECLARE_CMPOP(>=)

#if __cpp_impl_three_way_comparison >= 201907L
// using this operator is an explicit error in GCC and Clang
template <typename Elem, PRQA_SIZE_T Size>
void operator <=> (__qacpp_builtin_vector <Elem, Size> const &, __qacpp_builtin_vector <Elem, Size> const &) = delete;
template <typename Elem, PRQA_SIZE_T Size, typename Scalar>
void operator <=> (__qacpp_builtin_vector <Elem, Size> const &, Scalar const &) = delete;
template <typename Elem, PRQA_SIZE_T Size, typename Scalar>
void operator <=> (Scalar const &, __qacpp_builtin_vector <Elem, Size> const &) = delete;
#endif

#undef __QACPP_DECLARE_BINOP
#undef __QACPP_DECLARE_CMPOP
#undef __QACPP_REMOVEPAREN
#undef __QACPP_DO_BINARYOP
#undef __QACPP_DO_DECLARE_BINOP
#undef __QACPP_ELEMENT_TO_SIGNED

#undef __QACPP_VECTOR_CONSTEXPR
#undef __QACPP_VECTOR_STATICASSERT

#endif // PRLGCC_INCLUDED_BUILTIN_VECTOR_H
