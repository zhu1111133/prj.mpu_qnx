//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2018 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

#ifndef LIB_LIBDMCOMMON_INCLUDE_COMMON_EXCEPTION_ERRNO_EXCEPTION_H_
#define LIB_LIBDMCOMMON_INCLUDE_COMMON_EXCEPTION_ERRNO_EXCEPTION_H_

#include <cstring>
#include <exception>

namespace ara {
namespace diag {
namespace exception {

/**
 * \brief Abstract base class for all exceptions related to calls that set the errno variable.
 */
class ErrnoException : public std::runtime_error {
 private:
  int error_number_;

 public:
  /**
   * \brief Gets the error number (errno) recorded in this exception.
   *
   * \returns the errno set in this exception.
   */
  int GetErrorNumber() const { return error_number_; }

  /**
   * \brief Construct a new ErrnoExcpetion and record the error message for the given errno.
   *
   * \param error_number The C errno that has occurred.
   *
   * \returns A reference to a string object stored in this exception containing the error message.
   */
  explicit ErrnoException(int error_number) : std::runtime_error(strerror(error_number)), error_number_(error_number) {}

  virtual ~ErrnoException() {}
};

} /* namespace exception */
} /* namespace diag */
} /* namespace ara */

#endif /* LIB_LIBDMCOMMON_INCLUDE_COMMON_EXCEPTION_ERRNO_EXCEPTION_H_ */
