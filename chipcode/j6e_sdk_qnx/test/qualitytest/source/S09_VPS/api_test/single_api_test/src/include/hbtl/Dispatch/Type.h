#pragma once

#include "hbtl/Dispatch/StringConstexprCat.h"
#include "hbtl/Support/Compiler.h"
#include "hbtl/Support/Context.h"
#include "hbtl/Support/LogicalResult.h" // IWYU pragma: keep
#include <cstddef>
#include <cstdint>
#include <string>
#include <type_traits>
#include <vector>

HBTL_NAMESPACE_BEGIN {

  class Tensor; // IWYU pragma: keep

  namespace dispatch {

  using TypeId = size_t;

  template <typename T, typename Enable = void> struct GetTypeStr {
    static constexpr auto value() { return catStringConstexpr("void"); }
  };

#define DEFINE_TYPE_STRING(type)                                                                                       \
  template <typename T> struct GetTypeStr<T, std::enable_if_t<std::is_same<std::decay_t<T>, type>::value>> {           \
    static constexpr auto value() { return catStringConstexpr(#type); }                                                \
  };

  DEFINE_TYPE_STRING(bool)
  DEFINE_TYPE_STRING(int64_t)
  DEFINE_TYPE_STRING(double)
  DEFINE_TYPE_STRING(float)

  DEFINE_TYPE_STRING(std::string)

  DEFINE_TYPE_STRING(std::vector<int64_t>)
  DEFINE_TYPE_STRING(std::vector<double>)
  DEFINE_TYPE_STRING(std::vector<float>)

  DEFINE_TYPE_STRING(Tensor)
  DEFINE_TYPE_STRING(std::vector<Tensor>)

  DEFINE_TYPE_STRING(LogicalResult)

#undef DEFINE_TYPE_STRING

  template <typename T> TypeId getTypeId() { return Context::get()->getTypeId(GetTypeStr<T>::value()); }
  inline const char *getTypeStr(TypeId type) { return Context::get()->getTypeStr(type); }

  struct HBTL_EXPORTED Type {

    static const TypeId Void;
    static const TypeId Bool;
    static const TypeId Int64;
    static const TypeId Double;
    static const TypeId Float;
    static const TypeId String;
    static const TypeId I64Array;
    static const TypeId F64Array;
    static const TypeId F32Array;
    static const TypeId Tensor;
    static const TypeId TensorArray;
    static const TypeId TensorType;
    static const TypeId TensorTypeArray;
  };

  } // namespace dispatch
}
HBTL_NAMESPACE_END
