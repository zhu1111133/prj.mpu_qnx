#pragma once

#include "hbtl/Dispatch/Type.h"
#include "hbtl/Support/Compiler.h"
#include "hbtl/Support/ErrorHandling.h"
#include <string>
#include <type_traits>

HBTL_NAMESPACE_BEGIN {
  namespace dispatch {

  class HBTL_EXPORTED Variable {

  private:
    struct Base {
      virtual ~Base() = default;
      virtual Base *clone() = 0;

      // NOTE:
      // LLVM code standard: Provide a Virtual Method Anchor for Classes in Headers
      // This prevent vtable symbol existing in all files that uses this header
      //
      // This also work around some strange bugs in static lib in ARM build (See MR2061)
      virtual void anchor();
    };

    template <typename T> struct Derived : public Base {
      explicit Derived(T value) : value(value) {} // copy the value
      Base *clone() override { return new Derived<T>(value); }
      T value;
    };

    template <typename T> struct DerivedRef : public Base {
      explicit DerivedRef(T &value) : value(value) {}
      Base *clone() override { return new DerivedRef<T>(value); }
      T &value;
    };

  public:
    // implicit constructor refers to clone constructor
    template <typename T, std::enable_if_t<!std::is_same<T, Variable>::value, bool> = true>
    Variable(T value) : typeId(getTypeId<T>()), data(new Derived<std::decay_t<T>>(value)) {} // NOLINT

    template <typename T, std::enable_if_t<!std::is_same<T, Variable>::value, bool> = true>
    static Variable clone(T value) {
      return {value};
    }

    template <typename T, std::enable_if_t<!std::is_same<T, Variable>::value, bool> = true>
    static Variable ref(T &value) {
      auto typeId = getTypeId<T>();
      return {typeId, true, new DerivedRef<std::decay_t<T>>(value)};
    }

    ~Variable() { delete data; }

    Variable(const Variable &other)
        : typeId(other.typeId), isRef(other.isRef), data(other.data->clone()) {} // copy constructor

    HBTL_NODISCARD TypeId getType() const { return typeId; }

    HBTL_NODISCARD bool getIsRef() const { return isRef; }

    template <typename T> T getValue() {
      trap_if_not(
          typeId == getTypeId<T>(),
          ("bad cast from " + std::string(getTypeStr(typeId)) + " to " + std::string(GetTypeStr<T>::value())).c_str());
      if (isRef) {
        return reinterpret_cast<DerivedRef<std::decay_t<T>> *>(data)->value;
      } else {
        return reinterpret_cast<Derived<std::decay_t<T>> *>(data)->value;
      }
    }

    template <typename T> T &getRef() {
      trap_if_not(
          typeId == getTypeId<T>(),
          ("bad cast from " + std::string(getTypeStr(typeId)) + " to " + std::string(GetTypeStr<T>::value())).c_str());
      if (isRef) {
        return reinterpret_cast<DerivedRef<std::decay_t<T>> *>(data)->value;
      } else {
        return reinterpret_cast<Derived<std::decay_t<T>> *>(data)->value;
      }
    }

    template <typename T> const T &getRef() const {
      trap_if_not(
          typeId == getTypeId<T>(),
          ("bad cast from " + std::string(getTypeStr(typeId)) + " to " + std::string(GetTypeStr<T>::value())).c_str());
      if (isRef) {
        return reinterpret_cast<DerivedRef<std::decay_t<T>> *>(data)->value;
      } else {
        return reinterpret_cast<Derived<std::decay_t<T>> *>(data)->value;
      }
    }

  private:
    Variable(TypeId typeId, bool isRef, Base *data) : typeId(typeId), isRef(isRef), data(data) {}

    TypeId typeId = getTypeId<void>();
    bool isRef = false;
    Base *data = nullptr;
  };

  } // namespace dispatch
}
HBTL_NAMESPACE_END
