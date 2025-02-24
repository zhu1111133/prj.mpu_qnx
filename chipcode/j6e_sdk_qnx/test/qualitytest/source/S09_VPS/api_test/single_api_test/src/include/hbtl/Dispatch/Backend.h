#pragma once

#include "hbtl/Support/Compiler.h"

#include <sstream>

HBTL_NAMESPACE_BEGIN {
  namespace dispatch {

  enum BackendType : size_t {
    UNKNOWN = 0,
    SILVERC = 1, // Reference kernel
    ONEDNN = 2,  // Extreme optimized kernel for x86 and arm
    HBDNN = 3,   // By engineering team from Deeplearning platform dept.
    DNN = 4,     // By engineering team from Algo Tool dept.
    USER = 5,    // Custom op from user.
  };

  inline BackendType symbolifyBackendType(const std::string &backend) {
    if (backend == "SILVERC") {
      return BackendType::SILVERC;
    } else if (backend == "ONEDNN") {
      return BackendType::ONEDNN;
    } else if (backend == "HBDNN") {
      return BackendType::HBDNN;
    } else if (backend == "DNN") {
      return BackendType::DNN;
    } else if (backend == "USER") {
      return BackendType::USER;
    } else {
      return BackendType::UNKNOWN;
    }
  }

  inline std::ostream &operator<<(std::ostream &os, const BackendType &type) {
    switch (type) {
    case SILVERC:
      os << "SILVERC";
      break;
    case ONEDNN:
      os << "ONEDNN";
      break;
    case HBDNN:
      os << "HBDNN";
      break;
    case DNN:
      os << "DNN";
      break;
    case USER:
      os << "USER";
      break;
    case UNKNOWN:
      break;
    }
    return os;
  }
  } // namespace dispatch
}
HBTL_NAMESPACE_END
