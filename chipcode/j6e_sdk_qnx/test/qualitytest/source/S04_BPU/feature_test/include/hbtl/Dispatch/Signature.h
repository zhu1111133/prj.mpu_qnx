#pragma once

#include "hbtl/ADT/string_view.h"
#include "hbtl/Dispatch/StringConstexprCat.h"
#include "hbtl/Dispatch/Type.h"
#include "hbtl/Support/Compiler.h"
#include "hbtl/Support/LogicalResult.h"

#include <cstdint>
#include <cstring>
#include <iosfwd>
#include <memory>
#include <string>
#include <type_traits>

HBTL_NAMESPACE_BEGIN {
  namespace dispatch {

  template <class First, class... ArgTypes> struct GetPackedTypeStr {
    static constexpr auto value() {
      return catStringConstexpr(GetTypeStr<std::decay_t<First>>::value(), ", ", GetPackedTypeStr<ArgTypes...>::value());
    }
  };

  template <class First> struct GetPackedTypeStr<First> {
    static constexpr auto value() { return GetTypeStr<std::decay_t<First>>::value(); }
  };

  class HBTL_EXPORTED Signature {
  public:
    Signature() = delete;

    explicit Signature(const char *raw) { parseEagerSignature(raw); }

    explicit Signature(const std::string &sig) { parseEagerSignature(sig.c_str()); }

    template <class... ArgTypes>
    constexpr explicit Signature(const char *name, LogicalResult (* /*unused*/)(ArgTypes...), size_t numOutputs = 0)
        : numOutputs(numOutputs) {
      constexpr auto argsPart = GetPackedTypeStr<ArgTypes...>::value();
      const auto ns_end = hbtl::string_view(name).find_first_of("::");
      if (ns_end == hbtl::string_view::npos) {
        this->ns = std::make_unique<char[]>(1);                       // NOLINT
        this->name = std::make_unique<char[]>(std::strlen(name) + 1); // NOLINT
        std::memcpy(this->name.get(), name, std::strlen(name));
      } else {
        this->ns = std::make_unique<char[]>(ns_end + 1);                   // NOLINT
        this->name = std::make_unique<char[]>(std::strlen(name) - ns_end); // NOLINT
        std::memcpy(this->ns.get(), name, ns_end);
        std::memcpy(this->name.get(), name + ns_end + 2, std::strlen(name) - ns_end - 1);
      }
      this->args = std::make_unique<char[]>(std::strlen(argsPart) + 1); // NOLINT
      std::memcpy(this->args.get(), argsPart, std::strlen(argsPart));
    }

    // copy constructor
    Signature(const Signature &other)
        : ns(std::make_unique<char[]>(std::strlen(other.getNameSpace().c_str()) + 1U)), // NOLINT
          name(std::make_unique<char[]>(std::strlen(other.getName().c_str()) + 1U)),    // NOLINT
          args(std::make_unique<char[]>(std::strlen(other.getArgs().c_str()) + 1U)),    // NOLINT
          numOutputs(other.getNumOutputs()) {
      std::strcpy(this->ns.get(), other.getNameSpace().c_str());
      std::strcpy(this->name.get(), other.getName().c_str());
      std::strcpy(this->args.get(), other.getArgs().c_str());
    }

    HBTL_NODISCARD std::string getNameSpace() const { return this->ns.get(); }
    HBTL_NODISCARD std::string getName() const { return this->name.get(); }
    HBTL_NODISCARD std::string getArgs() const { return this->args.get(); }
    HBTL_NODISCARD size_t getNumArgs() const;
    HBTL_NODISCARD size_t getNumOutputs() const { return this->numOutputs; }
    HBTL_NODISCARD size_t getNumInputs() const { return getNumArgs() - getNumOutputs(); }

    HBTL_NODISCARD std::string getInputs() const;
    HBTL_NODISCARD std::string getOutputs() const;
    HBTL_NODISCARD std::string getSignature() const {
      return getNameSpace() + "::" + getName() + "(" + getInputs() + ") -> (" + getOutputs() + ")";
    }
    HBTL_NODISCARD std::string getQueryKey() const;
    HBTL_NODISCARD std::string getInsertKey() const { return getName() + "(" + getInputs() + ")"; }

    HBTL_NODISCARD std::string getArgString(int64_t pos) const;
    HBTL_NODISCARD std::string getInputString(int64_t pos) const;
    HBTL_NODISCARD std::string getOutputString(int64_t pos) const;
    HBTL_NODISCARD hbtl::dispatch::TypeId getInputType(int64_t pos) const;
    HBTL_NODISCARD hbtl::dispatch::TypeId getOutputType(int64_t pos) const;

  private:
    void parseEagerSignature(const char *raw);

    std::unique_ptr<char[]> ns;   // NOLINT
    std::unique_ptr<char[]> name; // NOLINT
    std::unique_ptr<char[]> args; // NOLINT
    size_t numOutputs = 0;
  };

  inline std::ostream &operator<<(std::ostream &os, const Signature &sig) {
    os << sig.getSignature();
    return os;
  }
  } // namespace dispatch
}
HBTL_NAMESPACE_END
